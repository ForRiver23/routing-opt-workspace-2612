"""Merge disjoint hunks against the shared v15 ancestor, then audit and package."""
from bench import *
from safety import change
from pack_submit import pack_cpp, strip_comments, RESERVED
import difflib

A, B = ROOT / 'v16_a', ROOT / 'v16_b'
ARMS = ['ab_full', 'ab_arch', 'ab_fast_exact']
REF = {'v15':PACKED, 'v16_a':A/'solver_submit.cpp', 'v16_b':B/'solver_submit.cpp'}
REF_HASHES = ['aea5c859b38d089ce9be65668855bbefff67a8a07ce947751732193ce379d267',
              '895dcad3e61ec6fa29fec87ab315277f202747315fac363fc44b2fbb2deee946',
              'dbc18f8211a580693b2ff5f7d9c9cdc3c6860fed3994ba7bd4c51e5b4ff62193']
BASE_TEXT=BASE.read_text('ascii')
PATCHES={'archive':A/'archive.patch','exact':A/'exact.patch','engine':B/'track_b.patch'}

def parsepatch(path):
    lines=path.read_text('ascii').splitlines(keepends=True)
    assert lines[:2]==['--- a/solver.cpp\n','+++ b/solver.cpp\n']
    i=2
    while i<len(lines):
        h=re.fullmatch(r'@@ -(\d+),(\d+) \+(\d+),(\d+) @@\n',lines[i])
        assert h,lines[i]
        start,old,_,new=map(int,h.groups())
        i+=1
        a=[];b=[]
        while i<len(lines) and not lines[i].startswith('@@'):
            sign,text=lines[i][0],lines[i][1:]
            assert sign in ' +-'
            if sign!='+':a.append(text)
            if sign!='-':b.append(text)
            i+=1
        assert len(a)==old and len(b)==new
        yield start-1,a,b

def merged(*parts):
    src=BASE_TEXT.splitlines(keepends=True)
    hunks=sorted(t for name in parts for t in parsepatch(PATCHES[name]))
    cursor=0
    out=[]
    for start,a,b in hunks:
        assert cursor<=start and src[start:start+len(a)]==a,(start,cursor)
        out+=src[cursor:start]+b
        cursor=start+len(a)
    return ''.join(out+src[cursor:])

def access(s):
    # The only explicit edge_data indexing is now in the two overloads.
    s=change(s,'    inline uint64_t edge(int u, int v) const { return edge_data[u * edge_pitch + v]; }',
        '''    inline uint64_t& edge(int u, int v) { return edge_data[u * edge_pitch + v]; }
    inline uint64_t edge(int u, int v) const { return edge_data[u * edge_pitch + v]; }''')
    for kind in ['auto&','uint64_t&']:
        s=change(s,kind+' word = edge_data[u * edge_pitch + v];',kind+' word = edge(u, v);')
    target='            int base = i * edge_pitch;\n            for (int j = 1; j <= N; ++j) edge_data[base + j]'
    assert s.count(target)==2
    s=s.replace(target,'            for (int j = 1; j <= N; ++j) edge(i, j)')
    for a,b in [('cu','pv'),('pv - 1','cu + 1')]:
        s=change(s,f'&edge_data[st.pi[{a}] * edge_pitch + st.pi[{b}]]',f'&edge(st.pi[{a}], st.pi[{b}])')
    return s

