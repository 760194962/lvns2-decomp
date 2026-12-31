"""Search for the last registers and orders of a function with unused declarations in three places: before windows.h
(they number the Windows functions), between it and match.h (they number g_hwnd and the like) and ahead of the function,
together with swaps of two locals and the  @{a@|b@}  choices. The numbers count mod 32. cd_wait and window_proc needed this.
  python tools/pads.py --vc MSVC400 --exe KIZUATO.EXE match/x.c function [-t seconds] [-j threads] [-o best.c]"""
import argparse,os,re,sys,random,time,difflib,tempfile
from concurrent.futures import ThreadPoolExecutor
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
import match,hunt
ap=argparse.ArgumentParser()
for x in('--vc','--exe'):ap.add_argument(x,required=True)
ap.add_argument('file');ap.add_argument('fn');ap.add_argument('-t',type=float,default=50);ap.add_argument('-j',type=int,default=8)
ap.add_argument('-o');ap.add_argument('--seed',type=int,default=1);ap.add_argument('--pads',type=float,default=.7,help='share of the changes that go to the declarations')
a=ap.parse_args();T=time.time();R=random.Random(a.seed);exe=match.Exe(a.exe)
P=hunt.parse(a.file,a.fn);keep,move,sig,decl,body=P;va=int(re.search(r'FUNCTION (0x\w+)',sig)[1],16)
alts=[len(m[1].split('@|')) for m in hunt.ALT.finditer(sig+'\n'.join(decl)+body)]
hunt.G=(a.vc,exe,a.file,a.fn,None,P,va,{})
def dec(p,n):return 'extern int '+','.join('%s%d'%(p,i) for i in range(n))+';\n' if n else ''
def make(v):
    h=hunt.head(P,tuple(range(len(move))))
    h=re.sub(r'^extern int z[pq]0.*\n|^#include <(windows|mmsystem)\.h>\n','',h,flags=re.M)
    h=h.replace('#include "match.h"',dec('zp',v[0])+'#include <windows.h>\n#include <mmsystem.h>\n'+dec('zq',v[1])+'#include "match.h"',1)
    return h+hunt.render(P,(v[3],(0,)*len(decl),v[2],v[4]))
def ev(v):
    if time.time()-T>a.t:return
    t=make(v);d=os.path.dirname(a.file) or '.'
    if not os.path.exists(d+'/match.h'):d='match'
    with tempfile.TemporaryDirectory() as td:
        for h in os.listdir(d):
            if h.endswith('.h'):open(td+'/'+h,'w').write(open(d+'/'+h,encoding='utf-8').read())
        open(td+'/v.c','w',encoding='utf-8').write(t);codes={}
        good,_,_=match.run([td+'/v.c'],a.vc,exe,None,quiet=True,codes=codes)
    if a.fn not in codes:return 9999,v,t,[]
    c=codes[a.fn][0];b=hunt.dis(c,va);o=hunt.dis(exe.rd(va,len(c)),va)
    L=list(difflib.unified_diff(o,b,lineterm='',n=0))[2:]
    return (0 if a.fn in good else 1+sum(l[0] in '+-' for l in L)),v,t,L
def mut(v):
    q=list(v[:3]);o=list(v[3]);ch=list(v[4])
    for _ in range(R.choice((1,1,2))):
        x=R.random()
        if x<a.pads or len(o)<2:
            i=R.randrange(3);d=R.choice((1,2,3,4,8,16,-1,-2,-3,-4,-8));q[i]=(q[i]+d)%32
            if R.random()<.4:j=(i+R.choice((1,2)))%3;q[j]=(q[j]-d)%32
        elif alts and x>a.pads+(1-a.pads)/2:i=R.randrange(len(alts));ch[i]=R.randrange(alts[i])
        else:i,j=R.sample(range(len(o)),2);o[i],o[j]=o[j],o[i]
    return (*q,tuple(o),tuple(ch))
txt=open(a.file,encoding='utf-8').read()     # start from the numbers the file has
n0=[len(m[0].split(',')) if m else 0 for m in (re.search(p,txt,re.M) for p in (r'^extern int zp0.*',r'^extern int zq0.*',r'^extern int (?:ctx_%s_0|p_0).*'%a.fn))]
v0=(*n0,tuple(range(len(decl))),(0,)*len(alts))
seen={v0};n=0
with ThreadPoolExecutor(a.j) as ex:
    best=[ev(v0)]
    B=[]
    for _ in range(200):       # a first look all over
        v=(R.randrange(32),R.randrange(32),R.randrange(32),v0[3],v0[4])
        if len(B)<a.j*8 and v not in seen:seen.add(v);B.append(v)
    while time.time()-T<a.t and best[0][0]:
        r=[x for x in ex.map(ev,B) if x];n+=len(r);best=sorted(best+r,key=lambda x:x[0])[:8]
        B=[]
        while len(B)<a.j:
            v=mut(best[min(len(best)-1,int(R.expovariate(.7)))][1])
            if v not in seen:seen.add(v);B.append(v)
b=best[0];print('%-20s %s tried %d in %.0f s, declarations %s, choices %s'%(a.fn,'OK' if not b[0] else '%d lines differ'%(b[0]-1),n,time.time()-T,b[1][:3],b[1][4]))
if a.o:open(a.o,'w',encoding='utf-8',newline='\n').write(b[2])
if b[0]:print('\n'.join('   '+l for l in b[3][:50]))
