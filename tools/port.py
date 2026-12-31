"""Carry the lvns1-decomp sources over to KIZUATO.EXE.
Functions that pair.py found (nearly) unchanged are lined up instruction by instruction; every
address in an instruction that is the same on both sides gives one SIZUKU -> KIZUATO pair.
The lvns1 match/*.c files are then copied with their // FUNCTION and // SYMBOL addresses replaced.
  python tools/port.py --exe KIZUATO.EXE --sizuku SIZUKU.EXE --lvns1 <lvns1-decomp> [--write]
Without --write only symbols/addrmap.txt is produced."""
import sys,os,re,argparse,difflib,glob,collections
from capstone import Cs,CS_ARCH_X86,CS_MODE_32
ROOT=os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0,ROOT+'/tools')
from pair import mod
HEX=re.compile(r'0x[0-9a-f]{5,8}')
def ins(E,a):
    im,B,c,cb,imp,F=E;o=[]
    for i in Cs(CS_ARCH_X86,CS_MODE_32).disasm(c[a-cb:F[a]-cb],a):
        ad=[int(h,16) for h in HEX.findall(i.op_str)]
        ad=[v for v in ad if 0x401000<=v<0x430000 and v not in imp]
        t=HEX.sub('A',i.op_str)
        if i.mnemonic=='call' or i.mnemonic.startswith('j'):
            t='A' if ad else t
            if i.mnemonic!='call':ad=[]          # jumps inside the function say nothing
        o.append((i.mnemonic+' '+t,ad))
    return o
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--exe',required=True);p.add_argument('--sizuku',required=True);p.add_argument('--lvns1',required=True)
    p.add_argument('--min',type=float,default=0.85);p.add_argument('--write',action='store_true')
    a=p.parse_args()
    K=mod(ROOT+'/tools/asm.py','asm2').load(a.exe);A1=mod(a.lvns1+'/tools/asm.py','asm1');S=A1.load(a.sizuku);N,_=A1.names()
    V=collections.defaultdict(collections.Counter)
    for l in open(ROOT+'/symbols/pair.txt'):
        f=l.split()
        if f[3]=='------' or float(f[2])<a.min:continue
        k,s=int(f[0],16),int(f[3],16);V[s][k]+=5*float(f[2])
        ki,si=ins(K,k),ins(S,s)
        m=difflib.SequenceMatcher(None,[x[0] for x in ki],[x[0] for x in si],autojunk=False)
        for i,j,n in m.get_matching_blocks():
            for d in range(n):
                x,y=ki[i+d][1],si[j+d][1]
                if len(x)==len(y):
                    for u,v in zip(x,y):V[v][u]+=1
    M={}
    MAN={int(l.split()[0],16):int(l.split()[1],16) for l in open(ROOT+'/symbols/manual.txt') if l[0]!='#'}
    with open(ROOT+'/symbols/addrmap.txt','w') as o:
        o.write('# SIZUKU address -> KIZUATO address, votes, (other candidates), SIZUKU name\n')
        for s in sorted(V):
            c=V[s].most_common();k,n=c[0]
            sure=len(c)==1 or n>=3*c[1][1]
            if sure:M[s]=k
            o.write('%06X %06X %5.1f %s %s %s\n'%(s,k,n,'' if sure else '?',' '.join('%06X:%.0f'%x for x in c[1:4]),N.get(s,'')))
    M.update(MAN)
    print(len(M),'addresses mapped,',len(V)-len(M),'ambiguous')
    if a.write:
        for f in sorted(glob.glob(a.lvns1+'/match/*.[ch]')):
            t=open(f,encoding='utf-8').read();miss=[]
            def r(m):
                s=int(m[2],16)
                if s in M:return m[1]+'0x%06X'%M[s]+m[3]
                miss.append(m[2]);return m[1].replace('// ','// ?')+m[2]+m[3]
            t=re.sub(r'(// (?:FUNCTION|SYMBOL) )(0x[0-9A-F]+)(.*)',r,t)
            open(ROOT+'/match/'+os.path.basename(f),'w',encoding='utf-8',newline='\n').write(t)
            print('%-18s %d unmapped'%(os.path.basename(f),len(miss)))
