"""Track B search modules. Changes compose on readable C++ and are selected on dev data only."""
from make import replace,section,after

def history(s,elite=True,anti=False,weighted=True,ema=0.25):
    s=replace(s,'''    // Sample arcs along the live trajectory. A frequency comes from one
    // completed sampling window. Keep it fixed throughout the next path.''',
    '''    // Sum recent directed edge observations. Only change the pricing
    // field at a poll between proposals, never inside a chain.''')
    s=after(s,"        int short_n = 0;",'''
        bool history_ready = false;
        auto observe = [&](const State& route, int weight) {
            short_n += weight;
            for (int p = 1; p < N; ++p) visits[(route.pi[p] << 9) | route.pi[p + 1]] += weight;
        };''')
    s=replace(s,"                    heat_unit = (prog > 0.1 && prog < 0.96) ? temp * (0.4) / 24. : 0.;",
    "                    heat_unit = temp * (0.4 / 24.) * std::clamp(std::min((prog - .055) * 18., (1. - prog) * 12.), 0., 1.);")
    sample='''                        observe(st, 1);
'''
    if weighted:
        sample='''                        double gap = std::max(0., best_feas_obj - exact_log_obj(st.G_m, st.E_m, st.cost));
                        int weight = 1 + int(3.99 / (1. + gap / (.0002 + 18. * temp)));
                        observe(st, st.valid ? weight : 1);
'''
    s=section(s,"                        const int16_t* pi = st.pi;","                    }\n                }\n                if (prog > 0.85)",sample)
    prior=''
    if elite:
        prior='''                        int qty = short_n;
                        if (best_feas.valid) observe(best_feas, (qty + 3) / 6);
                        for (const State& donor : elites) {
                            double gap = std::max(0., best_feas_obj - exact_log_obj(donor.G_m, donor.E_m, donor.cost));
                            int weight = int(.5 + qty * .025 / (1. + gap / (.001 + 42. * temp)));
                            if (weight) observe(donor, weight);
                        }
'''
    s=replace(s,"                        double r = 24. / short_n;",prior+"                        double r = 24. / short_n;")
    s=replace(s,"                                int level = int(r * count + .5);",f'''                                double recent = r * count;
                                if (history_ready) recent += {ema} * (int((edge(u, v) >> 36) & 255) - recent);
                                int level = int(recent + .5);''')
    s=after(s,"                        short_n = 0;","\n                        history_ready = true;")
    return repel(s) if anti else s
def repel(s):
    s=after(s,"        int short_n = 0;",'''
        // Temporarily encode -1 as the low byte 255 on a stale incumbent.
        // Five changes still have absolute value at most 5 * (24+1) = 125.
        int old_heat[MAXN]{}, old_to[MAXN]{};
        double last_progress = t0, known_score = best_feas_obj, release_at = 0.;''')
    s=after(s,"                double now = timer.elapsed();",'''
                if (release_at && (now >= release_at || now >= end_sec || now >= HARD_DEADLINE_SEC)) {
                    for (int u = 1; u <= N; ++u) if (old_to[u]) set_heat(u, old_to[u], old_heat[u]);
                    release_at = 0.;
                }
                if (best_feas_obj > known_score) {
                    last_progress = now;
                    known_score = best_feas_obj;
                }''')
    s=after(s,"                        short_n = 0;",'''
                        if (prog < .9 && now - last_progress > .35 && best_feas.valid) {
                            last_progress = now;
                            release_at = now + .064;
                            std::fill_n(old_to, N + 1, 0);
                            for (int p = 1; p < N; ++p) {
                                int u = best_feas.pi[p], v = best_feas.pi[p + 1];
                                old_heat[u] = int((edge(u, v) >> 36) & 255);
                                old_to[u] = v;
                                set_heat(u, v, 255);
                            }
                        }''')
    return s