def accelerated(s):
    # Count reachable states first, using the SAME window, dependency, and hash
    # transitions. A destination with a specific last agent has one source set.
    # No score or trace is needed to predict storage on every later tangent.
    s=change(s,'        using Wide = __int128_t;', '''        // Pass zero counts reachable sets and tails without computing any
        // objective values. This detects all capacity failures before we
        // allocate a full trace. A slow probe only gives up the exact solver.
        const double probe_end = timer.elapsed() + .215;
        int occupancy[MAXN]{};
        for (int u = 1; u <= N; ++u) {
            ++occupancy[l[u]];
            --occupancy[r[u] + 1];
        }
        for (int i = 1; i <= N; ++i)
            if ((occupancy[i] += occupancy[i - 1]) > 64) return false;
        using Wide = __int128_t;''')
    s=change(s,'''        tails.reserve(max_layer);
        next.reserve(max_layer);
        trace.reserve(max_trace);
''','')
    s=change(s,'''        for (int pass = 0; pass < 9; ++pass) {
            int64_t den = Q_milli_sum + target;
            if (!den || timer.elapsed() > 1.95) return false;
            for (int u = 1; u <= N; ++u)
                for (int v = 1; v <= N; ++v)
                    scaled[u * (N + 1) + v] = Wide(B) * (500000LL * getS(v, u) - den * getR(v, u));''',
    '''        int count_trace = 1, widest = 1;
        for (int pass = 0; pass <= 9; ++pass) {
            int64_t den = Q_milli_sum + target;
            if (!den || timer.elapsed() > 1.95) return false;
            if (pass == 1) {
                tails.reserve(widest);
                next.reserve(widest);
                trace.reserve(count_trace);
            }
            if (pass) {
                for (int u = 1; u <= N; ++u)
                    for (int v = 1; v <= N; ++v)
                        scaled[u * (N + 1) + v] = Wide(B) * (500000LL * getS(v, u) - den * getR(v, u));
            }''')
    s=change(s,'''                if (timer.elapsed() > 2.25) return false;
                uint64_t fresh''','''                if (timer.elapsed() > (pass ? 2.25 : probe_end)) return false;
                int count_layer = 0;
                uint64_t fresh''')
    s=change(s,'                        // The predecessor SET for (rem,u) is unique.', '''                        if (!pass) {
                            if (++count_layer > max_layer || ++count_trace > max_trace) return false;
                            if (!(count_trace & 65535) && timer.elapsed() > probe_end) return false;
                            continue;
                        }
                        // The predecessor SET for (rem,u) is unique.''')
    s=change(s,'''                src.swap(dst);
                tails.swap(next);
            }
            int win = 0;''','''                src.swap(dst);
                if (pass) tails.swap(next);
                else widest = std::max(widest, count_layer);
            }
            if (!pass) continue;
            int win = 0;''')
    return s

def spaced(s):
    # Every third 128-round boundary, with the clock and cooling cadence
    # kept at the original 256. Do not sample the shorter follow-up passes.
    s=change(s,'            if ((++iter & 255) == 0) {','''            // Sample every 384 proposals without changing the clock,
            // cooling, heat or feedback cadence.
            if ((++iter & 127) == 0 && recording && span > 1. && iter % 384 == 0)
                capture_route(st, false);
            if ((iter & 255) == 0) {''')
    return change(s,'''                    if (prog >= .18) {
                        recording = true;
                        capture_route(st, false);
                    }''','''                    if (prog >= .18) recording = true;''')

def body(name):
    assert name in [*ARMS,'ab_fast256','ab_full384']
    s=access(merged('archive','engine',*(['exact'] if name!='ab_arch' else [])))
    if name in ('ab_fast_exact','ab_fast256'):s=accelerated(s)
    if name in ('ab_fast_exact','ab_full384'):s=spaced(s)
    s=change(s,'| v16 Track B','| v16-AB '+name)
    s=change(s,'                int j = links[g];','''                // chain[g] links bucket roots. Other chain entries link
                // distinct endpoints for that group. Stop at the root.
                int j = links[g];''')
    s=change(s,'                back_mix[p][a] = int16_t(from);','''                // Equal visited sets have equal output token counts,
                // independent of the order used to reach them.
                back_mix[p][a] = int16_t(from);''')
    if name!='ab_arch':
        s=change(s,'        using Wide = __int128_t;', '''        // With T = Q + target, maximize the exact tangent numerator
        // B*(500000*G - T*E) - 500000*T*(C - C0) over the relaxation.
        // The trace packs a 9-bit vertex and a 23-bit predecessor index.
        using Wide = __int128_t;''')
    return s

