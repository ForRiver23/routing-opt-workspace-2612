from bench import *
from safety import *
def probe(s):
    s=change(s,"            int win = 0;\n            for (int k = 1; k < int(tails.size());",r'''            std::fprintf(stderr, "p%d len%u mx%u mt%u t%.4f ", pass, unsigned(trace.size()),maxs,maxt,timer.elapsed());
            int win = 0;
            for (int k = 1; k < int(tails.size());''')
    s=change(s,'        using Wide = __int128_t;',r'''        unsigned maxs=0,maxt=0;
        int width=0;
        for (int p=1;p<=N;++p) {
            int count=0;
            for(int i=1;i<=N;++i) count += l[i]<=p && p<=r[i];
            width=std::max(count,width);
        }
        std::fprintf(stderr, "N%d deg%.2f width%d t%.4f ",N,avg_adj_deg,width,timer.elapsed());
        using Wide = __int128_t;''')
    s=change(s,'                src.swap(dst);','''                maxs=std::max(maxs,unsigned(dst.size()));
                maxt=std::max(maxt,unsigned(next.size()));
                src.swap(dst);''')
    s=change(s,'        compute_sidney_ranks();\n        auto pool = build_initial_pool();','        std::fprintf(stderr,"fallback %.5f",timer.elapsed()); return;\n        compute_sidney_ranks();\n        auto pool = build_initial_pool();')
    return s
if __name__=='__main__':
    jobs=[('v15',PACKED),('v16_a',ROOT/'v16_a/solver_submit.cpp'),('v16_b',ROOT/'v16_b/solver_submit.cpp'),('refSmall',ROOT/'v14/small_ref.cpp'),('probeA',probe((ROOT/'v16_a/solver.cpp').read_text('ascii')))]
    build_many(jobs,workers=5)
    exact_small(small_cases())
    tests=[r for r in original() if r['locked']]+read(ROOT/'v16_a/inputs/stress/cases.json')
    def test(t):
        i,x=t
        q=execute('probeA',ROOT/x['path'],CORES[i%8],Path(f'tmp/q{i}.txt'),trace=True)
        print(x['name'],q['trace'],flush=True)
        return dict(name=x['name'],**q)
    with cf.ThreadPoolExecutor(8) as pool:
        save('check/probeA.json',list(pool.map(test,enumerate(tests))))
