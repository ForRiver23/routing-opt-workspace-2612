"""Byte-order proof for the final Linux package plus differential testing of the edge accessor."""
from linux import *
from freeze_ab import validate_frozen

def verify_linux():
    f=validate_frozen()
    assert f['winner']=='ab_fast_exact'
    raw=merged('archive','exact','engine').encode('ascii')
    assert sha(raw)==read('check/parents.json')['unmodified_union']
    send({'direct_union.cpp':raw})
    script=r'''from pathlib import Path
import subprocess as sp,json,hashlib,concurrent.futures as cf,os
def digest(b):return hashlib.sha256(b).hexdigest()
def file(p):return digest(Path(p).read_bytes())
flags=['/usr/bin/g++','-std=c++23','-O2','-Wall','-Wextra','-Werror','-Wpedantic','-Wno-psabi','-frandom-seed=229116']
def run(args,stdin=None):
    p=sp.run(args,capture_output=True,timeout=100,input=stdin)
    assert p.returncode==0 and not p.stderr,(p.returncode,p.stderr[:300])
    return p.stdout
lf=Path('ab_fast_exact_submit.cpp').read_bytes()
crlf=lf.replace(b'\n',b'\r\n')
def measure(k):
    data=[lf,crlf][k]
    cmd=['taskset','-c',str(k),*flags]
    a=run(cmd+['-E','-P','-x','c++','-'],data)
    b=run(cmd+['-S','-o','-','-x','c++','-'],data)
    return dict(source=digest(data),expanded=digest(a),assembly=digest(b),asm_bytes=len(b))
def build():
    run(['taskset','-c','2',*flags,'-include','fixed.hpp','direct_union.cpp','-o','direct_union'])
with cf.ThreadPoolExecutor(3) as pool:
    task=pool.submit(build)
    eq=list(pool.map(measure,[0,1]))
    task.result()
assert eq[0]['expanded']==eq[1]['expanded'] and eq[0]['assembly']==eq[1]['assembly']
def check(i):
    test=Path('dev',str(i)+'.in')
    a=run(['taskset','-c',str(i%6),'./direct_union'],test.read_bytes())
    b=run(['taskset','-c',str(i%6),'./ab_full_fix0'],test.read_bytes())
    assert a==b and a,i
    return dict(id=i,sha256=file(test),output=digest(a))
with cf.ThreadPoolExecutor(6)as pool:rows=list(pool.map(check,[*range(25),*range(100,124)]))
print(json.dumps(dict(flags=flags,eq=eq,source=file('direct_union.cpp'),reference=file('ab_full_fix0'),runs=rows)))
'''
    z=json.loads(remote('taskset -c 0-5 python3 -B -',script.encode()))
    assert z['source']==sha(raw)
    assert z['reference']==read('check/linux_builds.json')['ab_full_fix0']['exe']
    assert [x['source'] for x in z['eq']]==[f['packed'][k] for k in ['sha256','sha256_crlf']]
    dev=read('inputs/dev/cases.json')
    assert len({dev[x['id']]['template']for x in z['runs']})==49
    assert all(dev[x['id']]['sha256']==x['sha256']for x in z['runs'])
    save('check/linux_equivalence.json',dict(utc=now(),**z))
    print('Equivalence',z['eq'],len(z['runs']),flush=True)
if __name__=='__main__':verify_linux()
