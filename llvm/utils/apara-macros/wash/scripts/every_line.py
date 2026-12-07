#!/usr/bin/env python3
"""every_line.py -- the every-line survey of the wash branch (owner 2026-12-07: "no line should be left").

Run from the wash worktree root (~/llvm_src/llvm-wash):
  python3 llvm/utils/apara-macros/wash/scripts/every_line.py
Every line of every source file in scope gets exactly one line kind:
  blank | comment | preproc | code
and every code line that holds a number (other than 0 / 1) or a foreign-CPU name gets a row with a class guess:
  F?  tuning-like (threshold / cost / limit / weight / probability in a decision)
  C?  compile-time / memory cap (search depth, max iterations, SmallVector inline size ...)
  S?  semantics (bit width, enum / opcode / case label, encoding, array size, version, DWARF ...)
  X   foreign CPU logic (names x86 / ARM / GPU ... in shared code)
The guess is mechanical; the reading pass (READ.md per subsystem) confirms / corrects rows in place (column `read`).
Outputs in llvm/utils/apara-macros/wash/survey/:
  lines_by_file.csv  file, component, total, blank, comment, preproc, code, numeric rows, foreign rows, executed
  values.csv         one row per (line, number): id, file, line, component, number, class, executed, code
  foreign.csv        one row per foreign-CPU line
  check.txt          proof: for every file, blank+comment+preproc+code == total lines (no line left)
"""
import csv, json, os, re
from collections import Counter

TOP = os.getcwd()
OUT = os.path.join(TOP, 'llvm/utils/apara-macros/wash/survey')
os.makedirs(OUT, exist_ok=True)
SCOPE = ['llvm/lib', 'llvm/include', 'llvm/tools/llc', 'llvm/tools/opt', 'clang/lib', 'clang/include',
         'clang/tools/driver', 'clang/tools/apara-policy', 'clang/tools/apara-c-convert']
EXTS = ('.cpp', '.c', '.h', '.def', '.inc', '.td')
EXE = {}
ej = os.path.join(TOP, 'llvm/utils/apara-macros/wash/executed_lines.json')
if os.path.exists(ej):
    for f, ls in json.load(open(ej)).items():
        p = os.path.normpath(os.path.join('llvm', f))
        EXE[p] = set(ls)

