"""Pair every function of KIZUATO.EXE with the closest one in SIZUKU.EXE.
  python tools/pair.py --exe KIZUATO.EXE --sizuku SIZUKU.EXE --lvns1 <lvns1-decomp>  > symbols/pair.txt
Compares mnemonic sequences (operands that are addresses are dropped), so a function that
only moved scores 1.00."""
import sys,os,re,argparse,difflib,importlib.util
from capstone import Cs,CS_ARCH_X86,CS_MODE_32
ROOT=os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
def mod(path,name):
    s=importlib.util.spec_from_file_location(name,path);m=importlib.util.module_from_spec(s);s.loader.exec_module(m);return m
def sig(E,a):
    im,B,c,cb,imp,F=E;o=[]
    for i in Cs(CS_ARCH_X86,CS_MODE_32).disasm(c[a-cb:F[a]-cb],a):
        t=re.sub(r'0x[0-9a-f]{5,8}','A',i.op_str)
        if i.mnemonic=='call' or i.mnemonic.startswith('j'):t='A'
        o.append(i.mnemonic+' '+t)
    return o
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--exe',required=True);p.add_argument('--sizuku',required=True);p.add_argument('--lvns1',required=True)
    a=p.parse_args()
    A=mod(ROOT+'/tools/asm.py','asm2');K=A.load(a.exe)
    A1=mod(a.lvns1+'/tools/asm.py','asm1');S=A1.load(a.sizuku);N,_=A1.names()
    SS={x:sig(S,x) for x in S[5]};used={}
    for x in sorted(K[5]):
        k=sig(K,x);best=(0,None)
        for y,s in SS.items():
            if not (0.5<len(s)/max(1,len(k))<2):continue
            m=difflib.SequenceMatcher(None,k,s,autojunk=False)
            if m.real_quick_ratio()<=best[0] or m.quick_ratio()<=best[0]:continue
            r=m.ratio()
            if r>best[0]:best=(r,y)
        r,y=best
        print('%06X %5d  %.2f  %s %s'%(x,K[5][x]-x,r,'%06X'%y if y else '------',N.get(y,'') if y else ''))
