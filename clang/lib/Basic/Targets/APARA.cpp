//===--- APARA.cpp - APARA (8-issue VLIW) TargetInfo ----------------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#include "APARA.h"
#include "clang/Basic/MacroBuilder.h"

#include "clang/Basic/TargetBuiltins.h"
using namespace clang;
using namespace clang::targets;

static constexpr Builtin::Info APARABuiltinInfo[] = {
#define BUILTIN(ID, TYPE, ATTRS)                                               \
  {#ID, TYPE, ATTRS, nullptr, HeaderDesc::NO_HEADER, ALL_LANGUAGES},
#include "clang/Basic/BuiltinsAPARA.def"
};

ArrayRef<Builtin::Info> APARATargetInfo::getTargetBuiltins() const {
  return llvm::ArrayRef(APARABuiltinInfo, clang::APARA::LastTSBuiltin - Builtin::FirstTSBuiltin);
}

void APARATargetInfo::getTargetDefines(const LangOptions &Opts,
                                       MacroBuilder &Builder) const {
  // Freestanding VLIW: no OS, no C library (md/APARA_REJECTIONS.md R1).
  Builder.defineMacro("__APARA__");
  Builder.defineMacro("__apara__");
  Builder.defineMacro("__ELF__");
}
