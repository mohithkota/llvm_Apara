//===-- APARAISelDAGToDAG.cpp - APARA instruction selection ----------------===//
#include "llvm/IR/IntrinsicsAPARA.h"
#include "APARA.h"
#include "APARASubtarget.h"
#include "APARATargetMachine.h"
#include "llvm/CodeGen/SelectionDAGISel.h"

using namespace llvm;
#define DEBUG_TYPE "apara-isel"
#define PASS_NAME "APARA DAG->DAG Pattern Instruction Selection"

namespace {
class APARADAGToDAGISel : public SelectionDAGISel {
public:
  static char ID;
  APARADAGToDAGISel() = delete;
  APARADAGToDAGISel(APARATargetMachine &TM, CodeGenOptLevel OL) : SelectionDAGISel(ID, TM, OL) {}

private:
#include "APARAGenDAGISel.inc"
  void Select(SDNode *N) override;
  bool SelectAddrRI(SDValue Addr, SDValue &Base, SDValue &Offset);
  bool SelectAddrRR(SDValue Addr, SDValue &Base, SDValue &Index);
  SDNode *materialize(int64_t V, const SDLoc &DL);
};
} // namespace

char APARADAGToDAGISel::ID = 0;
INITIALIZE_PASS(APARADAGToDAGISel, DEBUG_TYPE, PASS_NAME, false, false)

// [base + imm10] (isa.txt l.355, l.378): frame objects use the frame index as base.
bool APARADAGToDAGISel::SelectAddrRI(SDValue Addr, SDValue &Base, SDValue &Offset) {
  SDLoc DL(Addr);
  if (auto *FI = dyn_cast<FrameIndexSDNode>(Addr)) {
    Base = CurDAG->getTargetFrameIndex(FI->getIndex(), MVT::i64);
    Offset = CurDAG->getTargetConstant(0, DL, MVT::i64);
    return true;
  }
  if (CurDAG->isBaseWithConstantOffset(Addr)) {
    auto *C = cast<ConstantSDNode>(Addr.getOperand(1));
    if (isInt<10>(C->getSExtValue())) {
      SDValue B = Addr.getOperand(0);
      if (auto *FI = dyn_cast<FrameIndexSDNode>(B))
        Base = CurDAG->getTargetFrameIndex(FI->getIndex(), MVT::i64);
      else
        Base = B;
      Offset = CurDAG->getTargetConstant(C->getSExtValue(), DL, MVT::i64);
      return true;
    }
  }
  if (Addr.getOpcode() == ISD::ADD && !isa<FrameIndexSDNode>(Addr.getOperand(0)) &&
      !isa<FrameIndexSDNode>(Addr.getOperand(1)))
    return false;                                  // reg + reg: SelectAddrRR
  Base = Addr;
  Offset = CurDAG->getTargetConstant(0, DL, MVT::i64);
  return true;
}

// [rs1 + rs2] (isa.txt l.351): a sum of two non-constant values.
bool APARADAGToDAGISel::SelectAddrRR(SDValue Addr, SDValue &Base, SDValue &Index) {
  // A constant operand that fits imm10 is [base + imm10] (SelectAddrRI); a wider one goes into a register here
  // (e.g. `(@g + x) + 568` once global offsets are no longer folded, isOffsetFoldingLegal).
  if (Addr.getOpcode() != ISD::ADD)
    return false;
  auto *C = dyn_cast<ConstantSDNode>(Addr.getOperand(1));
  if ((C && isInt<10>(C->getSExtValue())) ||
      isa<FrameIndexSDNode>(Addr.getOperand(0)) || isa<FrameIndexSDNode>(Addr.getOperand(1)))
    return false;
  Base = Addr.getOperand(0);
  Index = Addr.getOperand(1);
  return true;
}

