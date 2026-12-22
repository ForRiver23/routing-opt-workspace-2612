"""Verification-only C++ insertions. None of these fragments are packed."""
from pathlib import Path
from make import replace,after,section
def audit(s):
    oracle=Path(__file__).with_name("state.inc").read_text(encoding="ascii")
    if " left_room[MAXN]" in s:
        oracle=after(oracle,"            seen[x]=true;","\n            ok &= s.left_room[p] == p-l[x] && s.right_room[p] == r[x]-p;")
    marker="    template<bool alternate_root>" if "template<bool alternate_root>" in s else "    HOT_NOINL void run_sa("
    if "template<bool any_arc>" in s:marker="    template<bool any_arc>"
    s=replace(s,marker,oracle+"\n    long long probes[12]{};\n"+marker)
    a=s.index(marker)
    b=s.index("\n    }\n",a)
    q=s[a:b]
    q=after(q,"        if (N <= 1) return;","\n        audit_state(st,0);")
    if " uint64_t outgoing[MAXN]" in s:
        q=after(q,"                ++op_count;" if "++op_count;" in q else "                // Op 2 (89/128). Repair a weak arc with a path of legal moves.",'''
                for (int p = 0; p <= N; ++p)
                    if ((st.outgoing[st.pi[p]] ^ edge(st.pi[p], st.pi[p + 1])) & ((1ull << 44) - 1)) std::abort();''')
    m="                    if (st.valid) update_global_best(st);"
    q=q.replace(m,"                    audit_state(st,1);\n"+m)
    m="                auto perform = "
    q=replace(q,m,"                ++probes[0];\n                State initial = st;\n"+m)
    if "move_step(st, t, sign);" in q:
        q=after(q,"move_step(st, t, sign);"," audit_state(st,sign > 0 ? 2 : 3);")
    else:
        x=q.index("\n                };",q.index(m))
        q=q[:x]+"\n                    audit_state(st, sign > 0 ? 2 : 3);"+q[x:]
    if "saved_value >= high" in q:
        q=after(q,"                    if (attempt) {","\n                        ++probes[1];\n                        probes[2] += high > saved_value;")
    if "next_df <= -.003" in q:
        q=after(q,"                        if (saved_value >= high) {","\n                            ++probes[3];")
    if "high_true < 0 &&" in q:
        q=after(q,"                    if (!extend) {","\n                        probes[4] += (high_true < 0) != (high < 0);")
    if "release_at = now + .064;" in q:q=after(q,"release_at = now + .064;"," ++probes[5];")
    if "bool focus = bias" in q:
        focus_end=q.index("\n",q.index("bool focus = bias"))
        q=q[:focus_end]+"\n            probes[6] += focus;"+q[focus_end:]
    mark="                if (keep) {\n"
    q=replace(q,mark,'''                if (!keep) {
                    audit_state(st,4);
                    if (st.G_m != initial.G_m || st.E_m != initial.E_m || st.cost != initial.cost ||
                        std::memcmp(st.pi, initial.pi, sizeof(int16_t)*(N+2))) std::abort();
                }
'''+mark)
    extra='''
                    ++inspect[5];
                    inspect[6] += take > 0;
                    probes[7] += take > 0 && high < 0.;
                    probes[8] += take > 0 && high >= 0.;
                    int actual = 0, expected = last_step.dh;
                    for (int p = 1; p < N; ++p) {
                        actual += int8_t(edge(st.pi[p], st.pi[p+1]) >> 36);
                        actual -= int8_t(edge(initial.pi[p], initial.pi[p+1]) >> 36);
                    }
                    for (int i = 0; i < take; ++i) expected += path[i].dh;
                    double check = fast_delta_obj(st.G_m - initial.G_m, st.E_m - initial.E_m, st.cost - initial.cost)
                                   - (calc_pen(st.cost) - calc_pen(initial.cost));
                    if ((check < 0) != (high < 0)) ++probes[9];
                    @HEAT@
                    if (expected != actual || final_cost != st.cost || std::abs(check - high) > 1e-11)
                        std::abort();'''
    q=after(q,"                    perform(last_step, 1);",extra.replace("@HEAT@","" if "double exit_value = dF" in s else "check += actual * heat_unit;"))
    s=s[:a]+q+s[b:]
    if "move_step(trial, t, 1);" in s:s=after(s,"move_step(trial, t, 1);"," audit_state(trial,5); ++probes[10];")
    m="        State out_st = best_feas.valid ?"
    s=replace(s,m,r'''        if (best_feas.valid) audit_state(best_feas,7);
        std::fprintf(stderr, "STATE");
        for (auto v : inspect) std::fprintf(stderr," %lld",v);
        for (auto v : probes) std::fprintf(stderr," %lld",v);
        std::fprintf(stderr,"\n");
'''+m)
    return s
