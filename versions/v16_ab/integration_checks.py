"""Re-run the geometry and motion oracles against the integrated candidate."""
from tests_build import *
import importlib.util
def checker(name):
    tools=B/'tools'
    spec=importlib.util.spec_from_file_location('scan_replay',tools/'scans.py')
    methods=importlib.util.module_from_spec(spec);spec.loader.exec_module(methods)
    s=code(name)
    for arm in ARMS:
        assert methods.methods(code(arm),'new')==methods.methods(s,'new')
        a,b='    alignas(64) uint64_t edge_data','    void update_global_best('
        extract=lambda q:q[q.index(a):q.index(b)]
        assert extract(code(arm))==extract(s)
    replay=methods.compose(BASE_TEXT,s,(tools/'scan_replay.cpp.in').read_text('ascii'))
    geometry=(tools/'kernel_tests.cpp.in').read_text('ascii')
    pitch=re.search(r'^        edge_pitch = ([^;\n]+);',s,re.M)[1]
    params={'PITCH':'s.edge_pitch = '+re.sub(r'\bN\b','n',pitch)+';', 'STRIDE':'s.edge_pitch',
        'CMP':'>','SET_EDGE_PITCH':'s.edge_pitch = 24;',
        'SWITCH_GRAPH':'''for (int u=1; u<=n+1; ++u) {
                    s.scan_in_beg[u]=1+int(full && u>y);
                    s.scan_out_beg[u]=1+int(full && u>x);
                }''',
        'ORDER_TEST':'''for (int u=1; u<=s.N; ++u) {
        insist(std::is_sorted(s.red_in_csr+s.red_in_beg[u],s.red_in_csr+s.red_in_beg[u+1]));
        insist(std::is_sorted(s.red_out_csr+s.red_out_beg[u],s.red_out_csr+s.red_out_beg[u+1]));
        insist(std::is_sorted(s.red_in_csr+s.scan_in_beg[u],s.red_in_csr+s.scan_in_beg[u+1]));
        insist(std::is_sorted(s.red_out_csr+s.scan_out_beg[u],s.red_out_csr+s.scan_out_beg[u+1]));
    }
    insist(s.scan_in_beg[1]==s.red_in_beg[s.N+1] && s.scan_out_beg[1]==s.red_out_beg[s.N+1]);
    insist(s.scan_in_beg[s.N+1]<=s.N*(s.N-1) && s.scan_out_beg[s.N+1]<=s.N*(s.N-1));'''}
    for tag,d,u in [('I','in','v'),('O','out','u')]:
        params[tag+'B']=f's.scan_{d}_beg[{u}]'
        params[tag+'E']=f's.scan_{d}_beg[{u} + 1]'
        params[tag+'V']=f's.red_{d}_csr[i]'
    for k,v in params.items():geometry=geometry.replace('@'+k+'@',v)
    assert '@' not in geometry and '@' not in replay
    return [t.replace('#include "solver.cpp"',s)for t in (geometry,replay)]

def diag(s):
    s=change(s,'        if (avg_adj_deg <= 54.0 && timer.elapsed() < 1.95 && solve_pockets()) {',
        r'''        double pre = timer.elapsed();
        bool attempt = avg_adj_deg <= 54.0 && pre < 1.95;
        bool success = attempt && solve_pockets();
        std::fprintf(stderr, "deg %.8f try %d cert %d dp %.6f\n",avg_adj_deg,int(attempt),int(success),timer.elapsed()-pre);
        if (success) {''')
    s=change(s,'        compute_sidney_ranks();\n        auto pool = build_initial_pool();',
        '        return;\n        compute_sidney_ranks();\n        auto pool = build_initial_pool();')
    if 'probe_end' in s:
        s=change(s,'            if (!pass) continue;\n            int win = 0;',
            r'''            if (!pass) {
                std::fprintf(stderr, "count %d peak %d probe %.6f\n",count_trace,widest,timer.elapsed()-(probe_end-.215));
                continue;
            }
            if (int(trace.size()) != count_trace) std::abort();
            int win = 0;''')
    return s
def builds_extra():
    geo,scan=checker('ab_fast_exact')
    jobs=[('mergedGeo',geo),('mergedScan',scan)]
    for n in ['ab_full','ab_fast_exact']:
        jobs.append((n+'_prof',diag(code(n))))
    build_many(jobs,workers=3)