def check(name,s,p):
    z=strip_comments(s)
    reads=[line.strip() for line in z.splitlines() if 'edge_data' in line]
    assert len(reads)==3 and 'edge_data[MAXN * MAXN]' in reads[0]
    assert all('edge(int u, int v)' in line and 'edge_data[u * edge_pitch + v]' in line for line in reads[1:])
    assert 'edge_pitch = ((N + 8) & ~15) + 8;' in z and z.count('edge_pitch')==4
    assert z.count('__builtin_prefetch(&edge(')==2
    for k in ['visits','link_credit','wspt_fgap']:
        assert [l.strip()for l in z.splitlines()if k+'[' in l]==[l.strip()for l in strip_comments(BASE_TEXT).splitlines()if k+'[' in l]
    access_lines=[l.strip() for l in z.splitlines() if '<< 9' in l]
    assert all(any(x in l for x in ('visits[','link_credit[','wspt_fgap[','trace.push_back('))for l in access_lines)
    mix=z[z.index('bool mix_archive('):z.index('void run_sa(')]
    assert all(t in mix for t in ('q < 8','done[g].w[q] == done[a].w[q]','e_val(alpha,','eval_full(child);','sample_rng.randint'))
    assert 'scan_' not in mix and '_csr' not in mix
    if name!='ab_arch':
        ex=z[z.index('bool solve_pockets()'):z.index('void solve()')]
        assert all(t in ex for t in ('anc[u].test(who[z])','getS(v, u)','getR(v, u)','eval_full(result);','if (!result.valid) return false;', 'result.G_m == target'))
        assert 'scan_' not in ex and '_csr' not in ex and '__int128_t' in p and '__int128_t' in RESERVED
    builtins=sorted(set(re.findall(r'\b__builtin_\w+',z)))
    assert all(t in p for t in builtins)
    assert 'scan_out_beg[N + 1] = no;' in z and 'scan_in_beg[N + 1] = ni;' in z
    assert z.count('csz2 = std::min(csz2, 10)')==1
    for start,end in [('constexpr double HARD_DEADLINE_SEC','struct XorShift64'),
                      ('    NOINL bool solve_small() const {','    // A suspension during startup'),
                      ('    NOINL void emergency_schedule(State& output) const {','\n    }\n'),
                      ('        State out_st = best_feas.valid ? best_feas : last_verified_best;','} // namespace')]:
        section=lambda a:a[a.index(start):a.index(end,a.index(start)+len(start))]
        assert section(s)==section(BASE_TEXT),start
    assert statbytes(p)['bytes_crlf']<65535
    return dict(edge_mentions=reads,kept_512_or_trace=access_lines,builtins=builtins,has_exact=name!='ab_arch',
                preflight='probe_end' in z,interval=384 if 'iter % 384' in z else 256,
                readable=statbytes(s),packed=statbytes(p))

def make(name):
    s=body(name)
    p=pack_cpp(s)
    meta=check(name,s,p)
    for suf,data in [('',s),('_submit',p)]:
        path=Path('variants',name+suf+'.cpp')
        if path.exists(): assert sha(path)==sha(data),path
        else:write(path,data)
    save(f'check/{name}_audit.json',meta)
    print(name,meta['packed'],flush=True)
    return meta

def verify():
    assert [sha(p)for p in REF.values()]==REF_HASHES
    for name,q in read(A/'check/modules.json')['files'].items():
        assert sha(PATCHES[name])==q['sha256']
        assert sha(merged(name))==q['v15_plus_module_sha']
    assert sha(merged('archive','exact'))==read(A/'check/materialized.json')['tested_source']
    assert merged('engine')==(B/'solver.cpp').read_text('ascii')
    assert sha(Path('pack_submit.py'))==sha(A/'pack_submit.py')
    # Non-overlapping patch ranges and exact old context are mandatory.
    meta={k:dict(sha256=sha(p),hunks=sum(1 for _ in parsepatch(p)))for k,p in PATCHES.items()}
    save('check/parents.json',dict(base=sha(BASE),parents={k:sha(p)for k,p in REF.items()},patches=meta,
        unmodified_union=sha(merged('archive','exact','engine')),packer=sha(Path('pack_submit.py')),time=now()))
if __name__=='__main__':
    verify()
    arms=sys.argv[1:] or ARMS
    with cf.ProcessPoolExecutor(min(4,len(arms))) as pool:list(pool.map(make,arms))
