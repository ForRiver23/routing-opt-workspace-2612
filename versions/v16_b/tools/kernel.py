"""Op 2 calculation-only alternatives. The fixed-clock test rejects trajectory changes."""
from make import replace,after,section

def filtered(s,prepartition=False):
    # The original transitive reduction also contains many precedence arcs
    # introduced *by* disjoint release/deadline windows. They are redundant
    # for complete moves checked against those windows.
    m="    int32_t red_in_beg[MAXN + 1]{}, red_out_beg[MAXN + 1]{};"
    if prepartition:
        storage='''
    int32_t scan_in_end[MAXN + 1]{}, scan_out_end[MAXN + 1]{};'''
        build='''
        for (int u = 1; u <= N; ++u) {
            scan_in_end[u] = int(std::partition(red_in_csr + red_in_beg[u], red_in_csr + red_in_beg[u + 1],
                                                [&](int x) { return r[x] > l[u]; }) - red_in_csr);
            scan_out_end[u] = int(std::partition(red_out_csr + red_out_beg[u], red_out_csr + red_out_beg[u + 1],
                                                 [&](int x) { return r[u] > l[x]; }) - red_out_csr);
        }
'''
    else:
        storage='''
    // Op 2 verifies every moved position. Disjoint windows already enforce
    // u before v when r[u] <= l[v], since two agents cannot share a slot.
    int16_t scan_in_csr[MAXN * MAXN]{}, scan_out_csr[MAXN * MAXN]{};
    int32_t scan_in_beg[MAXN + 1]{}, scan_out_beg[MAXN + 1]{};'''
        build='''
        int ni = 0, no = 0;
        for (int u = 1; u <= N; ++u) {
            scan_in_beg[u] = ni;
            scan_out_beg[u] = no;
            for (int i = red_in_beg[u]; i < red_in_beg[u + 1]; ++i) {
                int v = red_in_csr[i];
                if (r[v] > l[u]) scan_in_csr[ni++] = static_cast<int16_t>(v);
            }
            for (int i = red_out_beg[u]; i < red_out_beg[u + 1]; ++i) {
                int v = red_out_csr[i];
                if (r[u] > l[v]) scan_out_csr[no++] = static_cast<int16_t>(v);
            }
        }
        scan_in_beg[N + 1] = ni;
        scan_out_beg[N + 1] = no;
'''
    s=after(s,m,storage)
    m="        locked_cnt = 0;\n        int64_t comp_pairs = 0;"
    s=replace(s,m,build+"\n"+m)
    i=s.index("                // Op 2 (")
    j=s.index("                // Op 3 (",i)
    q=s[i:j]
    if prepartition:
        for dir in ("in","out"):
            for v in ("x","y","v"):
                q=q.replace(f"red_{dir}_beg[{v} + 1]",f"scan_{dir}_end[{v}]")
    else:q=q.replace("red_in_","scan_in_").replace("red_out_","scan_out_")
    return s[:i]+q+s[j:]
def gate(s):
    # Start of the forward short block is already known. If it has an
    # incident edge crossing the central strip the whole direction is blocked.
    mark="                            if (!(right | left)) continue;"
    q='''                            if (right) {
                                int v = st.pi[pv];
                                for (int e = red_in_beg[v]; e < red_in_beg[v + 1]; ++e)
                                    if (st.pos[red_in_csr[e]] > cu) { right = 0; break; }
                            }
                            if (left) {
                                int u = st.pi[cu];
                                for (int e = red_out_beg[u]; e < red_out_beg[u + 1]; ++e)
                                    if (st.pos[red_out_csr[e]] < pv) { left = 0; break; }
                            }
'''
    if "scan_in_csr" in s:q=q.replace("red_","scan_")
    s=replace(s,mark,q+mark)
    s=replace(s,"                            for (int b = pv; b < pv + right; ++b) {",
              "                            if (right) consider(cu + 1, gap, pv);\n                            for (int b = pv + 1; b < pv + right; ++b) {")
    s=replace(s,"                            for (int a = cu; a > cu - left; --a) {",
              "                            if (left) consider(cu, 1, pv - 1);\n                            for (int a = cu - 1; a > cu - left; --a) {")
    return s
