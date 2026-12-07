//===--- APARA.cpp - APARA ToolChain: assembler / image steps -------------===//
// Completion step 4 (2026-11-20): the APARA assembler (mcode_align + mcode_assemble) is the only assembler.
//===----------------------------------------------------------------------===//
#include "APARA.h"
#include "CommonArgs.h"
#include "clang/Driver/Compilation.h"
#include "clang/Driver/Driver.h"
#include "clang/Driver/InputInfo.h"
#include "llvm/Support/Path.h"
#include "llvm/Support/Process.h"

using namespace clang::driver;
using namespace clang::driver::toolchains;
using namespace llvm::opt;

// image files are named after -o (extension dropped), else after the first input in the current directory
std::string aparatools::imageBase(const ArgList &Args, const Driver &D) {
  llvm::SmallString<256> B;
  if (const Arg *O = Args.getLastArg(options::OPT_o)) {
    B = O->getValue();
  } else {
    for (const Arg *A : Args.filtered(options::OPT_INPUT)) {
      B = llvm::sys::path::filename(A->getValue());
      break;
    }
  }
  llvm::sys::path::replace_extension(B, "");
  return std::string(B);
}

static std::string aparaTool(const ToolChain &TC, const char *Name) {
  if (std::optional<std::string> Dir = llvm::sys::Process::GetEnv("APARA_TOOLS")) {
    llvm::SmallString<256> P(*Dir);
    llvm::sys::path::append(P, Name);
    return std::string(P);
  }
  return TC.GetProgramPath(Name);
}

namespace {
class APARAAssembler : public Tool {
public:
  APARAAssembler(const ToolChain &TC) : Tool("apara::Assembler", "mcode_align + mcode_assemble", TC) {}
  bool hasIntegratedCPP() const override { return false; }
  void ConstructJob(Compilation &C, const JobAction &JA, const InputInfo &Output, const InputInfoList &Inputs,
                    const ArgList &Args, const char *LinkingOutput) const override {
    std::string B = aparatools::imageBase(Args, getToolChain().getDriver());
    const char *Mcode = Args.MakeArgString(B + ".mcode"), *Aligned = Args.MakeArgString(B + ".aligned.mcode");
    const char *AlignErr = Args.MakeArgString(B + ".align.err");
    ArgStringList A1{Mcode};
    auto Align = std::make_unique<Command>(JA, *this, ResponseFileSupport::None(),
                                           Args.MakeArgString(aparaTool(getToolChain(), "mcode_align")), A1, Inputs,
                                           Output);
    Align->setRedirectFiles({std::nullopt, std::string(Aligned), std::string(AlignErr)});
    C.addCommand(std::move(Align));
    ArgStringList A2{Aligned};
    auto As = std::make_unique<Command>(JA, *this, ResponseFileSupport::None(),
                                        Args.MakeArgString(aparaTool(getToolChain(), "mcode_assemble")), A2, Inputs,
                                        Output);
    As->setRedirectFiles({std::nullopt, std::string(Output.getFilename()), std::string(B + ".as.err")});
    C.addCommand(std::move(As));
  }
};
// one translation unit = one image: "linking" copies it to the requested output
class APARALinker : public Tool {
public:
  APARALinker(const ToolChain &TC) : Tool("apara::Linker", "image copy", TC) {}
  bool hasIntegratedCPP() const override { return false; }
  bool isLinkJob() const override { return true; }
  void ConstructJob(Compilation &C, const JobAction &JA, const InputInfo &Output, const InputInfoList &Inputs,
                    const ArgList &Args, const char *LinkingOutput) const override {
    if (Inputs.size() != 1) {
      getToolChain().getDriver().Diag(clang::diag::err_drv_invalid_argument_to_option)
          << "multiple inputs" << "APARA builds one image from one translation unit";
      return;
    }
    ArgStringList A{Inputs[0].getFilename(), Output.getFilename()};
    C.addCommand(std::make_unique<Command>(JA, *this, ResponseFileSupport::None(),
                                           Args.MakeArgString(getToolChain().GetProgramPath("cp")), A, Inputs,
                                           Output));
  }
};
} // namespace

Tool *APARAToolChain::buildAssembler() const { return new APARAAssembler(*this); }
Tool *APARAToolChain::buildLinker() const { return new APARALinker(*this); }