// Constants: imm10 -> `+ rd ($i64) $r0 imm`; 16-bit -> `$set rd 0 v`; otherwise each
// non-zero 16-bit field by one `$set rd 2k field` and the fields ORed as a tree
// (the E11 form: depth 1 + ceil(log2 k)).
SDNode *APARADAGToDAGISel::materialize(int64_t V, const SDLoc &DL) {
  auto Imm = [&](int64_t X) { return CurDAG->getTargetConstant(X, DL, MVT::i64); };
  if (isInt<10>(V))
    return CurDAG->getMachineNode(APARA::ADDri, DL, MVT::i64, CurDAG->getRegister(APARA::R0, MVT::i64), Imm(V));
  uint64_t U = (uint64_t)V;
  SmallVector<SDValue, 4> Parts;
  for (unsigned K = 0; K < 4; ++K)
    if (uint64_t F = (U >> (16 * K)) & 0xffff)
      Parts.push_back(SDValue(CurDAG->getMachineNode(APARA::SETi, DL, MVT::i64, Imm(2 * K), Imm(F)), 0));
  while (Parts.size() > 1) {
    SmallVector<SDValue, 4> Next;
    for (unsigned I = 0; I + 1 < Parts.size(); I += 2)
      Next.push_back(SDValue(CurDAG->getMachineNode(APARA::ORrr, DL, MVT::i64, Parts[I], Parts[I + 1]), 0));
    if (Parts.size() % 2)
      Next.push_back(Parts.back());
    Parts = Next;
  }
  return Parts[0].getNode();
}

