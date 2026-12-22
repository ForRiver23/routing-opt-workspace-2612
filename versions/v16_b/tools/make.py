"""Reproducible recipes from the untouched v15 source. Test probes never enter the release."""
import argparse, hashlib, json, re, sys
from pathlib import Path
from link import HOME,sync,main as remote

def replace(s,old,new,n=1):
    assert s.count(old)==n,(old[:120],s.count(old),n)
    return s.replace(old,new)
def section(s,start,end,body):
    a=s.index(start)
    b=s.index(end,a)
    return s[:a]+body+s[b:]
def after(s,mark,extra):
    return replace(s,mark,mark+extra)
def baseline():
    f=HOME.parent/"solver_v15_backup.cpp"
    if not f.exists():f=HOME.parents[0]/"solver_v15_backup.cpp"
    data=f.read_bytes()
    assert hashlib.sha256(data).hexdigest()=="ea7a932326bb0c89c3045f0ebb3c951eceb7b565ab41591e24ad6d97d9ff31c4"
    return data.decode("ascii")
def clocked(s,step=1550,pre=250):
    s=section(s,"    inline double elapsed() const {","\n};\n\nstruct XorShift64",f'''    mutable int64_t fake_us = 0;
    inline double elapsed(bool poll = false) const {{
        fake_us += poll ? {step} : {pre};
        return fake_us * 1e-6;
    }}''')
    return replace(s,"                double now = timer.elapsed();","                double now = timer.elapsed(true);")
def probe(s):
    m="        double t0 = timer.elapsed();"
    s=after(s,m,"\n        double cpu_start = Timer::cpu_now();\n        long long op_count=0;")
    m="                // Op 2 (89/128)."
    s=replace(s,m,"                ++op_count;\n"+m)
    a=s.index("\n    }\n",s.index("    HOT_NOINL void run_sa"))
    return s[:a]+r'''
        std::fprintf(stderr, "PASS %.8f %.8f %.8f %llu %llu %lld %lld %lld %lld %u\n",
             t0, span, Timer::cpu_now()-cpu_start, (unsigned long long)iter, (unsigned long long)rng.s,
             (long long)st.G_m, (long long)st.E_m, (long long)st.cost, op_count, log_u_idx);'''+s[a:]
def pitch(s,px):
    mark="    alignas(64) uint64_t edge_data[MAXN * MAXN]{};"
    if px in ["pad","odd"]:
        expr={"pad":"(N | 15) + 1","odd":"((N + 8) & ~15) + 8"}[px]
        s=after(s,mark,"\n    int edge_pitch = 0;")
        s=after(s,"        N = static_cast<int>(sc.read_i64());",f"\n        edge_pitch = {expr};")
        px="edge_pitch"
    else:
        assert 501<=int(px)<=520
    s=replace(s,"edge_data[(u << 9) | v]",f"edge_data[u * {px} + v]",3)
    s=replace(s,"int base = i << 9;\n            for (int j = 1; j <= N; ++j) edge_data[base | j]",
              f"int base = i * {px};\n            for (int j = 1; j <= N; ++j) edge_data[base + j]",2)
    for a,b in [("cu","pv"),("pv - 1","cu + 1")]:
        s=replace(s,f"edge_data[(st.pi[{a}] << 9) | st.pi[{b}]]",f"edge_data[st.pi[{a}] * {px} + st.pi[{b}]]")
    return s
