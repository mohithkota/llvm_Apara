//===--- APARA.h - APARA ToolChain ------------------------------*- C++ -*-===//
//
// APARA (8-issue VLIW, no operating system, no C library). The driver does what the scripts used to do:
//   -fno-builtin              no C library: never turn code into memcpy / memset / library calls
//   -std=gnu11                the APARA C dialect (production), unless -std is given
//   -load APARAPolicy.so      the APARA C subset check (production's policy rules, FE3)
//   -include apara.h          the APARA C API (vi8_t.. markers, __ld/__st128/256, __dot*, ...), shipped in clang's
//                             resource include directory (lib/Headers/apara.h); -nostdinc / -fno-apara-header is
//                             not offered: every APARA program sees the same API.
// Completion step 4 (2026-11-20): one command builds the runnable image with the APARA assembler only:
//   clang --target=apara -c prog.c -o prog.obj
//     cc1: subset check + LLVM back end with the APARA packer, post-RA scheduler and image (llc's -apara-packetize
//          -apara-post-sched -apara-image), writing prog.mcode, prog.data.map, prog.layout, prog.layout.json
//     mcode_align prog.mcode > prog.aligned.mcode ; mcode_assemble prog.aligned.mcode > prog.obj
//   (tools found in $APARA_TOOLS, else on PATH). Without -c the "link" step copies the single image to -o.
//
//===----------------------------------------------------------------------===//
#ifndef LLVM_CLANG_LIB_DRIVER_TOOLCHAINS_APARA_H
#define LLVM_CLANG_LIB_DRIVER_TOOLCHAINS_APARA_H

#include "clang/Driver/Driver.h"
#include "clang/Driver/Options.h"
#include "clang/Driver/ToolChain.h"
#include "llvm/Option/ArgList.h"
#include "llvm/Support/Path.h"

namespace clang {
namespace driver {
namespace toolchains {

namespace aparatools {
std::string imageBase(const llvm::opt::ArgList &Args, const Driver &D);
}

class LLVM_LIBRARY_VISIBILITY APARAToolChain : public ToolChain {
public:
  APARAToolChain(const Driver &D, const llvm::Triple &Triple, const llvm::opt::ArgList &Args)
      : ToolChain(D, Triple, Args) {}
  // APARA wash (2026-12-07): APARA no longer derives from the GCC / ELF host toolchain (removed); the answers the
  // generic GCC toolchain gave for an unknown CPU are stated here (static code, no PIC / PIE, no unwind tables).
  bool isPICDefault() const override { return false; }
  bool isPIEDefault(const llvm::opt::ArgList &) const override { return false; }
  bool isPICDefaultForced() const override { return false; }
  bool IsIntegratedAssemblerDefault() const override { return false; }
  bool useIntegratedAs() const override { return false; }
  Tool *buildAssembler() const override;
  Tool *buildLinker() const override;

  void addClangTargetOptions(const llvm::opt::ArgList &DriverArgs, llvm::opt::ArgStringList &CC1Args,
                             Action::OffloadKind) const override {
    CC1Args.push_back("-fno-builtin");
    if (!DriverArgs.hasArg(options::OPT_std_EQ, options::OPT_ansi))
      CC1Args.push_back("-std=gnu11");
    CC1Args.push_back("-include");
    CC1Args.push_back("apara.h");
    // FE3: the APARA C subset check (production's rules, clang/tools/apara-policy) runs on every compile, before
    // code generation; a missing plugin is an error ("unable to load plugin"), never a silent skip
    SmallString<128> Plugin(getDriver().Dir);
    llvm::sys::path::append(Plugin, "..", "lib", "APARAPolicy.so");
    CC1Args.push_back("-load");
    CC1Args.push_back(DriverArgs.MakeArgString(Plugin));
    // step 4: the APARA back end writes the image files next to the output (not for -fsyntax-only / -emit-llvm)
    if (!DriverArgs.hasArg(options::OPT_fsyntax_only, options::OPT_emit_llvm, options::OPT_E)) {
      std::string B = aparatools::imageBase(DriverArgs, getDriver());
      for (const char *F : {"-apara-packetize", "-apara-post-sched", "-apara-image"}) {
        CC1Args.push_back("-mllvm");
        CC1Args.push_back(F);
      }
      for (std::pair<const char *, const char *> F : {std::pair<const char *, const char *>{"-apara-mcode=", ".mcode"},
                                                    {"-apara-data-map=", ".data.map"},
                                                    {"-apara-layout=", ".layout"},
                                                    {"-apara-layout-json=", ".layout.json"}}) {
        CC1Args.push_back("-mllvm");
        CC1Args.push_back(DriverArgs.MakeArgString(std::string(F.first) + B + F.second));
      }
    }
  }
  // APARA's own <stdint.h> / <stddef.h> / <limits.h> first (production's headers, generated from
  // compiler/apara_types.py by llvm_frontend/gen_apara_tables.py; md/DATA_TYPES.md D3): these types never come from
  // the host. Other headers are searched as before (production refuses them when they do not compile for APARA).
  void AddClangSystemIncludeArgs(const llvm::opt::ArgList &DriverArgs,
                                 llvm::opt::ArgStringList &CC1Args) const override {
    if (!DriverArgs.hasArg(options::OPT_nostdinc, options::OPT_nobuiltininc)) {
      SmallString<128> P(getDriver().ResourceDir);
      llvm::sys::path::append(P, "include", "apara");
      addSystemInclude(DriverArgs, CC1Args, P);
    }
    ToolChain::AddClangSystemIncludeArgs(DriverArgs, CC1Args);
  }
  // C only: no C++ standard library.
  void AddClangCXXStdlibIncludeArgs(const llvm::opt::ArgList &, llvm::opt::ArgStringList &) const override {}
};

} // end namespace toolchains
} // end namespace driver
} // end namespace clang

#endif // LLVM_CLANG_LIB_DRIVER_TOOLCHAINS_APARA_H
