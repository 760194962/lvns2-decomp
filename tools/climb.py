"""Like hunt.py, for long functions and a busy machine: one process, a few compiler threads, a cheap score, and
each round starts from the best variants so far (swaps of two locals, unused declarations, @{a@|b@} choices).
  python tools/climb.py --vc MSVC400 --exe KIZUATO.EXE match/x.c function [-t seconds] [-j threads] [-o best.c]
-n 1 compiles each variant on its own: slower, but nothing ahead of it changes the result.
-o gets the file's head and this one function, exact or the closest."""
import argparse,os,re,sys,random,time,difflib,tempfile
from collections import Counter
from concurrent.futures import ThreadPoolExecutor
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
import match,hunt
ap=argparse.ArgumentParser()
for x in('--vc','--exe'):ap.add_argument(x,required=True)
ap.add_argument('file');ap.add_argument('fn');ap.add_argument('-t',type=float,default=40);ap.add_argument('-n',type=int,default=12)
ap.add_argument("--pd",type=float,default=.5,help="share of the changes that swap two locals");ap.add_argument('-j',type=int,default=3);ap.add_argument('-o');ap.add_argument('--seed',type=int,default=1);ap.add_argument('--pads',type=int,default=30);ap.add_argument('--show',type=int,default=50)
a=ap.parse_args();T=time.time()
exe=match.Exe(a.exe);P=hunt.parse(a.file,a.fn);va=int(re.search(r'FUNCTION (0x\w+)',P[2])[1],16)
hunt.G=(a.vc,exe,a.file,a.fn,None,P,va,{})
keep,move,sig,decl,body=P;nd=len(decl);perm=tuple(range(len(move)))
alts=[len(m[1].split('@|')) for m in hunt.ALT.finditer(sig+'\n'.join(decl)+body)]
R=random.Random(a.seed)
strip=lambda l:[re.sub(r'(0x)?[0-9a-f]{6,}','A',x) for x in l]
def score(code):
    b=hunt.dis(code,va);o=hunt.dis(exe.rd(va,len(code)+8),va)[:len(b)];b=strip(b);o=strip(o)
    k=0
    while k<min(len(b),len(o)) and b[k]==o[k]:k+=1
    c=sum((Counter(b)&Counter(o)).values());p=sum(x==y for x,y in zip(b,o))
    m=sum(x==y for x,y in zip(hunt.shape(b),hunt.shape(o)))
    return (c+0.5*p+0.2*k+m)/(2.7*len(b))
def mutate(v):
    o=list(v[0]);l=v[2];ch=list(v[3])
    for _ in range(R.choice((1,1,1,2,3))):
        x=R.random()
        if x<a.pd and nd>1:
            i,j=R.sample(range(nd),2);o[i],o[j]=o[j],o[i]
        elif x<a.pd+.1 or not alts:l=R.randrange(a.pads)
        else:
            i=R.randrange(len(alts));ch[i]=R.randrange(alts[i])
    return (tuple(o),v[1],l,tuple(ch))
def comp(text):     # hunt.comp redirects stdout, which threads cannot share
    with tempfile.TemporaryDirectory() as td:
        d=os.path.dirname(a.file)
        for h in os.listdir(d):
            if h.endswith('.h'):open(td+'/'+h,'w').write(open(os.path.join(d,h),encoding='utf-8').read())
        open(td+'/v.c','w',encoding='utf-8').write(text);codes={}
        good,_,_=match.run([td+'/v.c'],a.vc,exe,None,quiet=True,codes=codes)
    return good,codes,'did not compile'
def job(vs):
    if a.n==1:s,_,_=alone(vs[0]);return [(s,vs[0])],''
    good,codes,o=comp(hunt.head(P,perm)+'\n'.join(hunt.render(P,v,'__%d'%k) for k,v in enumerate(vs)));r=[]
    for k,v in enumerate(vs):
        n='%s__%d'%(a.fn,k)
        if n in codes:r.append((9 if n in good else score(codes[n][0]),v))
    return r,('' if codes else o)
def alone(v):
    t=hunt.head(P,perm)+hunt.render(P,v);good,codes,_=comp(t)
    return (9 if a.fn in good else score(codes[a.fn][0])),t,codes[a.fn][0]
pad0=len(set(re.findall(r'\bctx_%s_\d+'%a.fn,open(a.file,encoding='utf-8').read())))
v0=(tuple(range(nd)),(0,)*nd,pad0,(0,)*len(alts));best=[(0,v0)];seen={v0};tried=0;hit=None;top=None
with ThreadPoolExecutor(a.j) as ex:
    first=[v0]
    while time.time()-T<a.t and not hit:
        batch=[]
        for _ in range(a.j):
            vs=first;first=[]
            for _ in range(200):
                if len(vs)>=a.n:break
                v=mutate(R.choice(best)[1])
                if v not in seen:seen.add(v);vs=vs+[v]
            batch.append(vs)
        for r,o in ex.map(job,batch):
            if o and not tried:print(o[:1500]);sys.exit(1)
            tried+=len(r);best=sorted(best+r,key=lambda x:-x[0])[:8]
        # a variant is compiled behind others; what counts is the result on its own
        if best[0][0]>=9:
            if a.n==1:hit=alone(best[0][1]);break
            for q in ex.map(alone,[(v[0],v[1],k,v[3]) for s,v in best[:1] for k in [v[2]]+list(range(24))]):
                if q[0]>=9:hit=q;break
            if not hit:best=[(x[0]-8 if x[0]>=9 else x[0],x[1]) for x in best]
    top=hit or max(ex.map(alone,[(v[0],v[1],k,v[3]) for s,v in best[:2] for k in (0,v[2],3,6,9)]),key=lambda q:q[0])
print('%-20s %s tried %d in %.0f s, choices %s'%(a.fn,'OK' if hit else '%.3f (best %.3f)'%(top[0],best[0][0]),tried,time.time()-T,best[0][1][3]))
if a.o:open(a.o,'w',encoding='utf-8',newline='\n').write(top[1])
if not hit:
    B=hunt.dis(top[2],va);A=hunt.dis(exe.rd(va,len(top[2])),va)
    print('\n'.join('   '+l for l in list(difflib.unified_diff(A,B,lineterm='',n=1))[2:2+a.show]))
