"""Independent oracle for common-set transitions. Enumerate the entire set of
paths built from (prefix set, next agent) labels actually present in a parent.
All prices are specified by integers in the oracle.
"""
from bench import *
from safety import SAN
def driver(s):
    code=r'''
    int verify_mix(const char* file) {
        init_tables(); read_input();
        FILE* stream = std::fopen(file, "r");
        int k;
        if (!stream || std::fscanf(stream, "%d", &k) != 1 || k > mix_cap || N > 11) return 3;
        int16_t p[mix_cap][13]{};
        const int16_t* path[mix_cap]{};
        State top, t;
        for (int j = 0; j < k; ++j) {
            for (int i = 1; i <= N; ++i) {
                int u;
                if (std::fscanf(stream, "%d", &u) != 1) return 4;
                p[j][i] = int16_t(u);
                if (!j) top.pi[i] = p[j][i];
            }
            path[j] = p[j];
        }
        std::fclose(stream);
        eval_full(top);
        if (!top.valid) return 5;
        bool ok = mix_archive(top, path, k, t, inv_B, 2.0);
        if (!t.valid) return 6;
        std::printf("%d",int(ok));
        for (int i = 1; i <= N; ++i) std::printf(" %d",int(t.pi[i]));
        std::putchar('\n');
        return 0;
    }
};
}
int main(int argc,char** argv){static Solver solver;return argc==2?solver.verify_mix(argv[1]):2;}
'''
    return s[:s.index('\n};\n\n}',s.index('    HOT_NOINL void run_sa('))]+code
def fresh(idx):
    rng=random.Random(313129606+idx*91087)
    n=3+idx%8
    k=(2,5,13,35,63,193,481)[(idx//8)%7]
    orders=[]
    for j in range(k):
        if (idx//56)%2:
            a=list(range(1,n+1))
            for t in range(rng.randint(1,n)):
                q=rng.randint(0,n-2)
                a[q],a[q+1]=a[q+1],a[q]
        else:a=rng.sample(range(1,n+1),n)
        orders.append(a)
    budget,user=10**12,1300
    q=[0]+[rng.randint(1,100000) for j in range(n)]
    o=[0]+[rng.randint(0,50000)for j in range(n)]
    p=[0]+[rng.randint(1,10000)for j in range(n)]
    c=[0]+[rng.randint(1,10000)for j in range(n)]
    def edges(m):
        return [[0 if not i or not j or i==j else rng.randint(1,m)for j in range(n+1)]for i in range(n+1)]
    g=edges(100000);e=edges(1000)
    w=[];dep=[]
    for i in range(1,n+1):
        positions=[a.index(i)+1 for a in orders]
        w.append((min(positions),max(positions)))
        for j in range(1,n+1):
            if i!=j and all(a.index(i)<a.index(j)for a in orders):dep.append((i,j))
    txt=[f'{n} {user} {budget}']
    dec=lambda v:f'{v//1000}.{v%1000:03d}'
    txt += [f'{dec(q[u])} {o[u]} {p[u]} {c[u]}'for u in range(1,n+1)]
    for a in [g,e]:txt+=[' '.join(map(dec,row[1:]))for row in a[1:]]
    txt+=[str(len(dep))]+[f'{a} {b}'for a,b in dep+w]
    route=[str(k)]+[' '.join(map(str,v))for v in orders]
    folder=Path('inputs/mixcheck')
    folder.mkdir(exist_ok=True)
    dest=folder/f'o{idx:03d}.in'
    parents=dest.with_suffix('.parents')
    write(dest,'\n'.join(txt)+'\n');write(parents,'\n'.join(route)+'\n')
    options=defaultdict(set)
    for a in orders:
        mask=0
        for x in a:
            options[mask].add(x);mask|=1<<x
    den=sum(q)+sum(g[x][y]for x,y in zip(orders[0],orders[0][1:]))
    gain=lambda x,y,prod:budget*(500000*g[x][y]-den*e[x][y])-500000*den*prod*p[y]
    best=None;whole=0
    def walk(mask,last,mass,z):
        nonlocal best,whole
        if not options[mask]:
            best=z if best is None or z>best else best;whole+=1;return
        for u in options[mask]:
            walk(mask|1<<u,u,mass+o[u],z+gain(last,u,mass))
    walk(0,0,0,0)
    def measure(order):
        z=0;seen=0;a=0;amount=0
        for u in order:
            assert u in options[seen]
            z+=gain(a,u,amount)
            amount+=o[u];a=u;seen|=1<<u
        return z
    return dest,parents,measure,best,whole,k,n,max(map(measure,orders))
def conduct(label,s,total=112,san=False):
    clock_check(label,90)
    cc='clang'if san else 'gcc14'
    name=build(label,driver(s),cc,SAN if san else [])
    clock_check(label+" cases",45)
    ans=Path('tmp/mixcheck.out')
    results=[]
    for idx in range(total):
        src,parents,obj,val,nr,k,n,bestparent=fresh(idx)
        with src.open('rb')as stream:
            with sp.Popen([str(Path('bin')/(name+'.exe')),str(parents)],stdin=stream,stdout=sp.PIPE,stderr=sp.PIPE,env=env(cc),creationflags=sp.NORMAL_PRIORITY_CLASS|4)as proc:
                pin_before_start(proc,CORES[idx%len(CORES)])
                out,err=proc.communicate(timeout=20)
                assert not proc.returncode and not err,(idx,proc.returncode,err[:500])
        yes,*pi=map(int,out.split())
        assert len(pi)==n and obj(pi)==val,(idx,obj(pi),val)
        write(ans,' '.join(map(str,pi))+'\n')
        result=scorer(src.resolve(),ans)
        result.update(answer=ans.read_text('ascii'),version=label)
        audit.check(src,[result])
        results.append(dict(index=idx,n=n,parents=k,permutations=nr,linear_best=val,beats_all=val>bestparent,accepted=yes,input=sha(src),orders=sha(parents),answer=pi))
    z=dict(exe=read('bin/'+name+'.json'),cases=len(results),permutations=sum(r['permutations'] for r in results),beats_all=sum(r['beats_all']for r in results),passed=True)
    print(label,{k:v for k,v in z.items()if k!='exe'},flush=True)
    save('check/'+label+'.json',dict(**z,results=results),True)