def frontier(s,weight=10,fail=100,share=24):
    s=after(s,"        double heat_unit = 0.;",'''
        bool active_seams = false;''')
    s=after(s,"                    relay_temp = temp;","\n                    active_seams = prog > .20 && prog < .97;")
    m="        auto pick_weak_cut = [&]() -> int {"
    a=s.index(m)
    b=s.index("\n        };",a)
    q=s[a:b]
    head='''        // The middle of the occupancy range has the largest p*(1-p).
        // Keep unweighted tournaments and the original uniform draw.
'''
    if fail:
        head+='''        int failed_to[MAXN]{}, losses[MAXN]{};
        uint64_t last_miss[MAXN]{};
'''
    mark="            if ((rng.next_u32() & 7) == 0) return c1;"
    option='' if not fail else f'''
                    if (failed_to[u] == v && iter - last_miss[u] < 4096) value += {fail} * losses[u];'''
    q=replace(q,m,head+"        auto pick_weak_cut = [&](bool bias = false) -> int {")
    q=replace(q,mark,f'''            unsigned draw = rng.next_u32();
            if ((draw & 7) == 0) return c1;
            bool focus = bias && active_seams && (draw & {share});
            auto seam = [&](int k) {{
                int u = st.pi[k], v = st.pi[k + 1];
                uint64_t word = edge(u, v);
                int value = int(int64_t(word) >> 44);
                if (focus) {{
                    int q = std::max(0, int(int8_t(word >> 36)));
                    value -= {weight} * q * (24 - q);{option}
                }}
                return value;
            }};''')
    for x,y in [("we","c1"),("ek","ck")]:
        q=replace(q,f"double {x} = utility(st.pi[{y}], st.pi[{y} + 1]);",f"int {x} = seam({y});")
    s=s[:a]+q+s[b:]
    extra="\n                int from = st.pi[c], to = st.pi[c + 1];" if fail else ""
    s=replace(s,"                int c = pick_weak_cut();\n                bool plan =",f"                int c = pick_weak_cut(true);{extra}\n                bool plan =")
    if fail:
        s=after(s,"                // Restore the state just before the winning terminal move.",'''
                if (active_seams) {
                    if (keep || failed_to[from] != to || iter - last_miss[from] >= 4096) losses[from] = 0;
                    if (!keep) losses[from] = std::min(8, losses[from] + (take ? 1 : 2));
                    failed_to[from] = to;
                    last_miss[from] = iter;
                }''')
    return s
def archive(s,mode):
    # Feasible records are rare. A tangent of log(g) cheaply rejects non-records.
    begin=s.index("                struct Rotation {")
    a=s.index("                constexpr int depth_limit",begin)
    struct=s[begin:a].replace("            ","",1)
    struct="\n".join(v[12:] if i else v for i,v in enumerate(struct.splitlines()))+"\n"
    s=s[:begin]+s[a:]
    a=s.index("                auto perform = [&](const Rotation& t, int sign) {")
    b=s.index("\n                };",a)+len("\n                };")
    perform=s[a:b].splitlines()
    definition="    inline void move_step(State& st, const Rotation& t, int sign) {\n"+"\n".join(v[12:] for v in perform[1:-1])+"\n    }\n"
    s=s[:a]+'''                auto perform = [&](const Rotation& t, int sign) { move_step(st, t, sign); };'''+s[b:]
    marker="    HOT_NOINL void run_sa("
    s=replace(s,marker,struct+definition+'''
    // Copy only the rare contender. The live trajectory and its proposal
    // statistics are unchanged if this move is later rejected by the chain.
    NOINL void save_step(const State& st, const Rotation& t) {
        State trial = st;
        move_step(trial, t, 1);
        update_global_best(trial);
    }

'''+marker)
    pos='''                // A tangent at the initial gain gives an upper bound on the
                // unpriced objective delta. Use exact logs on either side of
                // zero and the incumbent boundary, including zero-quality ties.
                const double entry_obj = exact_log_obj(st.G_m, st.E_m, st.cost);
                const bool positive_base = Q_milli_sum + st.G_m > 0;
                double high_true = -1e30;
                auto observe_exit = [&](int a, int len, int b, int t, int64_t dg, int64_t de, int64_t dc) {
                    int64_t nc = st.cost + dc;
                    if (nc > B) return;
                    double bound = (gc + dg) * inv_QG - (cc + dc) * inv_B - .000002 * (ec + de);
                    double limit = best_feas_obj - entry_obj;
                    if (high_true < 0.) limit = std::min(0., limit);
                    if (positive_base && bound < limit - 1e-11) return;
                    double obj = exact_log_obj(st.G_m + dg, st.E_m + de, nc);
                    high_true = std::max(high_true, obj - entry_obj);
                    if (!best_feas.valid || obj > best_feas_obj + 1e-13)
                        save_step(st, {a, len, b, dg, de, dc, t, 0});
                };
'''
    if mode=="record":
        pos=pos.replace("                double high_true = -1e30;\n","").replace("                    if (high_true < 0.) limit = std::min(0., limit);\n","").replace("                    high_true = std::max(high_true, obj - entry_obj);\n","")
    else:
        s=replace(s,"performed - take < 5 && high < 0 &&","performed - take < 5 && high_true < 0 &&")
    s=after(s,"                double high = -1e30;","\n"+pos.rstrip())
    for spaces,move in [(24,"a, len, b, 0"),(28,"e, -k, s, t")]:
        pad=" "*spaces
        k="\n"+pad+"double dF = fast_delta_obj(gc + dG, ec + dE, cc + dC) +"
        s=replace(s,k,"\n"+pad+"observe_exit("+move+", dG, dE, dC);"+k)
    if mode=="coldexit":
        # De-bias only the terminal choice & acceptance. Continuation can use heat.
        for spaces in (24,28):
            pad=" "*spaces
            mark="\n"+pad+"if (dF > high && nc <= allowed) {\n"+pad+"    high = dF;"
            s=replace(s,mark,"\n"+pad+"double exit_value = dF - (prior_heat + delta_heat) * heat_unit;\n"+pad+"if (exit_value > high && nc <= allowed) {\n"+pad+"    high = exit_value;")
    return s

