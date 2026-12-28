"""Bracket the price quotient independently by balanced products, without logarithms."""
from functools import lru_cache
from math import prod
from pathlib import Path
root=Path(__file__).resolve().parent
y,*p=map(int,(root/'prices.txt').read_text().split())
D=10**16
def need(v):
    if not v:raise ValueError("product bound")
need(len(p)==256 and D<y<2*D and all(D//2<i<D for i in p))
S=10**175
def div(a,b):
    return a//b,(a+b-1)//b
Y=div(S*y**128,D**128)
P=div(S*prod(p),D**256)
@lru_cache(None)
def box(n,q):
    if n+q==1:return Y if n else P
    i,j=(1,0) if n==q==1 else (n//2,q//2)
    a,b=box(i,j)
    c,d=box(n-i,q-j)
    return a*c//S,(b*d+S-1)//S
u=int((root/'replay.log').read_text().splitlines()[0].split()[-1].split('.')[1])
Q=10**18
l=(u-1)*1000
r=u*1000
need(0<l<r<Q and box(l,Q)[1]<S<box(r,Q)[0])
while r-l>1:
    k=(r+l)//2
    a,b=box(k,Q)
    if b<S:l=k
    elif S<a:r=k
    else:raise ValueError('precision')
need(box(l,Q)[1]<S<box(r,Q)[0])
print('price quotient strictly between',l,'and',r,'over',Q)