# component = (directory prefix, name); longest prefix wins. Duties are in survey/COMPONENTS.md.
COMP = [l.split('|') for l in '''llvm/lib/Analysis|Analyses
llvm/lib/Analysis/ScalarEvolution|SCEV
llvm/lib/Analysis/InlineCost|Inliner cost model
llvm/lib/Analysis/TargetTransformInfo|TTI
llvm/include/llvm/Analysis/TargetTransformInfo|TTI
llvm/include/llvm/CodeGen/BasicTTIImpl|TTI
llvm/lib/Transforms/InstCombine|InstCombine
llvm/lib/Transforms/Utils|Transform utilities
llvm/lib/Transforms/Utils/SimplifyCFG|SimplifyCFG
llvm/lib/Transforms/Scalar|Scalar passes
llvm/lib/Transforms/IPO|IPO / inliner
llvm/lib/Transforms/Vectorize|Vectorizers
llvm/lib/Transforms/Instrumentation|Instrumentation
llvm/lib/Transforms/Coroutines|Coroutines
llvm/lib/Transforms/ObjCARC|ObjC ARC
llvm/lib/Transforms/AggressiveInstCombine|InstCombine
llvm/lib/Transforms/HipStdPar|GPU (HIP)
llvm/lib/Transforms/CFGuard|Windows CFGuard
llvm/lib/CodeGen|Machine passes
llvm/lib/CodeGen/SelectionDAG|SelectionDAG ISel
llvm/lib/CodeGen/GlobalISel|GlobalISel
llvm/lib/CodeGen/AsmPrinter|AsmPrinter / debug info
llvm/lib/CodeGen/MIRParser|MIR text
llvm/lib/CodeGen/LiveDebugValues|Debug info
llvm/lib/CodeGen/TargetLoweringBase|TargetLowering defaults
llvm/lib/CodeGen/TargetInstrInfo|Target hook defaults
llvm/lib/CodeGen/TargetRegisterInfo|Target hook defaults
llvm/lib/CodeGen/TargetSubtargetInfo|Target hook defaults
llvm/lib/CodeGen/TargetPassConfig|Back-end pipeline
llvm/include/llvm/CodeGen|Machine passes (headers)
llvm/include/llvm/CodeGen/TargetLowering|TargetLowering defaults
llvm/include/llvm/CodeGen/TargetInstrInfo|Target hook defaults
llvm/lib/Passes|Pass pipelines
llvm/lib/Target|Target framework
llvm/lib/Target/APARA|APARA back end
llvm/lib/Target/RISCV|FOREIGN: RISCV tables (kept only for TargetParser)
llvm/lib/IR|IR core
llvm/include/llvm/IR|IR core
llvm/lib/MC|MC (assembly / object)
llvm/include/llvm/MC|MC (assembly / object)
llvm/lib/Support|Support library
llvm/include/llvm/Support|Support library
llvm/include/llvm/ADT|ADT containers
llvm/lib/TargetParser|Target parser (CPU tables)
llvm/include/llvm/TargetParser|Target parser (CPU tables)
llvm/lib/Object|Object files
llvm/lib/BinaryFormat|Binary formats
llvm/lib/Bitcode|Bitcode
llvm/lib/DebugInfo|Debug info
llvm/lib/ProfileData|Profile data
llvm/lib/ExecutionEngine|JIT
llvm/lib/LTO|LTO
llvm/lib/Linker|IR linker
llvm/lib/AsmParser|IR text parser
llvm/lib/IRReader|IR text parser
llvm/lib/Frontend|Frontend helpers (OpenMP...)
llvm/lib/Option|Options
llvm/lib/Demangle|Demangle
llvm/lib/ObjectYAML|YAML
llvm/lib/Remarks|Remarks
llvm/lib/TextAPI|TextAPI
llvm/lib/ToolDrivers|Tool drivers
llvm/lib/WindowsDriver|Windows driver
llvm/lib/WindowsManifest|Windows driver
llvm/lib/Testing|Testing
llvm/lib/FileCheck|Testing
llvm/lib/Extensions|Extensions
llvm/lib/InterfaceStub|InterfaceStub
llvm/lib/DWARFLinker|Debug info
llvm/lib/DWP|Debug info
llvm/lib/XRay|XRay
llvm/lib/MCA|MCA
llvm/lib/FuzzMutate|Fuzzing
llvm/lib/Debuginfod|Debug info
llvm/lib/CodeGenTypes|IR core
llvm/include/llvm/Transforms|Transforms (headers)
llvm/include/llvm/Analysis|Analyses (headers)
llvm/include/llvm/IR/Intrinsics|Intrinsics tables
llvm/include/llvm|LLVM headers (other)
llvm/tools|Tools (llc / opt)
clang/lib/CodeGen|clang CodeGen
clang/lib/CodeGen/Targets|clang CodeGen ABI per CPU
clang/lib/Basic/Targets|clang target info per CPU
clang/lib/Driver|clang Driver
clang/lib/Driver/ToolChains|clang toolchains per OS/CPU
clang/lib/Sema|clang Sema
clang/lib/AST|clang AST
clang/lib/Lex|clang Lexer
clang/lib/Parse|clang Parser
clang/lib/Basic|clang Basic
clang/lib/Frontend|clang Frontend
clang/lib/Headers|clang builtin headers
clang/lib/StaticAnalyzer|clang static analyzer
clang/lib|clang (other)
clang/include|clang headers
clang/tools|clang tools / APARA tools'''.split('\n')]
COMP.sort(key=lambda c: -len(c[0]))


def comp(f):
    for p, n in COMP:
        if f.startswith(p):
            return n
    return 'other'


