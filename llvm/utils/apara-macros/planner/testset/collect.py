import re,json,os,sys
def fam(d,c):
    f=f"{d}/watch_{c}.txt"; src=f"{d}/{c}.c" if c!="c1" else f"{d}/c1/src/{d}.c"
    mix=open(f).read() if os.path.exists(f) else ""
    s=open(src).read() if os.path.exists(src) else ""
    F=[]
    if "dot (vector" in mix: F.append("$dot")
    if "vector arith" in mix: F.append("lane $v (+,*)")
    if "$vreduce" in mix or "vreduce" in mix.lower(): F.append("$vreduce")
    if "pack" in mix: F.append("$pack")
    if "slice" in mix: F.append("$slice")
    if "cmov" in mix: F.append("$cmov")
    if "cast" in mix: F.append("vector $cast")
    if "ap_ld_be" in s or c=="c1" and "word loads" in open(f"{d}/c1/REPORT1.md").read() and False: F.append("word loads")
    if "ap_cmov" in s and "$cmov" not in F: F.append("$cmov")
    return F
def row(d,c):
    r=open(f"{d}/{c}/result.txt").read().split("\n")[0]
    ok=os.path.exists(f"{d}/check_{c}.txt") and "VERDICT: CORRECT" in open(f"{d}/check_{c}.txt").read() or c=="c1" and r.startswith("PASS")
    k=open(f"{d}/{c}/kernel.txt").read(); m=re.search(r'kernel ticks (\d+)\s+instructions (\d+)\s+IPB ([\d.]+)',k)
    if not m: return dict(c=c,ok=False,t=None,ipb="-",metric="-",fam=[])
    kt=int(m[1]); metric="kernel"
    if kt==0:
        mm=re.search(r'ticks=(\d+).*dyn_instr=(\d+) ipb=([\d.]+)',r)
        if mm: kt=int(mm[1]); metric="total"; ipb=mm[3]
        else: kt=None; ipb="-"
    else: ipb=m[3]
    blocks={"c1":"-"}
    return dict(c=c,ok=bool(ok) and kt is not None,t=kt,ipb=ipb,metric=metric,fam=fam(d,c))
prog=sys.argv[1]; blocks=json.loads(sys.argv[2]); types=json.loads(sys.argv[3])
cands=["c1"]+[x[:-2] for x in sorted(os.listdir(prog)) if x.endswith(".c") and x!=prog+".c" and os.path.isdir(f"{prog}/{x[:-2]}")]
rows=[row(prog,c) for c in cands]
good=[r for r in rows if r["ok"]]
best=min(good,key=lambda r:r["t"]); c1=rows[0]
out=[f"# {prog}  (metric: {c1['metric']} ticks)\n","| candidate | blocks | families in machine code / source | types | correct | ticks | IPB |","|---|---|---|---|---|---|---|"]
for r in rows:
    mark=" **BEST**" if r is best else ""
    out.append(f"| {r['c']}{mark} | {blocks.get(r['c'],'?')} | {', '.join(r['fam']) or '-'} | {types.get(r['c'],'-')} | {'yes' if r['ok'] else 'NO'} | {r['t']} | {r['ipb']} |")
w5=[r["c"] for r in good if r["t"]<=best["t"]*1.05]
added=[x for x in best["fam"] if x not in c1["fam"]]
out.append(f"\nBest: {best['c']} ({best['t']} vs c1 {c1['t']}, x{c1['t']/best['t']:.2f}). Families added over c1: {added}\n\nWithin 5%: {w5}\n")
open(f"{prog}/RESULT.md","w").write("\n".join(out))
rec=dict(prog=prog,c1_kernel_ticks=c1["t"],best=best["c"],best_kernel_ticks=best["t"],best_families=best["fam"],best_families_added=added,within5=w5,candidates=len(rows),ticks_metric=c1["metric"])
open("answers.jsonl","a").write(json.dumps(rec)+"\n"); print(json.dumps(rec))