def offset(s,mode):
    m='''                        if (plan && !depth) {
                            int k = rng.randint(1, 3);
                            offset_try(pv, cu + 1, k, 1);
                            offset_try(cu + 1 - k, pv - k, k, -1);
                        }'''
    if mode=="broad":
        code='''                        if (plan && depth <= 1) {
                            for (int k = 1; k <= 2; ++k) {
                                offset_try(pv, cu + 1, k, 1);
                                offset_try(cu + 1 - k, pv - k, k, -1);
                            }
                        }'''
    else:
        code=m+'''
                        if (plan && depth == 1 && (lock_ratio > .01 ||
                                st.tight_L.test(pv) || st.tight_R.test(cu))) {
                            int k = rng.randint(1, 2);
                            offset_try(pv, cu + 1, k, 1);
                            offset_try(cu + 1 - k, pv - k, k, -1);
                        }'''
    return replace(s,m,code)
def fork(s,strict=False):
    # Retain a runner-up distinct from the root winner by its aggregate deltas.
    # The first branch's saved exit is compared with the second under one draw.
    m="                for (int depth = 0; depth < depth_limit; ++depth) {"
    s=replace(s,m,'''                Rotation next_root{}, saved[depth_limit], saved_last{};
                double next_key = -1e30, next_df = -1e30, first_key = -1e30;
                double saved_value = -1e30;
                int root_c = c, saved_take = 0;
                int64_t saved_cost = 0;
                for (int attempt = 0; attempt < 2; ++attempt) {
'''+m)
    m="                    // Save the best actual termination independently of the step"
    code='''                    auto rank_step = [&](double key, double value, const Rotation& move) __attribute__((always_inline)) {
                        if (key > best_key) {
                            if (!depth && plan) {
                                next_key = best_key;
                                next_df = best_dF;
                                next_root = step;
                            }
                            best_key = key;
                            best_dF = value;
                            step = move;
                        } else if (!depth && plan && key > next_key &&
                                   (step.c != move.c || step.g != move.g || step.e != move.e)) {
                            next_key = key;
                            next_df = value;
                            next_root = move;
                        }
                    };
                    if (attempt && !depth) {
                        step = next_root;
                        best_dF = next_df;
                        best_key = next_key;
                        if (initial_cost + step.c <= allowed) {
                            high = fast_delta_obj(step.g, step.e, step.c) + step.dh * heat_unit -
                                   (calc_pen(initial_cost + step.c) - calc_pen(initial_cost));
                            take = 1;
                            final_cost = initial_cost + step.c;
                            last_step = step;
                        }
                    } else {
'''
    if "double exit_value = dF" in s:code=code.replace("+ step.dh * heat_unit -","-")
    s=replace(s,m,code+m)
    for pad,move in [(24,"a, len, b, dG, dE, dC, 0, delta_heat"),(28,"e, -k, s, dG, dE, dC, t, delta_heat")]:
        indent=" "*pad
        before="if (key > best_key) {\n"+indent+"    best_key = key;\n"+indent+"    best_dF = dF;\n"+indent+"    step = {"+move+"};\n"+indent+"}"
        s=replace(s,before,"rank_step(key, dF, {"+move+"});")
    m="                    // Compare the observed repair of the open link at c"
    s=replace(s,m,"                    }\n                    if (!depth && !attempt) first_key = best_key;\n"+m)
    m="                // Charge nominal cuts along the selected prefix only."
    guard="high >= -0.0004 || next_key < first_key - .00028" if strict else "high >= 0 || next_key < first_key - .00060"
    code='''                    if (attempt) {
                        if (saved_value >= high) {
                            while (performed) perform(path[--performed], -1);
                            high = saved_value;
                            take = saved_take;
                            final_cost = saved_cost;
                            last_step = saved_last;
                            for (int i = 0; i + 1 < take; ++i) path[i] = saved[i];
                        }
                        break;
                    }
                    if (!next_root.len || next_df <= -.003 || @GUARD@) break;
                    // Restore the original order, retaining the first path's best legal exit.
                    saved_value = high;
                    saved_last = last_step;
                    saved_take = take;
                    saved_cost = final_cost;
                    for (int i = 0; i + 1 < take; ++i) saved[i] = path[i];
                    while (performed) perform(path[--performed], -1);
                    high = -1e30;
                    gc = ec = cc = 0;
                    prior_heat = take = sx = sy = 0;
                    prev_val = 0.;
                    spare = 1.;
                    c = root_c;
                }
'''.replace("@GUARD@",guard)
    if "double high_true =" in s:code=code.replace("                    high = -1e30;","                    high = high_true = -1e30;")
    s=replace(s,m,code+m)
    m="                    perform(last_step, 1);"
    s=replace(s,m,"                    while (performed < take) perform(path[performed++], 1);\n"+m)
    return s
