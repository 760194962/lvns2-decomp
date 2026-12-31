"""Functions SIZUKU.EXE has in common with To Heart's LVNS3.EXE: compile the lvns3-decomp
sources with Visual C++ 4.0 and look for them in this exe.
  python3 tools/shared.py --vc MSVC400 --exe SIZUKU.EXE --lvns3 lvns3-decomp"""
import argparse,sys,os,glob
sys.path.insert(0,os.path.dirname(__file__))
from scan import scan
a=argparse.ArgumentParser()
for x in('--vc','--exe','--lvns3'):a.add_argument(x,required=True)
a=a.parse_args()
S=sorted(glob.glob(a.lvns3+'/match/*.c'))+[a.lvns3+'/src/auto/%s.c'%n for n in open(a.lvns3+'/match/auto.txt').read().split()]
H=scan(S,a.vc,a.exe)
for v,(n,z,f) in sorted(H.items()):print('%#x %-22s %4d %s'%(v,n.lstrip('_'),z,f))
print(len(H),'functions',sum(z for _,z,_ in H.values()),'bytes')