def rank_skip(s):
    # With no plan there is no extension, so the saved terminal is enough.
    s=replace(s,"if (!depth && (tr >= csz2 || step.len)) break;","if (!depth && (tr >= csz2 || (plan ? step.len : take))) break;")
    s=replace(s,"                        double key = dF;\n","                        if (!depth && !plan) return;\n                        double key = dF;\n")
    return s
def branchless(s):
    # In the overwhelmingly common non-budget-crossing case there is no penalty.
    # Restrict the test to cases whose exact initial and final costs are feasible.
    s=after(s,"                double high = -1e30;","\n                const double entry_pen = calc_pen(initial_cost);")
    s=replace(s,"(calc_pen(nc) - calc_pen(initial_cost))","(calc_pen(nc) - entry_pen)",2)
    s=replace(s,"                    const bool predict = plan && depth + 1 < depth_limit;",
              "                    const bool predict = plan && depth + 1 < depth_limit;\n                    const int64_t max_change = (predict ? interim : allowed) - st.cost;")
    s=replace(s,"                        if (nc > interim || (!predict && nc > allowed)) return;\n","")
    s=replace(s,"                            int u = st.pi[p], v = st.pi[q], z = st.pi[end];",
              "                            if (dC > max_change) return;\n                            int u = st.pi[p], v = st.pi[q], z = st.pi[end];")
    s=replace(s,"                            int u = st.pi[p], v = st.pi[q], w = st.pi[r], z = st.pi[t];",
              "                            if (dC > max_change) return;\n                            int u = st.pi[p], v = st.pi[q], w = st.pi[r], z = st.pi[t];")
    s=replace(s,"if (!(gc + dG || ec + dE || cc + dC) || !(prev.g + dG || prev.e + dE || prev.c + dC))",
              "if ((cc == -dC && gc == -dG && ec == -dE) ||\n                                (prev.c == -dC && prev.g == -dG && prev.e == -dE))")
    return s
def mask(s):
    # If a forward target caused the same local rotation to be enumerated
    # earlier in the same scan, it cannot strictly improve either maximum.
    s=after(s,"                    uint64_t tried = 0;","\n                    unsigned seen_left = 0, seen_right = 0;")
    s=after(s,"                        if (pv == cu + 1) continue;",'''
                        if (depth && pv > cu + 1 && pv - cu <= 8)
                            (use_out ? seen_right : seen_left) |= 1U << (pv - cu - 1);''')
    m="                            for (int a = c; a >= lo; --a) {"
    s=replace(s,m,"                            if ((seen_right >> (b - c)) & 1) continue;\n"+m)
    m="                                consider(a, c + 1 - a, b);"
    return replace(s,m,"                                if ((seen_left >> (c - a + 1)) & 1) continue;\n"+m)
def windows(s,shorts):
    typ="int16_t" if shorts else "int"
    s=after(s,"        Bit512 tight_L, tight_R;",'''
        // Indexed by position. Every move and its inverse refresh the same
        // entries as the original tight-window bitsets.
        alignas(64) '''+typ+''' left_room[MAXN]{}, right_room[MAXN]{};''')
    m="    FAST_TARGET inline void sync_span("
    s=replace(s,m,'''    inline void window_room(State& st, int p, int u) const {
        st.left_room[p] = p - l[u];
        st.right_room[p] = r[u] - p;
    }

'''+m)
    for node,slot in (("u","k"),("x","p")):
        m=f"            if (l[{node}] == {slot}) st.tight_L.set({slot});"
        s=replace(s,m,f"            window_room(st, {slot}, {node});\n"+m)
    for first,second in [("a","b"),("k","k + 1")]:
        m=f"        st.tight_L.assign_bit({first}, l[v] == {first});"
        s=replace(s,m,f"        window_room(st, {first}, v);\n        window_room(st, {second}, u);\n"+m)
    i=s.index("                // Op 2 (")
    j=s.index("                // Op 3 (",i)
    q=s[i:j]
    q=replace(q,"b > r[st.pi[a]] || a < l[st.pi[b]]","b - a > st.right_room[a] || b - a > st.left_room[b]",2)
    q=replace(q,"l[st.pi[pv]] > cu + 1 && r[st.pi[cu]] < pv - 1","st.left_room[pv] < pv - cu - 1 && st.right_room[cu] < pv - cu - 1",2)
    q=replace(q,"(l[st.pi[pv]] <= cu + 1)","(st.left_room[pv] >= gap)")
    q=replace(q,"(r[st.pi[cu]] >= pv - 1)","(st.right_room[cu] >= gap)")
    q=replace(q,'''                            for (int p = cu + 1; p < pv; ++p) {
                                int x = st.pi[p];
                                right = std::min(right, r[x] - p);
                                left = std::min(left, p - l[x]);
                            }''',f'''                            {typ} min_left = left, min_right = right;
                            for (int p = cu + 1; p < pv; ++p) {{
                                min_left = std::min(min_left, st.left_room[p]);
                                min_right = std::min(min_right, st.right_room[p]);
                            }}
                            left = min_left;
                            right = min_right;''')
    for a,b in [("l[x] > b - gap","st.left_room[b] < gap"),("r[x] < a + gap","st.right_room[a] < gap"),
                ("pv + cu - r[st.pi[pv]]","cu - st.right_room[pv]"),("pv + cu - 1 - l[st.pi[cu]]","pv - 1 + st.left_room[cu]"),
                ("p - l[st.pi[p]]","st.left_room[p]"),("b + cu - r[x]","cu - st.right_room[b]"),
                ("c + 1 + l[v] - b","c + 1 - st.left_room[b]"),("r[st.pi[a]] < a + b - c","st.right_room[a] < b - c")]:
        q=replace(q,a,b)
    q=q.replace("std::min(slack[p + 1], st.left_room[p])","std::min<int>(slack[p + 1], st.left_room[p])")
    return s[:i]+q+s[j:]

