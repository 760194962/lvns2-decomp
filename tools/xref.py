"""Who touches an address range, and how wide.   python tools/xref.py --exe KIZUATO.EXE 41A580 41A650"""
import sys,os,re,collections,argparse
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
import asm
from capstone import Cs,CS_ARCH_X86,CS_MODE_32
p=argparse.ArgumentParser();p.add_argument('--exe',default=os.environ.get('KIZUATO_EXE'));p.add_argument('lo');p.add_argument('hi');p.add_argument('-v',action='store_true')
a=p.parse_args();lo,hi=int(a.lo,16),int(a.hi,16)
E=asm.load(a.exe);N,_=asm.names();im,B,c,cb,imp,F=E;C=collections.defaultdict(lambda:[0,set(),set()])
for f in sorted(F):
    for i in Cs(CS_ARCH_X86,CS_MODE_32).disasm(c[f-cb:F[f]-cb],f):
        for h in re.findall(r'0x[0-9a-f]{6}',i.op_str):
            v=int(h,16)
            if lo<=v<hi:
                m=re.search(r'(byte|word|dword) ptr',i.op_str);x=C[v];x[0]+=1;x[1].add(m[1] if m else 'imm');x[2].add(N.get(f,'%06X'%f))
                if a.v:print('%x %s %s'%(i.address,i.mnemonic,i.op_str))
for v in sorted(C):print('%06X +%#06x %3d %-12s %s'%(v,v-lo,C[v][0],'/'.join(sorted(C[v][1])),' '.join(sorted(C[v][2]))[:110]))