def macro(s,mode):
    m='''                bool keep =
                    take && metro_accept(high < 0 ? high + temp * (0.56) * std::min(5., mass) : high, final_cost);'''
    if mode=="late":
        s=after(s,"        int down = 0;",'''
        // Look back over the last 64 feasible multi-step proposals. Never
        // spend more than four temperatures of the recent improvement.
        double history[64]{};
        unsigned history_age = 0;''')
        marker="                bool plan = ((rng.next_u32() & 255) < 85U);"
        if "const double entry_obj" in s:
            expr="entry_obj"
        else:
            s=after(s,marker,'''
                double old_score = plan && span > 1. && st.valid ?
                    exact_log_obj(st.G_m, st.E_m, st.cost) : 0.;''')
            expr="old_score"
        return replace(s,m,'''                double credit = temp * .56 * std::min(5., mass);
                if (span > 1. && take > 1 && initial_cost <= B && final_cost <= B) {
                    double& past = history[history_age & 63];
                    if (history_age >= 64) credit = std::max(credit, std::min(4. * temp, @SCORE@ - past));
                    past = @SCORE@;
                    ++history_age;
                }
                bool keep = take && metro_accept(high < 0 ? high + credit : high, final_cost);'''.replace("@SCORE@",expr))
    if mode=="smooth":
        s=after(s,"        int down = 0;","\n        double trend = 0.;")
        return replace(s,'''                double deviation = st.cost * inv_B - 0.9992;
                shadow_cost = std::clamp(shadow_cost + 0.12 * std::clamp(deviation * 600., -1., 1.), 0., 3.0);''',
        '''                // Average clipped pressure over consecutive batches. Decrease
                // the desired spare capacity as the proposal temperature falls.
                double reserve = std::clamp(6. * temp, .00008, .0012);
                double deviation = st.cost * inv_B + reserve - 1.;
                trend += .3 * (std::clamp(deviation * 600., -1., 1.) - trend);
                shadow_cost = std::clamp(shadow_cost + .088 * trend, 0., 3.);''')
    weight={"deep":".82 * std::clamp(mass - .50, 0., 5.)",
             "short":".56 * std::min(5., mass) * (take == 1 ? .52 : 1.)",
             "long":"(take == 1 ? .56 * mass : .82 * std::clamp(mass - .50, 0., 5.))",
             "over":"1.02 * std::clamp(mass - .60, 0., 5.)",
             "progress":"(.86 - .36 * std::clamp((target - .005) / .10, 0., 1.)) * std::clamp(mass - .32, 0., 5.)",
             "cool":"(.60 + .38 * std::clamp((target - .005) / .10, 0., 1.)) * std::clamp(mass - .33, 0., 5.)",
             "sqrt":"1.16 * std::sqrt(std::min(6., mass))",
             "macro":".70 * std::min(6., mass) * (take > 1 ? 1. : .72)",
             "tail":".55 * std::min(8., mass)",
             "single":".80 * std::min(4., mass) * (take > 1 ? .62 : 1.)"}[mode]
    return replace(s,m,'''                double threshold = temp * '''+weight+''';
                bool keep = take && metro_accept(high < 0 ? high + threshold : high, final_cost);''')