def weak(s,form):
    # Only the high 20 bits of the signed edge word are used. The 12 trailing
    # bits here encode draw order and position, in that order, to preserve ties.
    m="        auto pick_weak_cut = [&]() -> int {"
    end=s.index("\n        };",s.index(m))
    if form=="tourney":
        body='''
            int first = rng.randint(1, N - 1);
            if ((rng.next_u32() & 7) == 0) return first;
            // Use the first sample to break exact ties, including duplicate cuts.
            auto sample = [&](int c, unsigned i) {
                uint64_t word = edge(st.pi[c], st.pi[c + 1]) ^ (1ull << 63);
                return (uint32_t(word >> 44) << 12) | (i << 9) | unsigned(c);
            };
            uint32_t key = sample(first, 0);
            #pragma GCC unroll 5
            for (unsigned i = 1; i < 6; ++i) key = std::min(key, sample(rng.randint(1, N - 1), i));
            return int(key & 511);'''
        return s[:s.index(m)]+m+body+s[end:]
    for x in ("c1","ck"):
        s=replace(s,f"utility(st.pi[{x}], st.pi[{x} + 1])",f"int(int64_t(edge(st.pi[{x}], st.pi[{x} + 1])) >> 44)")
    s=replace(s,"double we = int(int64_t(edge(","int we = int(int64_t(edge(")
    s=replace(s,"double ek = int(int64_t(edge(","int ek = int(int64_t(edge(")
    return replace(s,"            for (int tr = 0; tr < 5; ++tr) {\n                int ck",
                   "            #pragma GCC unroll 5\n            for (int tr = 0; tr < 5; ++tr) {\n                int ck")
def rank_int(s):
    # 0.6 / 2^21 and 0.00004 are in the exact ratio 1875:262144.
    # 1875 and 262144 are coprime, so no distinct ranks can introduce a tie.
    a=s.index("                            auto rank = [&](int z) {")
    b=s.index("                        uint64_t bit = 1ull",a)
    q=s[a:b].replace("return -1e6;","return -1100000000;")
    m="                                double score = -0.6 * (use_out ? utility(a, y) : utility(x, b)) - 4e-05 * z;"
    q=replace(q,m,'''                                // Scale the two rank weights by 6553600000.
                                // Distinct ranks < 32 cannot tie since gcd(1875, 262144) = 1.
                                int quote = int(int64_t(use_out ? edge(a, y) : edge(x, b)) >> 44);
                                int score = -1875 * quote - 262144 * z;''')
    q=q.replace("double top = rank(idx)","int top = rank(idx)").replace("double value = rank(z)","int value = rank(z)")
    return s[:a]+q+s[b:]