def telemetry(s):
    s=after(s,"        int down = 0;",'''
        long long counts[7][6]{};
        long long charged = 0, macro_down = 0, all_down = 0, macro_moves = 0, turns = 0;
        int low_mult = 0, high_mult = 0, observed = 0;
        double current = 0., thermal = 0.;''')
    s=after(s,"                    relay_temp = temp;",'''
                    ++observed;
                    low_mult += multiplier <= .1650001;
                    high_mult += multiplier >= 2.099999;
                    current += multiplier;
                    thermal += temp;''')
    s=after(s,"                        double r = 24. / short_n;",'''
                        double overlap = 0., saturated = 0.;''')
    s=after(s,"                                int level = int(r * count + .5);",'''
                                double freq = double(count) / short_n;
                                overlap += freq * freq;
                                saturated += (level == 24);''')
    m="                        short_n = 0;"
    s=replace(s,m,r'''                        std::fprintf(stderr,"EPOCH %.6f %d %.6f %.6f %.8f %.8f %.8f %.8f %.8f %.8f %.8f %lld %lld %lld %lld %lld\n",
                            prog, short_n, 1. - overlap/(N-1), saturated/(N-1), thermal/observed, current/observed,
                            double(low_mult)/observed, double(high_mult)/observed, shadow_cost, st.cost*inv_B,
                            best_feas_obj - exact_log_obj(st.G_m,st.E_m,st.cost), turns,charged,macro_down,all_down,macro_moves);
                        charged = macro_down = all_down = macro_moves = turns = 0;
                        current = thermal = 0.;
                        low_mult = high_mult = observed = 0;
'''+m)
    m="                bool plan = ((rng.next_u32() & 255) < 85U);"
    s=after(s,m,'''
                int heat_bin = int((edge(st.pi[c], st.pi[c+1]) >> 36) & 255) / 4;
                bool in_field = span > 1. && heat_unit > 0.;
                if (in_field) {
                    ++counts[heat_bin][0];
                    counts[heat_bin][1] += plan;
                }
                ++turns;''')
    m="                // Restore the state just before the winning terminal move."
    s=replace(s,m,'''                if (in_field) {
                    counts[heat_bin][2] += take > 0;
                    counts[heat_bin][3] += keep;
                    counts[heat_bin][4] += keep && take > 1;
                    counts[heat_bin][5] += keep && high > 0.;
                }
                if (keep) {
                    charged += high < 0. && high + temp * .56 * std::min(5., mass) >= 0.;
                    macro_down += take > 1 && high < 0.;
                    all_down += high < 0.;
                    macro_moves += take > 1;
                }
'''+m)
    k=s.index("\n    }\n",s.index("    HOT_NOINL void run_sa"))
    s=s[:k]+r'''
        if (span > 1.) for (int i = 0; i < 7; ++i) {
            std::fprintf(stderr,"HEAT %d", i);
            for (auto v : counts[i]) std::fprintf(stderr," %lld",v);
            std::fprintf(stderr,"\n");
        }'''+s[k:]
    return s

def trace(s):
    """Digest every examined rotation, feasible offset, acceptance result and actual move."""
    start=s.index("    HOT_NOINL void run_sa")
    end=s.index("\n    }\n",start)
    q=s[start:end]
    q=after(q,"        if (N <= 1) return;",'''
        uint64_t event_count[5]{};
        uint64_t hist_a = 0x84222325cbf29ce4ULL, hist_b = 0x9e3779b97f4a7c15ULL;
        auto event = [&](int kind, uint64_t word) {
            ++event_count[kind];
            hist_a = std::rotl(hist_a ^ word ^ uint64_t(kind), 23) * 0x9e3779b185ebca87ULL;
            hist_b = std::rotl(hist_b + word + event_count[kind], 41) ^ hist_a;
        };''')
    q=after(q,"            if ((++iter & 255) == 0) {",'''
                event(0, rng.s);
                event(0, uint64_t(st.cost));
                event(0, (uint64_t(st.G_m) << 24) | uint64_t(st.E_m));
                for (int i = 1; i <= N; ++i) event(0, uint64_t(st.pi[i]));''')
    sig="                    auto consider = [&](int a, int len, int b) __attribute__((always_inline)) {"
    q=after(q,sig,'''
                        event(1, unsigned(a) | uint64_t(len + 512) << 10 | uint64_t(b) << 21 | uint64_t(depth) << 31);''')
    q=after(q,"                            if (!offset_ok(st, e, s, t, k)) continue;",'''
                            event(2, unsigned(e) | uint64_t(s) << 10 | uint64_t(t) << 20 |
                                     uint64_t(k) << 30 | uint64_t(depth) << 34);''')
    m="                auto perform = [&](const Rotation& t, int sign) {"
    q=after(q,m,'''
                    event(3, unsigned(t.a) | uint64_t(t.b) << 10 | uint64_t(t.len + 512) << 20 |
                             uint64_t(t.t) << 31 | uint64_t(sign > 0) << 42);''')
    m="                // Restore the state just before the winning terminal move."
    q=replace(q,m,'''                event(4, rng.s);
                event(4, uint64_t(take) | uint64_t(keep) << 10 | uint64_t(log_u_idx) << 11);
                event(4, uint64_t(final_cost));
'''+m)
    q+=r'''
        std::fprintf(stderr,"TRACE");
        for (auto n : event_count) std::fprintf(stderr, " %llu", (unsigned long long)n);
        std::fprintf(stderr, " %llu %llu\n", (unsigned long long)hist_a, (unsigned long long)hist_b);
'''
    return s[:start]+q+s[end:]
def forced(s):
    # Match v15's earlier failure: only the first few seeds finish before a hard cutoff.
    s=replace(s,"return std::max(cpu, wall * 0.60);","return 5. + 0. * std::max(cpu, wall * 0.60);")
    s=replace(s,"            if (timer.elapsed() - start_pool_t > 0.14 && !pool.empty()) break;",
             "            if (int(pool.size()) >= limit_seed || (timer.elapsed() - start_pool_t > 0.14 && !pool.empty())) break;")
    m="    NOINL std::vector<State> build_initial_pool() {"
    s=replace(s,m,"    int limit_seed = 1;\n"+m)
    s=replace(s,"int main() {","int main(int argc, char** argv) {")
    s=replace(s,"    solver.solve();","    if (argc == 2) solver.limit_seed = std::atoi(argv[1]);\n    solver.solve();")
    s=after(s,"    NOINL void emergency_schedule(State& output) const {",r'''
        std::fprintf(stderr, "EMERGENCY\n");''')
    return s
