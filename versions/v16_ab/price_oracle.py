"""Tiny deterministic budget tests for the real three-price driver. A second
mode deliberately maps every set to one hash bucket. The oracle groups sets
using Python frozensets, evaluates fixed-point integer scores and checks the
real objective again on the returned route. This never edits submission code.
"""
from bench import *
from safety import change
READABLE=HOME/'solver.cpp'
def insert(s,m,text):
    return change(s,m,text+m)

from safety import fixed,SAN
def driver(s):
    probe='''            std::printf("%d", j);
            for (int i = 1; i <= N; ++i) std::printf(" %d", int(t.pi[i]));
            std::putchar('\\n');
'''
    s=insert(s,'            if (t.cost <= B) break;',probe)
    s=insert(s,'    static constexpr int mix_cap = 2048;','    bool all_collide = false;\n')
    s=change(s,'label[u] = random.next_u64();','label[u] = all_collide ? 0 : random.next_u64();')
    body=r'''
    int run_check(const char* filename, bool collide) {
        all_collide = collide;
        init_tables();
        read_input();
        FILE* stream = std::fopen(filename, "r");
        int n;
        if (!stream || std::fscanf(stream, "%d", &n) != 1 || n > mix_cap) return 1;
        for (int j = 0; j < n; ++j) {
            State t;
            for (int i = 1; i <= N; ++i) {
                int x;
                if (std::fscanf(stream, "%d", &x) != 1) return 2;
                t.pi[i] = int16_t(x);
            }
            if (j) capture_route(t, j <= keep_best);
            else {
                eval_full(t);
                if (!t.valid) return 3;
                update_global_best(t);
            }
        }
        std::fclose(stream);
        if (rec_count + live_size + 1 != n) return 4;
        finish_mix();
        std::printf("9");
        for (int i = 1; i <= N; ++i) std::printf(" %d", int(best_feas.pi[i]));
        std::putchar('\n');
        return 0;
    }
};
}
int main(int argc, char** argv) {
    static Solver s;
    return argc < 2 ? 10 : s.run_check(argv[1],argc>2);
}
'''
    return s[:s.index('\n};\n\n}',s.index('    HOT_NOINL void run_sa('))]+body