def exits(s,mode):
    m="                double high = -1e30;"
    s=after(s,m,'''
                int applied_cuts = 0, alt_take = 0;
                int64_t alt_cost = 0;
                double alt_value = -1e30, alt_bill = -1e30;
                Rotation alt_move{};
                auto nominal = [](const Rotation& x) { return x.t ? 5 : x.len < 0 && x.b > x.a - x.len ? 4 : 3; };
                auto bonus = [&](int cuts) { return temp * .56 * std::min(5., .25 * cuts); };''')
    m="                    Rotation step{};"
    s=after(s,m,'''
                    double exit_score = -1e30;
                    Rotation exit_move{};
                    int64_t exit_cost = 0;''')
    for spaces in (24,28):
        sp=" "*spaces
        m=sp+"if (dF > high && nc <= allowed) {\n"+sp+"    high = dF;\n"+sp+"    take = depth + 1;\n"+sp+"    final_cost = nc;\n"+sp+"    last_step = "
        x=sp+"if (dF > exit_score && nc <= allowed) {\n"+sp+"    exit_score = dF;\n"+sp+"    exit_cost = nc;\n"+sp+"    exit_move = "
        s=replace(s,"\n"+m,"\n"+x)
    m="                    // Compare the observed repair of the open link at c"
    s=replace(s,m,'''                    if (exit_score > high) {
                        high = exit_score;
                        take = depth + 1;
                        final_cost = exit_cost;
                        last_step = exit_move;
                    }
                    if (high < 0. && exit_score > -1e20) {
                        double bill = exit_score + bonus(applied_cuts + nominal(exit_move));
                        if (bill > alt_bill) {
                            alt_value = exit_score;
                            alt_bill = bill;
                            alt_take = depth + 1;
                            alt_cost = exit_cost;
                            alt_move = exit_move;
                        }
                    }
'''+m)
    s=after(s,"                    perform(step, 1);","\n                    applied_cuts += nominal(step);")
    expr="bill <= temp * log_u_tbl[log_u_idx & 65535]" if mode=="retryexit" else "true"
    m="                bool keep =\n                    take && metro_accept(high < 0 ? high + temp * (0.56) * std::min(5., mass) : high, final_cost);"
    return replace(s,m,'''                double bill = high < 0. ? high + temp * .56 * std::min(5., mass) : high;
                // Only a negative raw exit can be replaced. Look at the same
                // uniform variate as the single subsequent Metropolis test.
                if (high < 0. && alt_take && alt_bill > bill && @EXPR@) {
                    take = alt_take;
                    final_cost = alt_cost;
                    last_step = alt_move;
                    high = alt_value;
                    bill = alt_bill;
                }
                bool keep = take && metro_accept(bill, final_cost);'''.replace("@EXPR@",expr))

def target_rank(s,mode):
    # Change just the two-choice root ranking, retaining sampling and width.
    m="                                double score = -0.6 * (use_out ? utility(a, y) : utility(x, b)) - 4e-05 * z;"
    code=m
    if mode in ("feasible","net","guide"):
        code='''                                // When neither endpoint can cross the gap on its own,
                                // a reverse target needs a compatible internal split.
                                if (pv <= cu && l[st.pi[cu]] >= pv && r[st.pi[pv]] <= cu) {
                                    int left = pv + cu - r[st.pi[pv]];
                                    int right = pv + cu - 1 - l[st.pi[cu]];
                                    if (left > right || st.tight_R.next_one(pv, left) <= left ||
                                        st.tight_L.next_one(right + 1, cu) <= cu) return -1e6;
                                }
'''+code
    if mode in ("net","turn"):
        code+='''
                                double value = utility(x, y);
                                score += .32 * value + .09 * std::max(-.0015, utility(a, b));'''
    if mode in ("guide","bond"):
        code+='''
                                int restore = int(int8_t(edge(x, y) >> 36));
                                int broken = int(int8_t((use_out ? edge(a, y) : edge(x, b)) >> 36));
                                score += 2.1 * heat_unit * (restore - broken);'''
    return replace(s,m,code)
