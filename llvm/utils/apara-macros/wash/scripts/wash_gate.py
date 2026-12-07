#!/usr/bin/env python3
"""wash_gate.py -- the commit gate of the LLVM wash (owner 2026-12-06: no commit before EVERY pre-tuned value is gone).

Run from llvm/ of the wash worktree:
  python3 utils/apara-macros/wash/scripts/wash_gate.py --init   # (once) build ledger.csv from the W1 CSVs
  python3 utils/apara-macros/wash/scripts/wash_gate.py          # the gate: exit 0 only when the wash is complete

ledger.csv: one row per decision value (knob / literal / TTI default). Key = file + value + the code line's text
(normalised), so it survives line moves. `status` is set by hand during W2/W3, one of
  open        not yet read                                            -> FAILS the gate
  S           semantics (width, opcode, IR rule) -- `why` says which   -> passes
  C           compile-time cap, proven not to change APARA code         -> passes (`why` = the proof)
  APARA       replaced by an APARA-derived / measured value -- `why` = derivation or sweep result -> passes
  removed     heuristic deleted, makes no sense on APARA -- `why`      -> passes
  unreachable code that CANNOT run for APARA -- `why` = a static proof (GPU-only, scalable vectors, a hook APARA
              overrides ...). Coverage ("not executed on N programs") is NOT a proof: a new program may reach it
              (owner 2026-12-06). Column `executed` (coverage) only orders the work: executed rows first.
  F / U       foreign tuning still in place / unclear                   -> FAILS the gate
Every pass status needs a non-empty `why`.

The gate re-scans the CURRENT source with the same finders as w1_inventory.py. It fails when:
  1. a ledger row is open / F / U, or a passing status has no `why`;
  2. the source holds a decision value that is not in the ledger (new or missed value: nothing slips through);
  3. a ledger row marked APARA / removed still finds its ORIGINAL code line unchanged in the source.
"""
import csv, hashlib, os, re, subprocess, sys

ROOT = os.getcwd()
WASH = os.path.join(ROOT, 'utils/apara-macros/wash')
LEDGER = os.path.join(WASH, 'ledger.csv')
PASS = {'S', 'C', 'APARA', 'removed', 'unreachable'}
FIELDS = ['id', 'kind', 'file', 'line', 'name', 'value', 'key', 'code', 'status', 'why', 'executed']


def norm(code):
    return re.sub(r'\s+', ' ', code).strip()


def key(f, v, code):
    return hashlib.sha1(f'{f}|{v}|{norm(code)}'.encode()).hexdigest()[:16]


def scan():
    """Run the W1 finders on the current source; return {key: row}."""
    subprocess.run([sys.executable, os.path.join(WASH, 'scripts/w1_inventory.py')], check=True,
                   stdout=subprocess.DEVNULL)
    src = {}

    def line_of(f, n):
        if f not in src:
            src[f] = open(os.path.join(ROOT, f), errors='replace').read().split('\n')
        n = int(n)
        return src[f][n - 1] if 0 < n <= len(src[f]) else ''

    out = {}
    for r in csv.DictReader(open(os.path.join(WASH, 'knobs.csv'))):
        if r['class_guess'] == 'APARA':
            continue                          # APARA's own knobs: derived from the machine model (W2 step 8 checks)
        code = line_of(r['file'], r['line']) + ' ' + r['var']
        k = key(r['file'], r['default'], code)
        out[k] = dict(kind='knob', file=r['file'], line=r['line'], name=r['flag'] or r['var'], value=r['default'],
                      key=k, code=norm(code)[:200])
    for r in csv.DictReader(open(os.path.join(WASH, 'literals.csv'))):
        k = key(r['file'], r['value'], r['code'])
        out.setdefault(k, dict(kind='literal', file=r['file'], line=r['line'], name='', value=r['value'], key=k,
                               code=norm(r['code'])[:200]))
    for r in csv.DictReader(open(os.path.join(WASH, 'tti_defaults.csv'))):
        if r['apara_overrides'] == 'yes':
            continue                          # never reached on APARA: APARA TTI answers instead
        k = key(r['file'], r['returns'], r['hook'])
        out[k] = dict(kind='tti', file=r['file'], line=r['line'], name=r['hook'], value=r['returns'], key=k,
                      code=r['hook'])
    return out


def load():
    return {r['key']: r for r in csv.DictReader(open(LEDGER))} if os.path.exists(LEDGER) else {}


def save(rows):
    with open(LEDGER, 'w', newline='') as fh:
        w = csv.DictWriter(fh, FIELDS); w.writeheader()
        for r in sorted(rows.values(), key=lambda r: r['id']):
            w.writerow({k: r.get(k, '') for k in FIELDS})


def main():
    cur = scan(); led = load()
    if '--init' in sys.argv:
        n = max([int(r['id'][1:]) for r in led.values()] or [0])
        for k, r in sorted(cur.items(), key=lambda kv: (kv[1]['file'], int(kv[1]['line']))):
            if k not in led:
                n += 1; led[k] = dict(r, id=f'W{n:05d}', status='open', why='')
        save(led); print(f'ledger.csv: {len(led)} rows'); return
    fails = []
    for k, r in led.items():
        if r['status'] not in PASS:
            fails.append(('not-done', r))
        elif not r['why'].strip():
            fails.append(('no-why', r))
        elif r['status'] in ('APARA', 'removed') and k in cur:
            fails.append(('original-still-in-source', r))
    for k, r in cur.items():
        if k not in led:
            fails.append(('not-in-ledger', dict(r, id='-', status='-')))
    by = {}
    for why, r in fails:
        by.setdefault(why, []).append(r)
    st = {}
    for r in led.values():
        st[r['status']] = st.get(r['status'], 0) + 1
    print('ledger status:', ' '.join(f'{k}={v}' for k, v in sorted(st.items())))
    if not fails:
        print('WASH GATE: PASS -- no pre-tuned value left'); return 0
    for why, rs in by.items():
        print(f'FAIL {why}: {len(rs)}')
        for r in rs[:5]:
            print(f"   {r['id']} {r['file']}:{r['line']} {r['name']} = {r['value']}  [{r['status']}]")
    print('WASH GATE: FAIL -- do not commit'); return 1


if __name__ == '__main__':
    sys.exit(main())