def specialize(s,form):
    # One code path dedicated to the 2/3 of roots that never extend.
    # The second version specializes on the actual depth instead.
    a=s.index("                for (int depth = 0; depth < depth_limit; ++depth) {")
    b=s.index("                // Charge nominal cuts",a)
    q=s[a:b]
    if form=="split":
        q=replace(q,"for (int depth = 0; depth < depth_limit; ++depth) {",
                  "for (int depth = 0; depth < (plan ? depth_limit : 1); ++depth) {")
        q=replace(q,"if (!depth && (tr >= csz2 || step.len)) break;",
                  "if (!depth && (tr >= csz2 || (plan ? step.len : take))) break;")
        q=replace(q,"                        double key = dF;\n","                        if (!plan) return;\n                        double key = dF;\n")
        q=replace(q,"                    if (depth > 0) {\n                        int u = st.pi[c], v = st.pi[c + 1];",
                  "                    if (!plan) break;\n                    if (depth > 0) {\n                        int u = st.pi[c], v = st.pi[c + 1];")
        s=replace(s,"                bool plan = ((rng.next_u32() & 255) < 85U);",
                  "                bool plan = ((rng.next_u32() & 255) < 85U);")
        q="                auto chain = [&]<bool plan>() __attribute__((always_inline)) {\n"+q+'''                };
                if (plan) chain.template operator()<true>();
                else chain.template operator()<false>();
'''
    else:
        c=q.index("                    // Save the best actual termination")
        d=q.index("                    // Compare the observed repair")
        xy=q[c:d]
        xy=replace(xy,"if (!use_out && cand_in_sz[w_right] == 0) break;","if (!use_out && cand_in_sz[w_right] == 0) return false;")
        insert='''                    auto scan = [&]<bool at_root>() __attribute__((always_inline)) {
                    int depth = at_root ? 0 : performed;
'''+xy+'''                    return true;
                    };
                    if (!(depth ? scan.template operator()<false>() : scan.template operator()<true>())) break;
'''
        q=q[:c]+insert+q[d:]
    return s[:a]+q+s[b:]
def tight(s):
    # Combine two checks into a single exact absolute-value comparison.
    s=replace(s,"if (x > -0.02 && x < 0.02) d_ln = x","if (std::abs(x) < .02) d_ln = x")
    s=after(s,"                double high = -1e30;","\n                double start_penalty = calc_pen(initial_cost);")
    s=replace(s,"(calc_pen(nc) - calc_pen(initial_cost))","(calc_pen(nc) - start_penalty)",2)
    s=replace(s,"if (!(gc + dG || ec + dE || cc + dC) || !(prev.g + dG || prev.e + dE || prev.c + dC))",
              "if ((cc == -dC && gc == -dG && ec == -dE) ||\n                                (prev.c == -dC && prev.g == -dG && prev.e == -dE))")
    return s

def extend_csr(s,mode):
    # Keep the full reduced DAG in each adjacency list for construction.
    # Move feasibility is the only consumer of the shorter prefix.
    part=mode!="whole"
    s=filtered(s,part)
    if part:
        m="        for (int u = 1; u <= N; ++u) {\n            scan_in_end[u] = int(std::partition"
        s=replace(s,m,'''        // Retain the full DAG for seeding and verification. The prefix
        // used to validate moves only needs arcs whose windows can cross:
        // r[u] <= l[v] implies u precedes v in every window-feasible order.
'''+m)
        if mode=="strictpart":
            s=replace(s,"return r[x] > l[u];","return r[x] >= l[u];")
            s=replace(s,"return r[u] > l[x];","return r[u] >= l[x];")
            s=replace(s,"r[u] <= l[v] implies u precedes v","r[u] < l[v] implies u precedes v")
    m="    FAST_TARGET inline bool can_move_right_to("
    i=s.index(m)
    q=s[i:]
    if part:
        for direction in ("in","out"):
            for v in ("x","y","v","u"):
                q=q.replace(f"red_{direction}_beg[{v} + 1]",f"scan_{direction}_end[{v}]")
    else:q=q.replace("red_in_","scan_in_").replace("red_out_","scan_out_")
    return s[:i]+q