def call(app,args=(),path=None):
    with (path or Path(os.devnull)).open('rb') as f:
        z=sp.run([str(Path('bin')/(app+'.exe')),*args],stdin=f,capture_output=True,env=env('gcc14'),timeout=50)
    assert z.returncode==0 and not z.stderr,(app,args,z.returncode,z.stderr[:200])
    return list(map(int,z.stdout.split()))
def run_geo():
    addresses,largest,signed=call('mergedGeo',['numeric'])
    bounds=dict(zip('graphs single pair block offset flip'.split(),call('mergedGeo',['verify','boundary']),strict=True))
    replay=dict(zip('boundaries random joins locals shifts swaps local_shifts brute_force missing extra'.split(),call('mergedScan'),strict=True))
    assert addresses==sum((n+1)**2 for n in range(1,501)) and largest==252500 and signed==2**21
    assert replay['missing']==replay['extra']==0 and replay['brute_force']>100000 and bounds['graphs']==4290
    cases=read('inputs/dev/cases.json')
    def checkone(x):
        src=ROOT/x['path']
        assert sha(src)==x['sha256']
        counts=call('mergedGeo',path=src)
        return dict(name=x['name'],sha256=x['sha256'],**dict(zip('n arcs kept equal zero_out one_out max_out'.split(),counts,strict=True)))
    with cf.ThreadPoolExecutor(5) as pool:rows=list(pool.map(checkone,cases))
    counts={k:sum(x[k]for x in rows) for k in 'n arcs kept equal zero_out one_out'.split()}
    counts.update(cases=len(rows),highest_degree=max(x['max_out']for x in rows),omitted=counts['arcs']-counts['kept'])
    print(counts,addresses,largest,signed,bounds,replay,flush=True)
    save('check/geometry.json',dict(addresses=addresses,largest=largest,signed=signed,boundaries=bounds,
        scan=replay,totals=counts,rows=rows,finished=now()))
def gate():
    cases=read('inputs/dev/cases.json')+read(A/'inputs/narrow0/cases.json')+read(A/'inputs/stress/cases.json')+[x for x in original() if x['locked']]
    def worker(job):
        j,x=job;test=ROOT/x['path'];assert sha(test)==x['sha256']
        item=dict(sha256=x['sha256'],name=x['name'],suite=x['suite'])
        names=['ab_full','ab_fast_exact'] if j>=196 else ['ab_fast_exact']
        if j%2:names=names[::-1]
        for n in names:
            with test.open('rb') as f:
                z=sp.run([HOME/'bin'/(n+'_prof.exe')],stdin=f,capture_output=True,env=env('gcc14'),timeout=12)
            assert not z.returncode
            t=z.stderr.decode().split()
            data=dict(zip(t[::2],map(float,t[1::2]),strict=True))
            item[n]=data
            if data.get('cert'):
                assert z.stdout and data['try']==1
            item[n]['answer']=sha(z.stdout)
        return item
    with cf.ThreadPoolExecutor(6) as pool:rows=list(pool.map(worker,enumerate(cases)))
    summary={}
    for key in ['dev','narrow','capacity','certified']:
        selected={'dev':rows[:196],'narrow':rows[196:294],'capacity':rows[294:312],'certified':rows[312:]}[key]
        summary[key]={}
        for n in ['ab_full','ab_fast_exact']:
            if n not in selected[0]:continue
            data=[v[n] for v in selected]
            att=[u for u in data if u.get('try')]
            certs=[u for u in att if u.get('cert')]
            fail=[u['dp'] for u in att if not u.get('cert')]
            summary[key][n]=dict(total=len(data),attempts=len(att),certs=len(certs),
                max_probe_s=max([u.get('probe',0) for u in att]+[0]),max_failure_s=max(fail+[0]),
                mean_failure_s=statistics.fmean(fail) if fail else None,
                max_dp_s=max([u['dp'] for u in att]+[0]))
        print(key,summary[key],flush=True)
    save('check/guard.json',dict(summary=summary,rows=rows,finished=now()))
if __name__=='__main__':
    builds_extra()
    run_geo()
    gate()
