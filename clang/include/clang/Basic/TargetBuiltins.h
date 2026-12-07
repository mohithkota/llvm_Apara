//===--- TargetBuiltins.h - Target specific builtin IDs ---------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
///
/// \file
/// Enumerates target-specific builtins in their own namespaces within
/// namespace ::clang.
///
//===----------------------------------------------------------------------===//

#ifndef LLVM_CLANG_BASIC_TARGETBUILTINS_H
#define LLVM_CLANG_BASIC_TARGETBUILTINS_H

#include <algorithm>
#include <stdint.h>
#include "clang/Basic/Builtins.h"
#include "llvm/Support/MathExtras.h"
#undef PPC

namespace clang {
  // APARA wash (2026-12-07): APARA is the only target; the NEON / ARM / SVE / SME / AArch64 / BPF / PPC / NVPTX /
  // AMDGPU / X86 / VE / RISC-V / LoongArch / Hexagon / MIPS / XCore / SystemZ / WebAssembly builtin tables and the
  // NEON / SVE type-flag classes were removed.

  /// APARA builtins (APARA-C macro layer: one per instruction x type)
  namespace APARA {
  enum {
    LastTIBuiltin = clang::Builtin::FirstTSBuiltin - 1,
  #define BUILTIN(ID, TYPE, ATTRS) BI##ID,
  #include "clang/Basic/BuiltinsAPARA.def"
    LastTSBuiltin
  };
  }

  static constexpr uint64_t LargestBuiltinID = APARA::LastTSBuiltin;

} // end namespace clang.

#endif