def live_edges(s,lazy):
    # Subtraction only uses the 44 low bits of a packed edge. Quotes can
    # change mid-chain, but frequency changes only at a sampling boundary.
    if lazy:
        s=after(s,"        int short_n = 0;",'''
        alignas(64) uint64_t old_edge[MAXN]{};
        auto removed = [&](int u, int v) {
            uint64_t& word = old_edge[u];
            if (int(word >> 44) != v) word = (edge(u, v) & ((1ull << 44) - 1)) | (uint64_t(v) << 44);
            return word;
        };''')
        s=after(s,"                        short_n = 0;","\n                        std::fill_n(old_edge, N + 1, 0);")
    else:
        s=after(s,"        Bit512 tight_L, tight_R;",'''
        // Outgoing edges during SA. Only the gain, risk and heat fields
        // participate in a removal. The quote is always read directly.
        alignas(64) uint64_t outgoing[MAXN]{};''')
        m="    FAST_TARGET inline void apply_adj_swap(State& st, int k) {"
        s=replace(s,m,'''    inline void renew(State& st, int p) const {
        int u = st.pi[p];
        st.outgoing[u] = edge(u, st.pi[p + 1]);
    }
    inline void renew_route(State& st) const {
        for (int p = 0; p <= N; ++p) renew(st, p);
    }

'''+m)
        for method,mark,indices in (
           ("apply_adj_swap","st.tight_R.assign_bit(k + 1, r[u] == k + 1);","k - 1, k, k + 1"),
           ("apply_pair_swap","st.tight_R.assign_bit(b, r[u] == b);","a - 1, a, b - 1, b"),
           ("apply_right_shift","sync_span(st, a, b);","a - 1, b - L, b"),
           ("apply_left_shift","sync_span(st, b, a + L - 1);","b - 1, b + L - 1, a + L - 1"),
           ("apply_equal_block_swap","sync_span(st, b, b + L - 1);","a - 1, a + L - 1, b - 1, b + L - 1"),
           ("flip_apply","sync_span(st, a, b);","")
        ):
            a=s.index("inline void "+method+"(")
            b=s.index("\n    }\n",a)
            checks="for (int p : {"+indices+"}) renew(st, p);" if indices else "for (int p = a - 1; p <= b; ++p) renew(st, p);"
            s=s[:a]+after(s[a:b],mark,"\n        "+checks)+s[b:]
        a=s.index("    HOT_NOINL void run_sa")
        b=s.index("\n    }\n",a)
        q=after(s[a:b],"        if (N <= 1) return;","\n        renew_route(st);")
        for sz in (24,20):
            k="\n"+" "*sz+"st = best_feas;"
            q=after(q,k,"\n"+" "*sz+"renew_route(st);")
        q=after(q,"                        short_n = 0;","\n                        renew_route(st);")
        s=s[:a]+q+s[b:]
    a=s.index("                    auto consider = [&](int a, int len, int b)")
    b=s.index("                        int64_t dG = gain_change(sum)",a)
    q=s[a:b]
    for x,y in (("u","x"),("v","y"),("z","h"),("w","h"),("z","l0")):
        repl="removed("+x+", "+y+")" if lazy else "st.outgoing["+x+"]"
        q=q.replace(f"- edge({x}, {y})","- "+repl)
    return s[:a]+q+s[b:]

def sparse(s):
    marker="    HOT_NOINL void run_sa(State& st, double end_sec, double t_start, double t_end, bool allow_oscillation) {"
    s=replace(s,marker,'''    template<bool any_arc>
    HOT_NOINL void run_sa_body(State& st, double end_sec, double t_start, double t_end, bool allow_oscillation) {''')
    a=s.index("    HOT_NOINL void run_sa_body(")
    b=s.index("\n    }\n",a)+len("\n    }\n")
    q=s[a:b]
    import re
    q,n=re.subn(r"; ([je]) < scan_(in|out)_(beg|end)\[",r"; any_arc && \1 < scan_\2_\3[",q)
    assert n==9,n
    gate='''        bool active = false;
        for (int v = 1; v <= N; ++v) active |= scan_in_end[v] != red_in_beg[v];''' if "scan_in_end" in s else "        bool active = scan_in_beg[N + 1] > 0;"
    gate="\n"+marker+"\n"+gate+'''
        if (active) run_sa_body<true>(st, end_sec, t_start, t_end, allow_oscillation);
        else run_sa_body<false>(st, end_sec, t_start, t_end, allow_oscillation);
    }
'''
    return s[:a]+q+gate+s[b:]
