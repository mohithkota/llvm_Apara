//===--- APARA.h - APARA (8-issue VLIW) TargetInfo --------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
//
// APARA C data model (complier_hybrid md/DATA_TYPES.md, table 1 and section 3):
//   char 8 (signed), short 16, int 32, long 32, long long 64, pointers 64,
//   big-endian bytes inside a 64-bit word, size_t = unsigned int (decision D2),
//   long double = double (APARA refuses long double; this only keeps clang's
//   type system total). There is no LLVM backend: clang emits LLVM IR only.
//   Replaces the borrowed x86_64-w64-mingw32 target of the hybrid front end.
//
//===----------------------------------------------------------------------===//

#ifndef LLVM_CLANG_LIB_BASIC_TARGETS_APARA_H
#define LLVM_CLANG_LIB_BASIC_TARGETS_APARA_H

#include "clang/Basic/TargetInfo.h"
#include "clang/Basic/TargetOptions.h"
#include "llvm/Support/Compiler.h"
#include "llvm/TargetParser/Triple.h"

namespace clang {
namespace targets {

class LLVM_LIBRARY_VISIBILITY APARATargetInfo : public TargetInfo {
public:
  APARATargetInfo(const llvm::Triple &Triple, const TargetOptions &)
      : TargetInfo(Triple) {
    BigEndian = true;
    NoAsmVariants = true;
    TLSSupported = true;   // syntax only: the APARA subset check (APARAPolicy) refuses _Thread_local (D6) with
                           // production's message; with false Sema drops the declaration and no check sees it
    PointerWidth = PointerAlign = 64;
    IntWidth = IntAlign = 32;
    LongWidth = LongAlign = 32;
    LongLongWidth = LongLongAlign = 64;
    LongDoubleWidth = LongDoubleAlign = 64;
    LongDoubleFormat = &llvm::APFloat::IEEEdouble();
    SizeType = UnsignedInt;
    PtrDiffType = SignedInt;
    IntPtrType = SignedLongLong;
    IntMaxType = SignedLongLong;
    Int64Type = SignedLongLong;
    WCharType = SignedInt;
    MaxAtomicPromoteWidth = MaxAtomicInlineWidth = 64;
    SuitableAlign = 64;
    // Array variables of at least one word are word-aligned (as x86 does at 16 bytes): an access to a[2k] as a
    // packed <2 x i32> / <4 x i16> / <8 x i8> word is then provably aligned, so it stays one $ld / $st instead of
    // being split (APARA has no unaligned access, APARA_ISA_VERIFIED.md 1 #18). Struct members are not affected.
    LargeArrayMinWidth = 64;
    LargeArrayAlign = 64;
    resetDataLayout("E-m:e-p:64:64-i64:64-n8:16:32:64-S64");
  }

  void getTargetDefines(const LangOptions &Opts,
                        MacroBuilder &Builder) const override;

  ArrayRef<Builtin::Info> getTargetBuiltins() const override;   // APARA-C macro layer (BuiltinsAPARA.def)

  BuiltinVaListKind getBuiltinVaListKind() const override {
    return TargetInfo::VoidPtrBuiltinVaList;
  }

  std::string_view getClobbers() const override { return ""; }

  ArrayRef<const char *> getGCCRegNames() const override {
    return std::nullopt;
  }

  ArrayRef<TargetInfo::GCCRegAlias> getGCCRegAliases() const override {
    return std::nullopt;
  }

  bool validateAsmConstraint(const char *&Name,
                             TargetInfo::ConstraintInfo &Info) const override {
    return false;
  }

  bool hasProtectedVisibility() const override { return false; }
  // 2026-11-23: processor models known to the back end (APARA.td): "generic" (default) and "apara-sm" (same machine,
  // scheduling model with per-instruction processor resources; LLVM_COST_AUDIT_20261123.md)
  bool isValidCPUName(StringRef Name) const override { return Name == "generic" || Name == "apara-sm"; }
  bool setCPU(const std::string &Name) override { return isValidCPUName(Name); }
};

} // namespace targets
} // namespace clang
#endif // LLVM_CLANG_LIB_BASIC_TARGETS_APARA_H