void APARADAGToDAGISel::Select(SDNode *N) {
  if (N->isMachineOpcode()) {
    N->setNodeId(-1);
    return;
  }
  SDLoc DL(N);
  switch (N->getOpcode()) {
  case APARAISD::VCASTW_S8: case APARAISD::VCASTW_U8: case APARAISD::VCASTW_S16: case APARAISD::VCASTW_U16: {
    // vector $cast widening: one instruction into a register pair; the halves are its sub-registers
    unsigned Opc = N->getOpcode() == APARAISD::VCASTW_S8 ? APARA::CASTW_S8 : N->getOpcode() == APARAISD::VCASTW_U8
                   ? APARA::CASTW_U8 : N->getOpcode() == APARAISD::VCASTW_S16 ? APARA::CASTW_S16 : APARA::CASTW_U16;
    EVT HT = N->getValueType(0);
    SDValue Pair(CurDAG->getMachineNode(Opc, DL, MVT::v2i64, N->getOperand(0)), 0);
    SDValue VPR = CurDAG->getTargetConstant(APARA::VPRRegClassID, DL, MVT::i32);
    for (unsigned K = 0; K < 2; ++K) {
      SDValue W = CurDAG->getTargetExtractSubreg(K ? APARA::sub1 : APARA::sub0, DL, MVT::i64, Pair);
      if (HT == MVT::i64) {                        // 2026-12-06: from the widening macros (vcastWidenIntrinsic)
        ReplaceUses(SDValue(N, K), W);
        continue;
      }
      SDValue V(CurDAG->getMachineNode(TargetOpcode::COPY_TO_REGCLASS, DL, HT, W, VPR), 0);
      ReplaceUses(SDValue(N, K), V);
    }
    CurDAG->RemoveDeadNode(N);
    return;
  }
  case ISD::INTRINSIC_W_CHAIN: case ISD::INTRINSIC_VOID: case ISD::INTRINSIC_WO_CHAIN: {
    // 2026-12-06: the word-sized forms of the 128-bit pair macros (APARAISelLowering pairMacros) -> one instruction
    unsigned IdIdx = N->getOpcode() == ISD::INTRINSIC_WO_CHAIN ? 0 : 1;
    unsigned IID = N->getConstantOperandVal(IdIdx);
    auto AddrOps = [&](SDValue A, SDValue &B, SDValue &O) {
      if (!SelectAddrRI(A, B, O)) { B = A; O = CurDAG->getTargetConstant(0, DL, MVT::i64); }
    };
    if (IID == Intrinsic::apara_ld_u128 && N->getOpcode() == ISD::INTRINSIC_W_CHAIN && N->getValueType(0) == MVT::i64) {
      SDValue B, O;
      AddrOps(N->getOperand(2), B, O);
      MachineSDNode *M = CurDAG->getMachineNode(APARA::LD128, DL, MVT::v2i64, MVT::Other, {B, O, N->getOperand(0)});
      CurDAG->setNodeMemRefs(M, {cast<MemSDNode>(N)->getMemOperand()});
      for (unsigned K = 0; K < 2; ++K)
        ReplaceUses(SDValue(N, K), CurDAG->getTargetExtractSubreg(K ? APARA::sub1 : APARA::sub0, DL, MVT::i64, SDValue(M, 0)));
      ReplaceUses(SDValue(N, 2), SDValue(M, 1));
      CurDAG->RemoveDeadNode(N);
      return;
    }
    if (IID == Intrinsic::apara_st_u128 && N->getOpcode() == ISD::INTRINSIC_VOID && N->getNumOperands() == 5) {
      SDValue B, O;
      AddrOps(N->getOperand(2), B, O);
      SDValue RS[] = {CurDAG->getTargetConstant(APARA::DPRRegClassID, DL, MVT::i32), N->getOperand(3),
                      CurDAG->getTargetConstant(APARA::sub0, DL, MVT::i32), N->getOperand(4),
                      CurDAG->getTargetConstant(APARA::sub1, DL, MVT::i32)};
      SDValue Pair(CurDAG->getMachineNode(TargetOpcode::REG_SEQUENCE, DL, MVT::v2i64, RS), 0);
      MachineSDNode *M = CurDAG->getMachineNode(APARA::ST128, DL, MVT::Other, {Pair, B, O, N->getOperand(0)});
      CurDAG->setNodeMemRefs(M, {cast<MemSDNode>(N)->getMemOperand()});
      ReplaceNode(N, M);
      return;
    }
    if (IID == Intrinsic::apara_pack_128_32 && N->getOpcode() == ISD::INTRINSIC_WO_CHAIN && N->getNumValues() == 2) {
      SDValue Pair(CurDAG->getMachineNode(APARA::XI_pack_128_32, DL, MVT::v2i64, N->getOperand(1)), 0);
      for (unsigned K = 0; K < 2; ++K)
        ReplaceUses(SDValue(N, K), CurDAG->getTargetExtractSubreg(K ? APARA::sub1 : APARA::sub0, DL, MVT::i64, Pair));
      CurDAG->RemoveDeadNode(N);
      return;
    }
    break;
  }
  case APARAISD::VCASTW_XI: {
    // 2026-12-06: widening vcast macro -> its XI_vcast_* instruction into a register pair, halves as words
    unsigned XI = cast<ConstantSDNode>(N->getOperand(0))->getZExtValue();
    SDValue Pair(CurDAG->getMachineNode(XI, DL, MVT::v2i64, N->getOperand(1)), 0);
    for (unsigned K = 0; K < 2; ++K)
      ReplaceUses(SDValue(N, K), CurDAG->getTargetExtractSubreg(K ? APARA::sub1 : APARA::sub0, DL, MVT::i64, Pair));
    CurDAG->RemoveDeadNode(N);
    return;
  }
  case APARAISD::VCASTN_16: case APARAISD::VCASTN_32: {
    // vector $cast narrowing: the two halves as a register pair, one instruction
    SDValue GPR = CurDAG->getTargetConstant(APARA::GPRRegClassID, DL, MVT::i32);
    SDValue H[2];
    for (unsigned K = 0; K < 2; ++K)
      H[K] = SDValue(CurDAG->getMachineNode(TargetOpcode::COPY_TO_REGCLASS, DL, MVT::i64, N->getOperand(K), GPR), 0);
    SDValue Ops[] = {CurDAG->getTargetConstant(APARA::DPRRegClassID, DL, MVT::i32),
                     H[0], CurDAG->getTargetConstant(APARA::sub0, DL, MVT::i32),
                     H[1], CurDAG->getTargetConstant(APARA::sub1, DL, MVT::i32)};
    SDValue Pair(CurDAG->getMachineNode(TargetOpcode::REG_SEQUENCE, DL, MVT::v2i64, Ops), 0);
    unsigned Opc = N->getOpcode() == APARAISD::VCASTN_16 ? APARA::CASTN_16 : APARA::CASTN_32;
    ReplaceNode(N, CurDAG->getMachineNode(Opc, DL, N->getValueType(0), Pair));
    return;
  }
  case ISD::Constant:
    ReplaceNode(N, materialize(cast<ConstantSDNode>(N)->getSExtValue(), DL));
    return;
  case ISD::FrameIndex: {
    int FI = cast<FrameIndexSDNode>(N)->getIndex();
    SDValue TFI = CurDAG->getTargetFrameIndex(FI, MVT::i64);
    ReplaceNode(N, CurDAG->getMachineNode(APARA::ADDri, DL, MVT::i64, TFI,
                                          CurDAG->getTargetConstant(0, DL, MVT::i64)));
    return;
  }
  default:
    break;
  }
  SelectCode(N);
}

FunctionPass *llvm::createAPARAISelDag(APARATargetMachine &TM, CodeGenOptLevel OL) {
  return new APARADAGToDAGISel(TM, OL);
}