def guarded(s,stop):
    # The same exact record logic, with a single bound for each depth.
    # On |x|<.02, log(1+x)-(x-x*x/2) has magnitude < .00000273.
    s=archive(s,"honest" if stop else "record")
    first=s.index("    HOT_NOINL void run_sa(")
    last=s.index("\n    }\n",first)
    q=s[first:last]
    init="        double inv_QG = safe_inv_QG(st.G_m);"
    q=after(q,init,"\n        double entry_score = exact_log_obj(st.G_m, st.E_m, st.cost);")
    q=q.replace("                    inv_QG = safe_inv_QG(st.G_m);","                    inv_QG = safe_inv_QG(st.G_m);\n                    entry_score = exact_log_obj(st.G_m, st.E_m, st.cost);")
    q=replace(q,"                const double entry_obj = exact_log_obj(st.G_m, st.E_m, st.cost);",
              "                const double entry_obj = entry_score;")
    q=section(q,"                    double bound = (gc + dg) * inv_QG","                    double obj = exact_log_obj(st.G_m + dg","")
    for pad,move in [(24,"a, len, b, 0"),(28,"e, -k, s, t")]:
        m=" "*pad+"observe_exit("+move+", dG, dE, dC);"
        q=replace(q,"\n"+m+"\n","\n")
        m=" "*pad+"if (dF > high && nc <= allowed) {"
        q=replace(q,"\n"+m,"\n"+" "*pad+"if (dF >= gate_value) observe_exit("+move+", dG, dE, dC);\n"+m)
    mark="                    const bool predict = plan && depth + 1 < depth_limit;"
    limit="std::min(0., best_feas_obj - entry_obj)" if stop else "best_feas_obj - entry_obj"
    q=after(q,mark,'''
                    // At most five links change in one move. A feasible exit
                    // has cumulative cost increase <= B - initial_cost, hence
                    // this is a common lower bound on the priced value of a record.
                    double gate_value = positive_base ? @LIMIT@ -
                        shadow_cost * ((B - initial_cost) * inv_B) + (prior_heat - 125) * heat_unit - .00000274 : -1e40;'''.replace("@LIMIT@",limit))
    return s[:first]+q+s[last:]
def root2(s,kind):
    # Probe the opposite orientation if the first draw got stuck, with
    # optional second target on difficult roots. The chain itself stays narrow.
    mark="                        if (!depth && (tr >= csz2 || step.len)) break;"
    cond={"alternate":"!step.len","two":"!step.len || (plan && high < -.0004)",
          "goodroot":"!step.len || (plan && best_key < -.00022)","fullroot":"!step.len || (plan && high < 0.)",
          "expand":"!step.len || (plan && best_key < -.00020)"}[kind]
    q='''                        if (!depth && tr) {
                            if (!(@COND@)) break;
                            if (cand_out_sz[u_left] && cand_in_sz[w_right]) {
                                use_out = !use_out;
                                csz2 = use_out ? cand_out_sz[u_left] : cand_in_sz[w_right];
                            } else if (tr >= csz2) break;
                        }'''.replace("@COND@",cond)
    s=replace(s,mark,q)
    if kind=="expand":s=replace(s,"tr < (depth ? 10 : 2)","tr < (depth ? 10 : (plan ? 4 : 2))")
    return s
