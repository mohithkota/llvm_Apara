#!/usr/bin/env python3
"""opt_fold.py NAMESFILE FILE... -- APARA wash (2026-12-07): fold driver queries of REMOVED options (names in NAMESFILE,
TableGen record names; BoolFOption defm X also gives fX / fno_X) to the value the query has when the option is absent:
  A.hasFlag(OPT_p, OPT_n[, D]) -> D (default true)    A.hasArg[NoClaim](OPT_x, ...) -> false
  A.getLastArg[NoClaim](OPT_x, ...) -> nullptr          X->getOption().matches(OPT_x) -> false
Only when EVERY option named in the call was removed. Exact: an option that no longer exists is never on the command
line. Run dead_fold.py afterwards."""
import re, sys
names = set(open(sys.argv[1]).read().split())
gone = set()
for n in names:
    gone |= {n, 'f' + n, 'fno_' + n}
OPT = r'(?:(?:clang::)?(?:driver::)?options::)?OPT_(\w+)'
OBJ = r'(?:[A-Za-z_]\w*(?:\(\))?(?:\.|->))+'
def allgone(args):
    ids = re.findall(OPT, args)
    return ids and all(i in gone for i in ids) and re.fullmatch(r'\s*' + OPT + r'(?:\s*,\s*' + OPT + r')*\s*', args)
def fold(s):
    def hf(m):
        a, b, d = m.group(2), m.group(3), m.group(4)
        return (d or 'true') if a in gone and b in gone else m.group(0)
    s = re.sub(r'(' + OBJ + r')hasFlag\(\s*' + OPT + r'\s*,\s*' + OPT + r'\s*(?:,\s*(true|false)\s*)?\)', hf, s)
    def ha(m):
        return 'false' if allgone(m.group(2)) else m.group(0)
    s = re.sub(r'(' + OBJ + r')hasArg(?:NoClaim)?\(([^()]*)\)', ha, s)
    def gl(m):
        return 'nullptr' if allgone(m.group(2)) else m.group(0)
    s = re.sub(r'(' + OBJ + r')getLastArg(?:NoClaim)?\(([^()]*)\)', gl, s)
    def mt(m):
        return 'false' if m.group(2) in gone else m.group(0)
    s = re.sub(r'(' + OBJ + r'getOption\(\)\.)matches\(\s*' + OPT + r'\s*\)', mt, s)
    return s
for f in sys.argv[2:]:
    o = open(f).read(); s = fold(o)
    if s != o:
        open(f, 'w').write(s); print(f)