FOREIGN = re.compile(r'\b(x86|X86|x86_64|i386|i686|AArch64|aarch64|ARM|arm64|Thumb|AMDGPU|amdgcn|NVPTX|nvptx|CUDA|HIP|'
                     r'PowerPC|PPC|ppc64|Mips|mips|Hexagon|RISCV|riscv|SystemZ|s390x|WebAssembly|wasm|SPIRV|SPIR|'
                     r'Sparc|Lanai|XCore|MSP430|AVR|BPF|LoongArch|CSKY|M68k|Xtensa|DirectX|DXIL|VE\b|'
                     r'SSE\d*|AVX\w*|NEON|SVE\d?|MMX|x87|AltiVec|VSX|Intel|AMD\b|Apple|Darwin|MSVC|Windows|'
                     r'Skylake|Haswell|Cortex|Zen\d?|GPU|gpu|divergen\w*|warp|wavefront)\b')
NUM = re.compile(r'(?<![\w.])(0[xX][0-9a-fA-F]+|\d+\.\d+(?:[eE][-+]?\d+)?|\d+)(?:[uUlLfF]{0,3})(?![\w.])')
TUNE_CTX = re.compile(r'(Threshold|Thresh|Cost|Budget|Bonus|Penalty|Weight|Factor|Percent|Prob|Freq|Limit|Max|Min|'
                      r'Count|Size|Depth|Trip|Unroll|Inline|Spec|Latency|Benefit|Profit|Heur|Ratio|Scale|Aggress|'
                      r'cl::init|>|<|TCC_)')
CAP_CTX = re.compile(r'(Depth|MaxIter|Iterations|Visit|Scan|Walk|Search|Recurs|Steps|Lookup|Uses|NumUses|'
                     r'SmallVector|SmallSet|SmallPtrSet|SmallDenseMap|SmallString|reserve\(|Cap\b|Budget.*Compile)', re.I)
SEM_CTX = re.compile(r'(\bcase\b|enum\b|Bits?\b|Width|getInt\d|APInt|Intrinsic::|DW_|ELF|COFF|MachO|0x|'
                     r'getScalarSizeInBits|getBitWidth|getIntegerBitWidth|Align\(|alignTo|sizeof|\[\d+\]|Version|'
                     r'Opcode|::Op\w*|isInt<|isUInt<|getZExtValue|getSExtValue|static_assert|llvm_unreachable|'
                     r'errs\(\)|dbgs\(\)|report_fatal_error|\"[^\"]*\d[^\"]*\")')


HOOKF = re.compile(r'(TargetTransformInfoImpl\.h|BasicTTIImpl\.h|CodeGen/TargetLowering\.h|TargetLoweringBase\.cpp|CodeGen/TargetInstrInfo\.h|CodeGen/TargetInstrInfo\.cpp|TargetRegisterInfo\.h|TargetSubtargetInfo\.h|TargetSubtargetInfo\.cpp|TargetFrameLowering\.h)$')


def kinds(text):
    """Line kinds with C/C++ comment state (block comments, // comments, preprocessor, blank)."""
    out = []; inblk = False
    for l in text.split('\n'):
        s = l.strip()
        if inblk:
            out.append('comment')
            if '*/' in s:
                inblk = False
                rest = s.split('*/', 1)[1].strip()
                if rest and not rest.startswith('//'):
                    out[-1] = 'code'
            continue
        if not s:
            out.append('blank'); continue
        if s.startswith('//'):
            out.append('comment'); continue
        if s.startswith('/*'):
            if '*/' not in s:
                inblk = True; out.append('comment'); continue
            rest = s.split('*/', 1)[1].strip()
            out.append('code' if rest and not rest.startswith('//') else 'comment'); continue
        if s.startswith('#'):
            out.append('preproc'); continue
        out.append('code')
        if '/*' in s and '*/' not in s.split('/*', 1)[1]:
            inblk = True
    return out