def fixture(j):
    rng=random.Random(90001481+1789*j)
    custom=j<8
    n=5 if custom else 5+j%6
    k=3 if custom else [4,13,49,120,256,257,512,1024,2048][j%9]
    agents=list(range(1,n+1))
    initial=10000 if custom else rng.randint(1,200000)
    def col(v,top):return [0]+[v if custom else rng.randint(1,top)for i in agents]
    q=col(20000,100000);o=col(1000,50000);a=col(1000,10000);b=col(500,10000)
    if custom:o[2]=2000
    def mat(base,m):
        return [[0 if i*j0==0 or i==j0 else base if custom else rng.randint(0,m)
                 for j0 in range(n+1)]for i in range(n+1)]
    g=mat(25000,100000);e=mat(0,1000)
    def trip(pi):
        cost=initial*sum(a)+sum(b[u]*o[u]for u in agents)
        gain=risk=last=made=0
        for u in pi:
            gain+=g[last][u];risk+=e[last][u];cost+=made*a[u]
            made+=o[u];last=u
        return gain,risk,cost
    if custom:
        parents=[agents,[2,1,3,4,5],agents]
        cnt=trip(agents)
        extra=trip(parents[1])[2]-cnt[2]
        ratio=[0.75,1.06,1.36,1.90][j%4]
        g[2][1]+=round(ratio*extra/cnt[2]*(sum(q)+cnt[0]))
    else:
        parents=[]
        for t in range(k):
            p=agents[:]
            for h in range(1 if j%3==0 else 0,n-1 if j%4==0 else n,3 if j%2==0 else n):
                width=min(3 if j%2==0 else n,n-h-(j%4==0))
                if width>1:p[h:h+width]=rng.sample(p[h:h+width],width)
            parents.append(p)
        parents.sort(key=lambda z:trip(z)[2])
        i=rng.randint(0,k//(3+j%5))
        parents[0],parents[i]=parents[i],parents[0]
    root=parents[0]
    den=sum(q)+trip(root)[0];budget=trip(root)[2]
    def value(pi):
        gain,risk,cost=trip(pi)
        return math.log(sum(q)+gain)-cost/budget-risk/500000
    def model(pi,price):
        gain,risk,cost=trip(pi)
        return budget*100*(500000*gain-den*risk)-500000*den*cost*price
    options=defaultdict(set)
    positions=defaultdict(list)
    for p in parents:
        prefix=frozenset()
        for t,u in enumerate(p,1):
            options[prefix].add(u)
            positions[u].append(t);prefix=prefix|{u}
    w=[(min(positions[u]),max(positions[u]))for u in agents]
    dependencies=[(x,y)for x in agents for y in agents if x!=y and
        all(i<k0 for i,k0 in zip(positions[x],positions[y]))]
    def dp(price):
        base=initial*sum(a)+sum(b[u]*o[u]for u in agents)
        scores={(frozenset(),0):-500000*den*price*base}
        for t in agents:
            change={}
            for (prefix,last),before in scores.items():
                mass=sum(o[u]for u in prefix)
                for u in options[prefix]:
                    key=prefix|{u},u
                    v=before+budget*100*(500000*g[last][u]-den*e[last][u])-500000*den*price*mass*a[u]
                    if key not in change or v>change[key]:change[key]=v
            scores=change
        return max(scores.values())
    def judge(raw):
        rows=[list(map(int,z.split())) for z in raw.splitlines()]
        assert rows[-1][0]==9 and 2<=len(rows)<=4
        final=root;att=0
        for step,price in enumerate([100,112,155]):
            label,*candidate=rows[step]
            assert label==step and sorted(candidate)==agents
            prefix=frozenset()
            for v in candidate:
                assert v in options[prefix]
                prefix=prefix|{v}
            assert model(candidate,price)==dp(price),(j,step)
            att+=1
            if trip(candidate)[2]<=budget:
                if value(candidate)>value(root)+1.e-13:final=candidate
                break
        assert len(rows)==att+1 and rows[-1][1:]==final,(j,att)
        return att,final,final!=root,trip(rows[-2][1:])[2]>budget
    dec=lambda v:f'{v//1000}.{v%1000:03d}'
    lines=[f'{n} {initial} {budget}']
    lines+=[f'{dec(q[u])} {o[u]} {a[u]} {b[u]}'for u in agents]
    for matrix in (g,e):lines+=[' '.join(map(dec,row[1:]))for row in matrix[1:]]
    lines+=[str(len(dependencies))]+[f'{a0} {b0}'for a0,b0 in dependencies+w]
    path=Path('inputs/price_oracle')/f'price{j:02d}.in'
    path.parent.mkdir(exist_ok=True)
    orders=path.with_suffix('.parents')
    write(path,'\n'.join(lines)+'\n')
    write(orders,str(k)+'\n'+'\n'.join(' '.join(map(str,p))for p in parents)+'\n')
    return path,orders,judge,k,n

def conduct_price():
    clock_check('archive budget and collision checks',130)
    name=build('sanPrice',driver(READABLE.read_text('ascii')),'clang',fixed(1000000)+SAN)
    clock_check('archive budget and collision check cases',90)
    def execute_one(j):
        source,parents,check,k,n=fixture(j)
        collision=bool((j//4)%2)
        args=[str(Path('bin',name+'.exe')),str(parents)]+(['collision']if collision else [])
        with source.open('rb')as f,sp.Popen(args,env=env('clang'),stdin=f,stdout=sp.PIPE,stderr=sp.PIPE,
                creationflags=sp.NORMAL_PRIORITY_CLASS|4)as p:
            pin_before_start(p,CORES[j%len(CORES)])
            out,err=p.communicate(timeout=45)
            assert not p.returncode and not err,(j,p.returncode,err[:500])
        attempts,result,won,over=check(out.decode('ascii'))
        dest=Path(f'tmp/price_{j}.out')
        write(dest,' '.join(map(str,result))+'\n')
        scored=scorer(source.resolve(),dest)
        scored.update(answer=dest.read_text('ascii'),version=name)
        audit.check(source,[scored])
        return dict(id=j,hash_collision=collision,parents=k,n=n,attempts=attempts,won=won,
            final_trial_exceeded_budget=over,solver_output=out.decode('ascii'),
            source=sha(source),parent_hash=sha(parents),score=scored['points'])
    with cf.ThreadPoolExecutor(4)as pool:entries=list(pool.map(execute_one,range(98)))
    counts={str(k):sum(x['attempts']==k for x in entries) for k in (1,2,3)}
    assert all(counts.values())
    z=dict(passed=True,cases=len(entries),prices_tried=counts,collisions=sum(x['hash_collision']for x in entries),
           max_parents=max(x['parents']for x in entries),accepted=sum(x['won']for x in entries),
           three_failed=sum(x['final_trial_exceeded_budget']for x in entries),
           solver=sha(READABLE),compiler=read(f'bin/{name}.json')['version'])
    print('price oracle',z,flush=True)
    save('check/sanPrice.json',dict(**z,entries=entries))
if __name__=='__main__':conduct_price()
