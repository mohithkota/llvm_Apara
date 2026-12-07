#!/usr/bin/env python3
"""make_xlsx.py -- build survey/LLVM_WASH_SURVEY.xlsx from the survey CSVs (run from the wash worktree root, venv python)."""
import csv, re, collections
from openpyxl import Workbook
from openpyxl.styles import Font, PatternFill, Alignment
W = 'llvm/utils/apara-macros/wash'
S = f'{W}/survey'
rows = list(csv.DictReader(open(f'{S}/values_final.csv')))
files = list(csv.DictReader(open(f'{S}/lines_by_file.csv')))
foreign = list(csv.DictReader(open(f'{S}/foreign.csv')))
tti = list(csv.DictReader(open(f'{W}/tti_defaults.csv')))
passes = list(csv.DictReader(open(f'{W}/pass_files.csv')))
MAP = [(r'inlin', 'IMEM budget (APARAFacts::ImemWords 4096) + measured $call price (APARAPriceTable.inc)'),
       (r'unroll|peel|trip|rotat', 'IMEM budget 4096 words / 8 per bundle, IssueWidth 8, PoolRegs 28 -- or simulator sweep'),
       (r'branch|probab|speculat|select|if-?conv|PHI|phi-node|hoist|sink|likely|weight', 'BranchLostSlots = IssueWidth/2 = 4 slots; no branch predictor (taken branch adds 0 ticks)'),
       (r'cost|TCC|price|Expensive|penalty|bonus', 'APARAPriceTable.inc (measured instruction prices) / isa_spec.json'),
       (r'regist|pressure|spill', 'PoolRegs 28 (+28), Latency 1'),
       (r'memcpy|memset|memcmp|load|store|bytes|width', 'WordBytes 8, MemLanes 4 (<=4 mem ops / bundle), U128 16 / U256 32 bytes'),
       (r'vector|VF|SLP|interleav|lane|reduction', 'WordBits 64 (SWAR lanes), MemLanes 4, $dot family (isa_spec.json)'),
       (r'div|rem', 'DivLanes 1, DivNativeDepth 1 / DivExpandedDepth 4'),
       (r'sched|latency|IPC|critical', 'Latency 1, IssueWidth 8, CtiPerBundle 1'),
       (r'switch|jump.?table|lookup|cluster', 'no jump / lookup tables (APARA TTI shouldBuildLookupTables=false); compare chain in branch slots'),
       (r'stack|alloca|frame', 'DMEM / stack model of APARAFrameLowering')]
def apara_src(r):
    t = r.get('note', '') + ' ' + r['code']
    for p, s in MAP:
        if re.search(p, t, re.I): return s
    return 'measure on the APARA simulator (sweep on the frozen measuring set)'
wb = Workbook(); B = Font(bold=True); H = PatternFill('solid', fgColor='DDE6F0')
def sheet(name, head, data, widths=None):
    ws = wb.create_sheet(name); ws.append(head)
    for c in ws[1]: c.font = B; c.fill = H
    for d in data: ws.append(d)
    ws.freeze_panes = 'A2'; ws.auto_filter.ref = ws.dimensions
    for i, w in enumerate(widths or []): ws.column_dimensions[chr(65 + i)].width = w
    return ws
cls = collections.Counter(r['read'] for r in rows)
exe = collections.Counter(r['read'] for r in rows if r['executed'] == 'yes')
meth = collections.Counter((r['read'], r['method']) for r in rows)
ws = wb.active; ws.title = 'README'
tot = collections.Counter()
for f in files:
    for k in ('total', 'blank', 'comment', 'preproc', 'code'): tot[k] += int(f[k])