files = []
for d in SCOPE:
    for dp, _, fs in os.walk(os.path.join(TOP, d)):
        for f in fs:
            if f.endswith(EXTS):
                files.append(os.path.relpath(os.path.join(dp, f), TOP))
files.sort()

lf = open(os.path.join(OUT, 'lines_by_file.csv'), 'w', newline='')
vf = open(os.path.join(OUT, 'values.csv'), 'w', newline='')
ff = open(os.path.join(OUT, 'foreign.csv'), 'w', newline='')
LW, VW, FW = csv.writer(lf), csv.writer(vf), csv.writer(ff)
LW.writerow(['file', 'component', 'total', 'blank', 'comment', 'preproc', 'code', 'numeric_rows', 'foreign_rows',
             'executed_lines'])
VW.writerow(['id', 'file', 'line', 'component', 'number', 'class', 'executed', 'read', 'code'])
FW.writerow(['file', 'line', 'component', 'names', 'executed', 'code'])
tot = Counter(); cls = Counter(); vid = 0; bad = []
for f in files:
    text = open(os.path.join(TOP, f), errors='replace').read()
    if text.endswith('\n'):
        text = text[:-1]
    ks = kinds(text); L = text.split('\n'); c = Counter(ks); E = EXE.get(f, set())
    if sum(c.values()) != len(L):
        bad.append(f)
    nrows = frows = 0; cp = comp(f)
    for i, (k, l) in enumerate(zip(ks, L), 1):
        if k != 'code':
            continue
        code = l.split('//', 1)[0]
        ex = 'yes' if i in E else ('no' if E else 'n/a')
        fm = FOREIGN.findall(code)
        if fm:
            frows += 1; FW.writerow([f, i, cp, ' '.join(sorted(set(fm))), ex, l.strip()[:200]])
        sw = re.search(r'cl::init\((true|false)\)', code) or (HOOKF.search(f) and
             re.search(r'return\s+(true|false|0|1|nullptr|None|std::nullopt)\s*;', code))
        if sw:
            vid += 1; nrows += 1; cls['F?'] += 1
            VW.writerow([f'V{vid:07d}', f, i, cp, sw.group(1), 'F?', ex, '', l.strip()[:200]])
        for m in NUM.finditer(re.sub(r'"(?:[^"\\]|\\.)*"', '""', code)):
            n = m.group(1)
            if n in ('0', '1'):
                continue
            if fm and not SEM_CTX.search(code):
                k2 = 'X'
            elif SEM_CTX.search(code) and not re.search(r'cl::init', code):
                k2 = 'S?'
            elif CAP_CTX.search(code):
                k2 = 'C?'
            elif TUNE_CTX.search(code):
                k2 = 'F?'
            else:
                k2 = 'U?'
            vid += 1; nrows += 1; cls[k2] += 1
            VW.writerow([f'V{vid:07d}', f, i, cp, n, k2, ex, '', l.strip()[:200]])
    LW.writerow([f, cp, len(L), c['blank'], c['comment'], c['preproc'], c['code'], nrows, frows, len(E)])
    for k in ('blank', 'comment', 'preproc', 'code'):
        tot[k] += c[k]
    tot['total'] += len(L); tot['files'] += 1
for h in (lf, vf, ff):
    h.close()
with open(os.path.join(OUT, 'check.txt'), 'w') as fh:
    fh.write(f"files {tot['files']} lines {tot['total']} = blank {tot['blank']} + comment {tot['comment']} + "
             f"preproc {tot['preproc']} + code {tot['code']}\n")
    fh.write(f"every line classified: {'YES' if not bad and tot['blank']+tot['comment']+tot['preproc']+tot['code']==tot['total'] else 'NO'}\n")
    fh.write(f"numeric rows {vid}: " + ' '.join(f'{k}={v}' for k, v in sorted(cls.items())) + '\n')
    for b in bad:
        fh.write('MISMATCH ' + b + '\n')
print(open(os.path.join(OUT, 'check.txt')).read())