def explore(s,mode):
    if mode in ("firm","fluid","softplan"):
        value={"firm":5,"fluid":-5,"softplan":3}[mode]
        return replace(s,"                bool plan = ((rng.next_u32() & 255) < 85U);",f'''                int chance = 85;
                if (heat_unit > 0.) {{
                    int q = int(int8_t(edge(st.pi[c], st.pi[c + 1]) >> 36));
                    chance += (q - 12) * ({value});
                }}
                bool plan = int(rng.next_u32() & 255) < chance;''')
    if mode in ("distinct","resample","tailrank"):
        m='''                        if (tried & bit) {
                            continue;
                        }
                        tried |= bit;'''
        test={"distinct":"!depth","resample":"!depth || tr >= 6","tailrank":"!depth || best_key > -.00020"}[mode]
        return replace(s,m,'''                        if (tried & bit) {
                            if (@TEST@) continue;
                            // A repeated draw can instead inspect the first
                            // as-yet untested rank on this side of the seam.
                            uint32_t mask = uint32_t(~(tried >> (32 * int(use_out)))) & ((1U << csz2) - 1);
                            if (!mask) continue;
                            idx = __builtin_ctz(mask);
                            bit = 1ULL << (idx + 32 * int(use_out));
                        }
                        tried |= bit;'''.replace("@TEST@",test))
    if mode=="barrier":
        s=after(s,"        double lam_pen = tight_budget_regime ? 3.5 : 12.0;",'''
        const double barrier = std::clamp(.115 * range / N, .00068, .00165);''')
        s=replace(s,"best_dF > -0.003 && plan && best_key > high - 0.00068","best_dF > -4.45 * barrier && plan && best_key > high - barrier")
        return s
    raise ValueError(mode)
def limit_fork(s,mode):
    # Branching consumed time on the most constrained cases. Instantiate
    # the original path for those, keeping the decision outside the hot loop.
    s=fork(s,mode=="bstrict")
    marker="    HOT_NOINL void run_sa(State& st, double end_sec, double t_start, double t_end, bool allow_oscillation) {"
    enabled="loose_atsp_regime && N >= 250 && st.cost * inv_B < .62"
    if mode=="bwide":enabled="lock_ratio < .035 && avg_adj_deg > .38 * N"
    s=replace(s,marker,'''    template<bool alternate_root>
    HOT_NOINL void run_sa_paths(State& st, double end_sec, double t_start, double t_end, bool allow_oscillation) {''')
    a=s.index("    HOT_NOINL void run_sa_paths(")
    end=s.index("\n    }\n",a)+len("\n    }\n")
    q=s[a:end]
    q=replace(q,"for (int attempt = 0; attempt < 2; ++attempt)","for (int attempt = 0; attempt < (alternate_root ? 2 : 1); ++attempt)")
    q=replace(q,"if (!depth && plan) {\n                                next_key","if (alternate_root && !depth && plan) {\n                                next_key")
    q=replace(q,"} else if (!depth && plan && key > next_key &&","} else if (alternate_root && !depth && plan && key > next_key &&")
    q=replace(q,"if (!next_root.len || next_df <= -.003 ||","if (!alternate_root || !next_root.len || next_df <= -.003 ||")
    if mode=="bwide":q=replace(q,"next_key < first_key - .00060","next_key < first_key - .00024")
    if mode=="bheat":
        q=replace(q,"next_key < first_key - .00060","next_key < first_key - .00042 || !heat_unit")
        q=replace(q,"high >= 0 || next_key < first_key","high >= -1.8 * temp || next_key < first_key")
    gate='''
    void run_sa(State& st, double end_sec, double t_start, double t_end, bool allow_oscillation) {
        if (@OPEN@)
            run_sa_paths<true>(st, end_sec, t_start, t_end, allow_oscillation);
        else
            run_sa_paths<false>(st, end_sec, t_start, t_end, allow_oscillation);
    }
'''.replace("@OPEN@",enabled)
    return s[:a]+q+gate+s[end:]
def reserve(s,mode):
    # After a step, v15 retains an unused weak seam for the next expansion.
    # Value that same option in the continuation key only while it survives.
    s=after(s,"                    const bool predict = plan && depth + 1 < depth_limit;",'''
                    int spare_pos = sx ? st.pos[sx] : 0;
                    int reserve_quote = sx && st.pos[sy] == spare_pos + 1 ?
                        int(2097152. * std::min(0., spare + .00008)) : 0;''')
    m="                            double debt = d1 / 2097152., debt2 = d2 / 2097152.;"
    weight=".58" if mode=="half" else "1."
    q='''                            // Precisely the cuts after p, q, end (rotation) or
                            // p, q, b-1, end (equal blocks) lose their successors.
                            if (reserve_quote < d2 && spare_pos != a - 1 &&
                                spare_pos != a - 1 + std::abs(len) &&
                                spare_pos != (len > 0 ? b : b - len - 1) &&
                                (len > 0 || spare_pos != b - 1)) {
                                int reserve = int(@WEIGHT@ * reserve_quote);
                                d2 = std::min(d2, std::max(d1, reserve));
                                d1 = std::min(d1, reserve);
                            }
'''.replace("@WEIGHT@",weight)
    s=replace(s,m,q+m)
    if mode=="further":s=replace(s,"key -= debt * 0.8 + debt2 * 0.24;","key -= debt * .80 + debt2 * .36;")
    return s
