"""Force the normally bypassed frontier on tiny cases and test all its
certificate returns against exhaustive permutations with the original input.
"""
from safety import *

def tiny_driver(s):
    m='    NOINL void solve() {'
    a=s.index(m);b=s.index('\n    }\n};',a)
    return s[:a]+r'''    NOINL void solve() {
        init_tables();
        read_input();
        tighten_constraints();
        bool proof = solve_pockets();
        std::fprintf(stderr, "proof %d hit %d\n", int(proof), int(best_feas.valid));
        if (proof) {
            if (!best_feas.valid) std::abort();
            for (int i = 1; i <= N; ++i) std::printf("%d%c", int(best_feas.pi[i]), i == N ? '\n' : ' ');
        } else if (!solve_small()) std::abort();'''+s[b:]
def exercise(label,s,san=False):
    tests=small_cases()
    if not Path('check/exact_small.json').exists():exact_small(tests)
    name=build(label,tiny_driver(s),'clang' if san else 'gcc14',SAN if san else [])
    clock_check(label+' frontier',25)
    trial(label,[name],tests,trace=True,seed=22911629)
    d=verify_small(label)
    p,rr=raw(label)
    r=[a[1][name]for a in rr.values()]
    flags=[re.fullmatch(r'proof ([01]) hit ([01])',v['trace'].strip())for v in r]
    assert all(flags)
    d.update(proofs=sum(int(m[1])for m in flags),feasible_linear=sum(int(m[2])for m in flags))
    save('check/'+label+'_certs.json',d)
    print(label,d,flush=True)