lines = [
 ['LLVM wash survey (branch apara-llvm-wash, 2026-12-07)'], [],
 ['Every line of the source in scope is accounted for (sheet Files): files', len(files), 'lines', tot['total']],
 ['= blank', tot['blank'], 'comment', tot['comment'], 'preprocessor', tot['preproc'], 'code', tot['code']],
 ['Other-CPU back ends REMOVED from the branch: AArch64 AMDGPU ARC ARM AVR BPF CSKY DirectX Hexagon Lanai LoongArch M68k Mips MSP430 NVPTX PowerPC RISCV(code; .td tables kept for TargetParser) Sparc SPIRV SystemZ VE WebAssembly X86 XCore Xtensa'], [],
 ['Every code line holding a number (not 0/1), an on/off switch, or a target-hook default answer is a row; class:'],
 ['F', 'foreign tuning: changes the generated code, chosen on other CPUs -> REPLACE for APARA (sheet F_tuning)', cls['F'], 'executed for APARA:', exe['F']],
 ['C', 'compile-time / memory cap of the compiler itself (code changes only if the cap is hit)', cls['C'], 'executed:', exe['C']],
 ['X', 'foreign-CPU logic inside shared code (x86 / ARM / GPU ...) -> remove in the change step', cls['X'], 'executed:', exe['X']],
 ['N', 'feature APARA never uses (refused by the APARA C subset / not in the pipeline)', cls['N'], 'executed:', exe['N']],
 ['A', "APARA's own value (back end, APARA switches in generic code, hooks APARA overrides)", cls['A'], 'executed:', exe['A']],
 ['S', 'semantics / structure (bit widths, operand indices, encodings, language rules) -- in values_final.csv only (too many for a sheet)', cls['S'], 'executed:', exe['S']],
 ['U', 'unclear after rules -> still to be read by hand (sheet U_to_read)', cls['U'], 'executed:', exe['U']], [],
 ['method = hand: verdict written while reading (level line = that exact line; file / dir = whole file or directory judged); rule = mechanical rule (scripts/finalize_rules.py)'],
 ['hand rows by class', str({k: v for (k, m), v in meth.items() if m == 'hand'})],
 ['rule rows by class', str({k: v for (k, m), v in meth.items() if m == 'rule'})], [],
 ['executed = the line ran while compiling 1,626 APARA training programs (gcov, production flags). Coverage only ORDERS the work; it never closes a value (owner rule).'],
 ['APARA source = suggested origin of the replacement value (APARAFacts.h machine model, APARAPriceTable.inc, isa_spec.json) or a simulator sweep.'],
 ['Origin of each LLVM value (git history: who / which CPU / benchmark) = later step (owner: after marking).']]
for l in lines: ws.append(l)
ws['A1'].font = Font(bold=True, size=14); ws.column_dimensions['A'].width = 12; ws.column_dimensions['B'].width = 110
def vrow(r): return [r['id'], r['file'], int(r['line']), r['component'], r['number'], r['executed'], r['method'], r.get('level', ''), r.get('note', ''), apara_src(r) if r['read'] == 'F' else '', r['code']]
VH = ['id', 'file', 'line', 'component', 'value', 'executed', 'method', 'level', 'what it decides / why', 'APARA source for the new value', 'code']
VW = [11, 52, 7, 22, 10, 8, 7, 8, 70, 55, 90]
for c, name in (('F', 'F_tuning'), ('U', 'U_to_read'), ('C', 'C_caps'), ('X', 'X_foreign_values'), ('N', 'N_unused_features'), ('A', 'A_apara')):
    sel = [r for r in rows if r['read'] == c]
    sel.sort(key=lambda r: (r['executed'] != 'yes', r['component'], r['file'], int(r['line'])))
    sheet(name, VH, [vrow(r) for r in sel], VW)
sheet('X_foreign_lines', ['file', 'line', 'component', 'CPU / feature names', 'executed', 'code'],
      [[f['file'], int(f['line']), f['component'], f['names'], f['executed'], f['code']] for f in foreign], [52, 7, 24, 30, 8, 100])
pc = collections.defaultdict(collections.Counter)
for r in rows: pc[r['file']][r['read']] += 1
sheet('Files', ['file', 'component', 'total lines', 'blank', 'comment', 'preproc', 'code', 'F', 'C', 'X', 'N', 'A', 'S', 'U', 'foreign lines', 'executed lines'],
      [[f['file'], f['component'], int(f['total']), int(f['blank']), int(f['comment']), int(f['preproc']), int(f['code'])] +
       [pc[f['file']][k] for k in 'FCXNASU'] + [int(f['foreign_rows']), int(f['executed_lines'])] for f in files],
      [60, 26, 9, 7, 8, 8, 8, 5, 5, 5, 5, 5, 6, 5, 8, 9])
sheet('TTI_hooks', ['file', 'line', 'hook', 'default answer', 'TCC units', 'APARA overrides', 'body lines'],
      [[t['file'], int(t['line']), t['hook'], t['returns'], t['tcc'], t['apara_overrides'], int(t['body_lines'])] for t in tti],
      [48, 7, 44, 60, 30, 10, 8])
sheet('Pipeline', ['stage', 'pass', 'class', 'source files'], [[p['stage'], p['pass'], p['class'], p['files']] for p in passes], [9, 45, 30, 120])
wb.save(f'{S}/LLVM_WASH_SURVEY.xlsx')
print('xlsx ok', {k: v for k, v in cls.items()})
