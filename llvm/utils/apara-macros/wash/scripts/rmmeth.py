#!/usr/bin/env python3
# rmmeth.py NAMES FILE... -- remove method declarations (+doc comments) and out-of-line definitions by name (APARA wash, 2026-12-07).
import re,sys
# usage: rmmeth.py Name1,Name2 file...   removes decls (+doc comment) and out-of-line defs MC*Streamer::Name
names=sys.argv[1].split(',')
for f in sys.argv[2:]:
    s=open(f).read(); n0=s
    for nm in names:
        # out-of-line definitions: "<ret> Class::Name(" ... body
        while True:
            m=re.search(r'\n[^\n;{}]*\b\w+::'+nm+r'\(',s)
            if not m: break
            a=m.start()+1
            # include preceding comment lines
            while True:
                p=s.rfind('\n',0,a-1)
                line=s[p+1:a-1]
                if line.strip().startswith('//'): a=p+1
                else: break
            i=s.index('{',m.end()); semi=s.find(';',m.end())
            if semi!=-1 and semi<i: break
            d=0;k=i
            while True:
                if s[k]=='{':d+=1
                elif s[k]=='}':
                    d-=1
                    if d==0: break
                k+=1
            e=k+1
            if s[e:e+1]=='\n': e+=1
            s=s[:a]+s[e:]
        # in-class declarations / inline definitions
        while True:
            m=re.search(r'\n([ \t]*)(virtual |void |bool |MCSection \*|unsigned |static )[^\n;{]*\b'+nm+r'\(',s)
            if not m: break
            a=m.start()+1
            while True:
                p=s.rfind('\n',0,a-1); line=s[p+1:a-1]
                if line.strip().startswith('///') or line.strip().startswith('//'): a=p+1
                else: break
            j=m.end()
            # find end: ';' at paren depth 0 or '{...}'
            d=1;k=j
            while d: 
                if s[k]=='(':d+=1
                elif s[k]==')':d-=1
                k+=1
            rest=s[k:]
            mm=re.match(r'[^;{]*',rest); k2=k+mm.end()
            if s[k2]==';': e=k2+1
            else:
                d=0;q=k2
                while True:
                    if s[q]=='{':d+=1
                    elif s[q]=='}':
                        d-=1
                        if d==0:break
                    q+=1
                e=q+1
                if s[e:e+1]==';': e+=1
            if s[e:e+1]=='\n': e+=1
            s=s[:a]+s[e:]
    if s!=n0: open(f,'w').write(s); print(f,'changed')
