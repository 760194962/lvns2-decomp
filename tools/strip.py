"""Put the first alternative back wherever @{a@|b@} markers are left in the files given."""
import sys,re
for p in sys.argv[1:]:
    t=open(p,encoding='utf-8').read();u=re.sub(r'@\{(.*?)@\}',lambda m:m[1].split('@|')[0],t,flags=re.S)
    if u!=t:open(p,'w',encoding='utf-8',newline='\n').write(u);print('stripped',p)
