"""Read or regenerate a signed table and check it twice, without floating point."""
from fractions import Fraction as F
from pathlib import Path
import os,shutil,hashlib,subprocess,sys,tempfile
root=Path(__file__).resolve().parent
def need(b):
    if not b:raise ValueError('price or table check failed')
def sha(p):
    with p.open('rb') as f:return hashlib.file_digest(f,'sha256').hexdigest()
def log(t,alt):
    need(1<t<2)
    v=(t-1)/(t+1) if alt else 1-1/t
    step=2 if alt else 1
    u,w=v.numerator,v.denominator
    scale=10**38
    a,b=scale*step*u,w
    low=0
    for j in range(150):
        low+=a//(b*(1+step*j))
        a*=u**step;b*=w**step
    need(F(a,b*(1+step*150))/(1-v**step)<1)
    return F(low,scale),F(low+151,scale)
y,*p=map(int,(root/'prices.txt').read_text().split())
D=10**16
need(len(p)==256 and D<y<2*D and all(D<2*i and i<D for i in p))
def report():
    for alt in (True,False):
        a,b=log(F(y,D),alt)
        raw=[log(F(D,u),alt) for u in p]
        lo=sum(i for i,j in raw)/(128*b)
        hi=sum(j for i,j in raw)/(128*a)
        out=hi*10**15//1+1
        need(F(out-1,10**15)<lo<=hi<F(out,10**15)<F('0.816727094231866'))
        print('atanh' if alt else 'log series','strict upper','0.'+str(out),flush=True)
def prices(scale,y=y,p=p,D=D):
    return ' '.join(str(u*b*scale//(2*D*D)) for u in p for b in (D,y))
def run(path):
    need(sys.byteorder=='little')
    hashes=(root/'witness.sha256').read_text().split()[::2]
    available=['f7dcdd058d05567103877775874323b407bc53628e79f2d6c57f0f44681a2dd0']+hashes
    index=available.index(sha(path))
    with tempfile.TemporaryDirectory(dir=Path.cwd()) as tmp:
        d=Path(tmp)
        for stem in ('keys','regen','damp','stride','cached','relative','ordered'):
            subprocess.run(['g++','-march=native','-std=c++17','-O3','-fopenmp',root/(stem+'.cpp'),'-o',d/stem],check=True)
        keys=d/'keys.bin'
        with keys.open('wb') as f:subprocess.run([d/'keys','8'],stdout=f,check=True)
        need(sha(keys)=='b012b5a6863395e4df393cb898f6a82f5e3c05492adc4a23e9ba342c548cb9e8')
        table=path
        print('input SHA256',available[index],flush=True)
        batches=[('regen','base.txt',13,16,1,None),('damp','origin.txt',16,18,5,'sweep.log'),
                 ('damp','middle.txt',16,18,5,'sweep2.log'),('stride','start.txt',16,18,24,'stride.log'),
                 ('damp','restart.txt',16,18,12,'jump.log'),
                 ('damp','price0.txt',16,18,18,'batch1.log'),
                 ('damp','price1.txt',16,18,18,'batch2.log'),
                 ('stride','price2.txt',16,18,22,'batch3.log'),
                 ('stride','price3.txt',16,18,22,'batch4.log'),
                 ('stride','price4.txt',16,18,22,'batch5.log'),
                 ('cached','price5.txt',16,18,30,'batch6.log'),
                 ('cached','price6.txt',16,18,30,'batch7.log'),
                 ('cached','price7.txt',16,18,30,'batch8.log'),
                 ('cached','price8.txt',16,18,30,'batch9.log'),
                 ('cached','price9.txt',16,18,20,'batch10.log'),
                 ('cached','price10.txt',16,18,20,'batch11.log'),
                 ('cached','price11.txt',16,18,20,'batch12.log')]
        for i in range(index,len(batches)):
            stem,source,digits,precision,num,receipt=batches[i]
            a,*b=map(int,(root/source).read_text().split())
            reference=stem=='cached' and os.getenv('DIRECT_SWEEPS')=='1'
            if reference:stem='stride'
            result=d/('stage'+str(i)+'.i64')
            log=subprocess.check_output([d/stem,keys,table,str(num),result],text=True,input=prices(10**precision,a,b,10**digits))
            if reference:
                rows=log.splitlines()
                need(len(rows)==num)
                log=''.join(' '.join(line.split()[:2]+line.split()[-2:])+'\n' for line in rows)
            if receipt:need(log==(root/receipt).read_text())
            need(sha(result)==hashes[i])
            print('stage',i+1,'SHA256',hashes[i],flush=True)
            if table!=path:table.unlink()
            table=result
        for cmd,scale in [([d/'relative',keys,table],10**19),([d/'ordered','8',keys,table],10**18)]:
            subprocess.run(cmd,text=True,input=prices(scale),check=True)
            # y must exceed 1, use a valid high price with large y.
            bad=prices(scale,39,[19]*256,20)
            t=subprocess.run(cmd,text=True,input=bad,capture_output=True)
            need(t.returncode==1)
            print(cmd[0].name,'excessive price rejected',flush=True)
        if os.getenv("KEEP_TABLE"):
            dest=Path(os.environ["KEEP_TABLE"])
            with table.open("rb") as r,dest.open("xb") as w:
                shutil.copyfileobj(r,w,1<<20)
            need(sha(dest)==hashes[-1])
            print("retained",dest)
if __name__=='__main__':
    report()
    if sys.argv[1:]==['--summary']:print('Arithmetic only')
    else:run(Path(sys.argv[1]))