def profit(s,mode):
    # Use the raw priced, unheated value for the continuation sign.
    s=after(s,"                double high = -1e30;","\n                double top_plain = -1e30;")
    for spaces in (24,28):
        pad=" "*spaces
        mark="\n"+pad+"if (dF > high && nc <= allowed) {"
        q="\n"+pad+"if (nc <= B) top_plain = std::max(top_plain, dF - (prior_heat + delta_heat) * heat_unit);"
        s=replace(s,mark,q+mark)
    s=replace(s,"performed - take < 5 && high < 0 &&","performed - take < 5 && top_plain < 0 &&")
    if mode=="positive":
        m="                bool keep =\n                    take && metro_accept(high < 0 ?"
        s=replace(s,m,"                if (top_plain > 0. && high < 0. && final_cost <= B) high = 0.;\n"+m)
    return s

def select_seam(s,mode):
    # Main trajectory probes show the largest per-root yield at the
    # low-frequency end, not at 50%. Try a monotone, weaker tournament bonus.
    s=frontier(s,1,0,56)
    m="                    value -= 1 * q * (24 - q);"
    f={"dim":"value += q * q;","light":"value += 12 * q;",
       "stubborn":"value -= 15 * q;","unseen":"value -= q < 5 ? 270 : 0;"}[mode]
    s=replace(s,m,"                    "+f)
    return replace(s,"// The middle of the occupancy range has the largest p*(1-p).",
                   "// Use the last sampling period as an extra seam ranking signal.")
def feedback(s,mode):
    # Estimate, for a random live edge in the time window, the probability
    # that a second sampled route does not contain the same directed edge.
    s=after(s,"        int short_n = 0;","\n        double attraction = .40;")
    s=replace(s,"temp * (0.4) / 24.","temp * attraction / 24.")
    s=after(s,"                        double r = 24. / short_n;","\n                        double sum_sq = 0.;")
    s=after(s,"                                int level = int(r * count + .5);",
            "\n                                sum_sq += double(count) * count;")
    coefficient="1.40" if mode=="elastic" else "-1.40"
    return replace(s,"                        short_n = 0;",'''                        // Compare recent turnover to the cooling curve.
                        double turnover = 1. - sum_sq / ((N - 1.) * short_n * short_n);
                        double expected = .069 + .62 * std::pow(1. - prog, 1.45);
                        attraction = std::clamp(.4 + (@C@) * (turnover - expected), .20, .63);
                        short_n = 0;'''.replace("@C@",coefficient))
def apply(s,part):
    if part in ("dim","light","stubborn","unseen"):return select_seam(s,part)
    if part in ("elastic","inverse"):return feedback(s,part)
    if part in ("short","long","over","progress","cool"):return macro(s,part)
    if part in ("reserve","half","further"):return reserve(s,part)
    if part in ("plain","positive"):return profit(s,part)
    if part in ("bopen","bstrict","bwide","bheat"):return limit_fork(s,part)
    if part in ("firm","fluid","softplan","distinct","resample","tailrank","barrier"):return explore(s,part)
    if part in ("gatebest","gatetrue"):return guarded(s,part=="gatetrue")
    if part in ("alternate","two","goodroot","fullroot","expand"):return root2(s,part)
    if part in ("retryexit","bestexit"):return exits(s,part)
    if part in ("feasible","net","turn","guide","bond"):return target_rank(s,part)
    if part in ("late","smooth","deep","sqrt","macro","tail","single"):return macro(s,part)
    if part in ("fork","strict"):return fork(s,part=="strict")
    if part in ("record","honest","coldexit"):return archive(s,part)
    if part in ("broad","hops"):return offset(s,part)
    if part=="elite":return history(s)
    if part=="ema":return history(s,False,False,False)
    if part=="anti":return repel(s)
    if part=="front":return frontier(s)
    if part=="var":return frontier(s,8,0,24)
    if part=="active":return frontier(s,5,65,8)
    if part=="plastic":return frontier(s,15,0,24)
    raise ValueError(part)