def simple(s):
    s=after(s,"                    const bool predict = plan && depth + 1 < depth_limit;",
        "\n                    const int64_t cost_limit = (predict ? interim : allowed) - st.cost;")
    s=replace(s,"                        int64_t dG = gain_change(sum), dE = int16_t(sum);",
              "                        if (dC > cost_limit) return;\n                        int64_t dG = gain_change(sum), dE = int16_t(sum);")
    s=replace(s,"                        if (nc > interim || (!predict && nc > allowed)) return;\n","")
    s=replace(s,"if (!(gc + dG || ec + dE || cc + dC) || !(prev.g + dG || prev.e + dE || prev.c + dC))",
              "if ((dC == -cc && dG == -gc && dE == -ec) ||\n                                (dC == -prev.c && dG == -prev.g && dE == -prev.e))")
    s=after(s,"                double high = -1e30;","\n                const double start_penalty = calc_pen(initial_cost);")
    s=replace(s,"(calc_pen(nc) - calc_pen(initial_cost))","(calc_pen(nc) - start_penalty)",2)
    s=replace(s,"                        double key = dF;\n                        if (predict && dF < 0 && dF > -0.005) {",
             "                        double key = dF;\n                        if (predict && best_key < 10 && dF < 0 && dF > -0.005) {")
    return s
def compact_csr(s):
    # Position extrema only. Successor of x is after x in a feasible order.
    # Running the scans in unsigned arithmetic turns the interval test into one comparison.
    s=replace(s,"if (z >= lo && z < hi) {","if (unsigned(z - lo) < unsigned(hi - lo)) {",2)
    s=replace(s,"if (p > cu && p < pv) {","if (unsigned(p - cu - 1) < unsigned(gap)) {",2)
    s=replace(s,"                            int slack[MAXN];","                            int16_t slack[MAXN];")
    s=replace(s,"slack[p] = std::min(slack[p + 1], p - l[st.pi[p]]);",
              "slack[p] = static_cast<int16_t>(std::min<int>(slack[p + 1], p - l[st.pi[p]]));")
    return s
def recipes(s,part):
    if part=="base":return s
    if part in ("audit","forced","telemetry","trace"):
        import diagnose
        return getattr(diagnose,part)(s)
    if part in ["pad","odd","504","513","520"]:return pitch(s,part)
    if part=="simple":return simple(s)
    if part=="csr":return compact_csr(s)
    if part in ("filter","partition","gate","skip","cost","mask","wide","window",
                "tourney","pickint","rankint","split","rootloop","tight","whole","partall","strictpart","live","lazy",
                "sparse","bounds16","bounds32","node","product","tailcsr"):
        import kernel
        return kernel.apply(s,part)
    import search
    return search.apply(s,part)
def materialize(recipe):
    s=baseline()
    for mod in recipe.split("+"):s=recipes(s,mod)
    return s
def create(args):
    p=argparse.ArgumentParser()
    p.add_argument("arms",nargs="+",help="armName=mod1+mod2")
    p.add_argument("--clock",type=int)
    p.add_argument("--probe",action="store_true")
    p.add_argument("--build",action="store_true")
    p.add_argument("--pack",action="store_true")
    p.add_argument("--release",action="store_true")
    a=p.parse_args(args)
    built=[]
    for entry in a.arms:
        name,_,recipe=entry.partition("=")
        assert re.fullmatch("[a-zA-Z0-9_]+",name)
        s=materialize(recipe or name)
        if a.clock:s=clocked(s,a.clock)
        if a.probe or a.clock:s=probe(s)
        if a.pack:
            sys.path.insert(0,str(HOME))
            from pack_submit import pack_cpp
            s=pack_cpp(s)
        data=s.encode("ascii")
        path=HOME/"src"/(name+".cpp")
        if a.release:
            assert len(a.arms)==1 and not a.clock and not a.probe and not a.pack and not (HOME/"freeze.json").exists()
            path=HOME/"solver.cpp"
        if path.exists() and not a.release:
            assert data==path.read_bytes(),name
        else:path.write_bytes(data)
        h=hashlib.sha256(data).hexdigest()
        print(name,len(data),h,flush=True)
        built.append(name)
        spec=dict(name=name,recipe=recipe or name,clock=a.clock,probe=a.probe or bool(a.clock),packed=a.pack,sha256=h)
        (HOME/"src"/(name+".json")).write_text(json.dumps(spec,indent=1)+"\n",encoding="ascii",newline="\n")
    if a.build:
        assert not a.release
        sync(*[HOME/"src"/(name+".cpp") for name in built])
        remote(["build",*built])
if __name__=="__main__":create(sys.argv[1:])