def local_ranges(s,mode):
    # The Hasse diagram of an N-node poset is triangle-free and has at most
    # floor(N*N/4) <= 62500 cover edges. No smaller empirical bound is assumed.
    assert "scan_in_end" in s
    co="uint16_t" if mode!="bounds32" else "int"
    m="    int32_t scan_in_end[MAXN + 1]{}, scan_out_end[MAXN + 1]{};"
    declaration='''
    // A cover graph is triangle-free, so has at most floor(N*N/4) <= 62500 edges.
    struct Slice { @CO@ ib, ie, ob, oe;@EXTRA@ };
    alignas(64) Slice slices[MAXN]{};'''.replace("@CO@",co)
    declaration=declaration.replace("@EXTRA@"," int lb, rb;" if mode=="node" else "")
    s=after(s,m,declaration)
    m="                                                 [&](int x) { return r[u] > l[x]; }) - red_out_csr);"
    body=['red_in_beg[u]','scan_in_end[u]','red_out_beg[u]','scan_out_end[u]']
    if co!="int":body=[co+"("+v+")"for v in body]
    if mode=="node":body+=["l[u]","r[u]"]
    s=after(s,m,"\n            slices[u] = {"+", ".join(body[:2])+",\n                         "+", ".join(body[2:])+"};")
    a=s.index("    FAST_TARGET inline bool can_move_right_to(")
    q=s[a:]
    import re
    for key,slot in (("red_in_beg","ib"),("scan_in_end","ie"),("red_out_beg","ob"),("scan_out_end","oe")):
        q=re.sub(r"\b"+key+r"\[([uvxy])\]",r"slices[\1]."+slot,q)
    if mode=="node":
        b=q.index("                // Op 2 (")
        c=q.index("                // Op 3 (",b)
        body=q[b:c]
        for ch,slot in (("l","lb"),("r","rb")):
            body=re.sub(r"\b"+ch+r"\[(st\.pi\[[^\]]+\]|[uvxy])\]",r"slices[\1]."+slot,body)
        q=q[:b]+body+q[c:]
    return s[:a]+q
def product_rank(s):
    # Power-of-two scaling is exact for every representable quote.
    s=replace(s,'''                            double debt = d1 / 2097152., debt2 = d2 / 2097152.;
                            key -= debt * 0.8 + debt2 * 0.24;''',
             '''                            key -= d1 * (0.8 / 2097152.) + d2 * (0.24 / 2097152.);''')
    s=replace(s,"if (predict && dF < 0 && dF > -0.005) {","if (predict && best_key < 10. && dF < 0 && dF > -0.005) {")
    return s

def tail_lists(s):
    # The complete reduced graph is stored first. A DAG has at most
    # N*(N-1)/2 arcs, so another copy fits without increasing the CSR arrays.
    s=extend_csr(s,"whole")
    s=replace(s,'''    // Op 2 verifies every moved position. Disjoint windows already enforce
    // u before v when r[u] <= l[v], since two agents cannot share a slot.
    int16_t scan_in_csr[MAXN * MAXN]{}, scan_out_csr[MAXN * MAXN]{};
''','''    // The compact lists for move checks follow the complete lists in
    // the same CSR buffers. Keep the original neighbor order for seeding.
''')
    m="        int ni = 0, no = 0;"
    s=replace(s,"\n\n\n"+m,'''

        // An acyclic graph has at most N*(N-1)/2 arcs. Both copies fit.
        // Windows imply u before v if r[u] <= l[v], including equality
        // since distinct agents cannot occupy the same position.
        int ni = red_in_beg[N + 1], no = red_out_beg[N + 1];''')
    return s.replace("scan_in_csr","red_in_csr").replace("scan_out_csr","red_out_csr")
def apply(s,k):
    if k=="tailcsr":return tail_lists(s)
    if k=="sparse":return sparse(s)
    if k in ("bounds16","bounds32","node"):return local_ranges(s,k)
    if k=="product":return product_rank(s)
    if k in ("live","lazy"):return live_edges(s,k=="lazy")
    if k in ("whole","partall","strictpart"):return extend_csr(s,k)
    if k in ("tourney","pickint"):return weak(s,k)
    if k=="rankint":return rank_int(s)
    if k in ("split","rootloop"):return specialize(s,k)
    if k=="tight":return tight(s)
    if k in ("wide","window"):return windows(s,k=="window")
    if k=="filter":return filtered(s)
    if k=="partition":return filtered(s,True)
    if k=="gate":return gate(s)
    if k=="skip":return rank_skip(s)
    if k=="cost":return branchless(s)
    if k=="mask":return mask(s)
    raise ValueError(k)
