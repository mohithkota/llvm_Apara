import sys,re
# usage: mk.py N kernelfile  -> agent/vN/dg001_hist_clamp.c
n,kf=sys.argv[1],sys.argv[2]
src=open('dg001_hist_clamp.c').read()
a=src.index('/* KERNEL BEGIN */')+len('/* KERNEL BEGIN */\n'); b=src.index('/* KERNEL END */')
out='#include <apara_c.h>\n'+src[:a]+open(kf).read()+src[b:]
import os,shutil
os.makedirs(f'agent/v{n}',exist_ok=True)
open(f'agent/v{n}/dg001_hist_clamp.c','w').write(out)
shutil.copy('dg001_hist_clamp.inputs.json',f'agent/v{n}/')
