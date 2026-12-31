"""After hunt.py -o best.c found a match: take the function out of its file and keep best.c as match/<function>.c.
  python tools/moveout.py match/x.c function best.c"""
import sys,os,re,shutil
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
from vary import split,name
f,fn,best=sys.argv[1:4]
head,bl=split(open(f,encoding='utf-8').read())
keep=[b for b in bl if name(b)!=fn];gone=[b for b in bl if name(b)==fn]
assert gone,'no such function'
tail=gone[0][gone[0].index('\n}')+3:]          # declarations that followed the function stay
i=bl.index(gone[0]);out=head+''.join(bl[:i])+tail+''.join(bl[i+1:])
out=re.sub(r'extern int ctx_%s_\d+(,ctx_%s_\d+)*;\n'%(fn,fn),'',out)
open(f,'w',encoding='utf-8',newline='\n').write(out)
shutil.copy(best,os.path.join(os.path.dirname(f),fn+'.c'))
print('moved',fn,'to',fn+'.c')
