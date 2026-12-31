# Vérifie les traductions : formats identiques, doublons, textes français de l'interface absents du tableau.   python3 sim/textes.py
import re,json
L=r'"((?:[^"\\]|\\.)*)"'; h=open('src/langues.h').read(); t=[re.findall(L,l) for l in h[h.index('TR[]'):].split('\n') if l.startswith('  {"')]; k=[x[0] for x in t]; ok=True
for x in t:
    f=[re.findall(r'%[-+.\d]*[a-z%]',y) for y in x]
    if len(x)!=5 or any(y!=f[0] for y in f) or k.count(x[0])>1: print('À CORRIGER',x[0]); ok=False
for f in('src/ui.cpp','src/main.cpp'):
    for s in dict.fromkeys(re.findall(L,re.sub(r'(?m)^#include.*$','',open(f).read()))):
        if s not in k and re.search(r'[éèêàçÉÀ]|^[A-Z][a-zé]+( |$)',s): print('sans traduction',f,':',s)
print(len(t),'textes', 'ok' if ok else 'ERREURS')
