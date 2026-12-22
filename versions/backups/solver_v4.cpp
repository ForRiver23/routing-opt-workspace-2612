#if defined(__GNUC__) && !defined(__clang__)
#pragma GCC optimize("O3,unroll-loops")
#pragma GCC diagnostic ignored "-Wmisleading-indentation"
#endif

#include <algorithm>
#include <array>
#include <bit>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <limits>
#include <numeric>
#include <utility>
#include <vector>

namespace {

constexpr int MAXN = 512;
constexpr double HARD_DEADLINE_SEC = 4.55;

struct Timer {
    std::chrono::steady_clock::time_point t0;
    Timer() : t0(std::chrono::steady_clock::now()) {}
    inline double elapsed() const {
        return std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();
    }
};

struct XorShift64 {
    uint64_t s;
    explicit XorShift64(uint64_t seed = 0x9e3779b97f4a7c15ULL) : s(seed ? seed : 1ULL) {}
    inline uint64_t next_u64() {
        uint64_t x = s;
        x ^= x << 13;
        x ^= x >> 7;
        x ^= x << 17;
        s = x;
        return x;
    }
    inline uint32_t next_u32() { return static_cast<uint32_t>(next_u64() >> 32); }
    inline int randint(int lo, int hi) {
        return lo + static_cast<int>(next_u32() % static_cast<uint32_t>(hi - lo + 1));
    }
    inline double next_double() {
        return static_cast<double>(next_u64() >> 11) * (1.0 / 9007199254740992.0);
    }
};

struct alignas(64) Bit512 {
    uint64_t w[8]{};

    inline void clear() { std::memset(w, 0, sizeof(w)); }
    inline void set(int idx) { w[idx >> 6] |= (1ULL << (idx & 63)); }
    inline void reset(int idx) { w[idx >> 6] &= ~(1ULL << (idx & 63)); }
    inline bool test(int idx) const { return (w[idx >> 6] >> (idx & 63)) & 1ULL; }

    inline void operator|=(const Bit512& o) {
        for (int i = 0; i < 8; ++i) w[i] |= o.w[i];
    }
    inline bool intersects(const Bit512& o) const {
        uint64_t acc = 0;
        for (int i = 0; i < 8; ++i) acc |= (w[i] & o.w[i]);
        return acc != 0;
    }
    inline int count() const {
        int c = 0;
        for (int i = 0; i < 8; ++i) c += std::popcount(w[i]);
        return c;
    }
};

struct FastScanner {
    static constexpr size_t BUFSZ = 1 << 16;
    char buf[BUFSZ];
    size_t idx = 0, len = 0;

    inline char next_char() {
        if (idx >= len) {
            len = std::fread(buf, 1, BUFSZ, stdin);
            idx = 0;
            if (len == 0) return 0;
        }
        return buf[idx++];
    }

    inline int64_t read_i64() {
        char c = next_char();
        while (c != 0 && static_cast<unsigned char>(c) <= ' ') c = next_char();
        int64_t v = 0;
        while (c >= '0' && c <= '9') {
            v = v * 10 + (c - '0');
            c = next_char();
        }
        return v;
    }

    inline int32_t read_milli() {
        char c = next_char();
        while (c != 0 && static_cast<unsigned char>(c) <= ' ') c = next_char();
        int32_t whole = 0;
        while (c >= '0' && c <= '9') {
            whole = whole * 10 + (c - '0');
            c = next_char();
        }
        int32_t frac = 0;
        int digits = 0;
        if (c == '.') {
            c = next_char();
            while (c >= '0' && c <= '9') {
                if (digits < 3) {
                    frac = frac * 10 + (c - '0');
                    ++digits;
                }
                c = next_char();
            }
        }
        while (digits < 3) {
            frac *= 10;
            ++digits;
        }
        return whole * 1000 + frac;
    }
};

struct Dinic {
    struct Edge {
        int to, rev;
        double cap;
    };
    int n = 0;
    std::vector<std::vector<Edge>> g;
    std::vector<int> level, ptr;

    void init(int nodes) {
        n = nodes;
        g.assign(n, {});
    }
    void add_edge(int u, int v, double cap) {
        g[u].push_back({v, static_cast<int>(g[v].size()), cap});
        g[v].push_back({u, static_cast<int>(g[u].size()) - 1, 0.0});
    }
    bool bfs(int s, int t) {
        level.assign(n, -1);
        std::vector<int> q;
        q.reserve(n);
        level[s] = 0;
        q.push_back(s);
        for (size_t qi = 0; qi < q.size(); ++qi) {
            int u = q[qi];
            for (const auto& e : g[u]) {
                if (e.cap > 1e-9 && level[e.to] == -1) {
                    level[e.to] = level[u] + 1;
                    q.push_back(e.to);
                }
            }
        }
        return level[t] != -1;
    }
    double dfs(int u, int t, double pushed) {
        if (pushed <= 1e-9 || u == t) return pushed;
        for (int& cid = ptr[u]; cid < static_cast<int>(g[u].size()); ++cid) {
            auto& e = g[u][cid];
            if (e.cap <= 1e-9 || level[e.to] != level[u] + 1) continue;
            double tr = dfs(e.to, t, std::min(pushed, e.cap));
            if (tr <= 1e-9) continue;
            e.cap -= tr;
            g[e.to][e.rev].cap += tr;
            return tr;
        }
        return 0.0;
    }
    double max_flow(int s, int t) {
        double flow = 0.0;
        while (bfs(s, t)) {
            ptr.assign(n, 0);
            while (double pushed = dfs(s, t, 1e30)) {
                flow += pushed;
            }
        }
        return flow;
    }
};

struct Solver {
    Timer timer;
    XorShift64 rng{202612182291ULL};

    int N = 0, M_orig = 0;
    int64_t L0 = 0, B = 0;
    int64_t C0 = 0, B_var = 0, C_lb_global = 0;
    int64_t Q_milli_sum = 0;
    double Q_real = 0.0, U_real = 0.0, inv_B = 0.0;

    int32_t Q_m[MAXN]{};
    int64_t O[MAXN]{};
    int64_t pin[MAXN]{};
    int64_t pout[MAXN]{};
    int l_orig[MAXN]{}, r_orig[MAXN]{};
    int l[MAXN]{}, r[MAXN]{};
    std::vector<std::pair<int, int>> edges_orig;

    alignas(64) int32_t S_m[MAXN * MAXN]{};
    alignas(64) int16_t R_m[MAXN * MAXN]{};

    Bit512 desc[MAXN], anc[MAXN], can_adj[MAXN];
    std::vector<int> red_in[MAXN], red_out[MAXN];
    std::vector<int> topo_order;
    int topo_rank[MAXN]{};
    double sidney_rank[MAXN]{};
    double wspt_ratio[MAXN]{};

    bool tight_budget_regime = false;
    bool high_lock_regime = false;
    double lock_ratio = 0.0;

    static constexpr int KCAND = 36;
    int cand_out[MAXN][KCAND]{};
    int cand_out_sz[MAXN]{};
    int cand_in[MAXN][KCAND]{};
    int cand_in_sz[MAXN]{};

    double neg_log_u[65536]{};
    uint32_t log_u_idx = 0;

    // Static workspace for O(N^2) Two-Chain Interleaving Exact DP (max 502 * 502 = 252004 cells)
    static constexpr int MAX_TC_CELLS = 504 * 504;
    double tc_sc[2][MAX_TC_CELLS];
    uint8_t tc_from[2][MAX_TC_CELLS];

    struct State {
        int pi[MAXN]{};
        int pos[MAXN]{};
        int64_t prefO[MAXN]{};
        int64_t prefP[MAXN]{};
        int64_t cost = 0;
        int64_t G_m = 0;
        int64_t E_m = 0;
        bool valid = false;
    };

    State best_feas;
    State backup_feas;

    inline int32_t getS(int u, int v) const { return S_m[(u << 9) | v]; }
    inline int16_t getR(int u, int v) const { return R_m[(u << 9) | v]; }

    inline double exact_log_obj(int64_t G_m, int64_t E_m, int64_t cost) const {
        double q_term = (U_real > 0.0) ? std::log(static_cast<double>(Q_milli_sum + G_m)) : 0.0;
        return q_term - static_cast<double>(cost) * inv_B - 0.000002 * static_cast<double>(E_m);
    }

    void init_tables() {
        for (int i = 0; i < 65536; ++i) {
            double u = (static_cast<double>(i) + 0.5) / 65536.0;
            neg_log_u[i] = std::log(u);
        }
        for (int i = 65535; i > 0; --i) {
            int j = rng.randint(0, i);
            std::swap(neg_log_u[i], neg_log_u[j]);
        }
    }

    void read_input() {
        FastScanner sc;
        N = static_cast<int>(sc.read_i64());
        L0 = sc.read_i64();
        B = sc.read_i64();

        C0 = 0;
        Q_milli_sum = 0;
        for (int i = 1; i <= N; ++i) {
            Q_m[i] = sc.read_milli();
            O[i] = sc.read_i64();
            pin[i] = sc.read_i64();
            pout[i] = sc.read_i64();
            Q_milli_sum += Q_m[i];
            C0 += L0 * pin[i] + O[i] * pout[i];
            wspt_ratio[i] = static_cast<double>(O[i]) / static_cast<double>(pin[i]);
        }
        B_var = B - C0;
        Q_real = static_cast<double>(Q_milli_sum) * 0.001;
        U_real = Q_real + 100.0 * (N - 1);
        inv_B = 1.0 / static_cast<double>(B);

        for (int i = 1; i <= N; ++i) {
            int base = i << 9;
            for (int j = 1; j <= N; ++j) S_m[base | j] = sc.read_milli();
        }
        for (int i = 1; i <= N; ++i) {
            int base = i << 9;
            for (int j = 1; j <= N; ++j) R_m[base | j] = static_cast<int16_t>(sc.read_milli());
        }

        M_orig = static_cast<int>(sc.read_i64());
        edges_orig.resize(M_orig);
        for (int e = 0; e < M_orig; ++e) {
            int u = static_cast<int>(sc.read_i64());
            int v = static_cast<int>(sc.read_i64());
            edges_orig[e] = {u, v};
            desc[u].set(v);
        }

        for (int i = 1; i <= N; ++i) {
            l_orig[i] = l[i] = static_cast<int>(sc.read_i64());
            r_orig[i] = r[i] = static_cast<int>(sc.read_i64());
        }
    }

    void recompute_closure_and_topo() {
        int indeg[MAXN]{};
        for (int u = 1; u <= N; ++u) {
            for (int w = 0; w < 8; ++w) {
                uint64_t mask = desc[u].w[w];
                while (mask) {
                    int bit = std::countr_zero(mask);
                    int v = (w << 6) + bit;
                    if (v >= 1 && v <= N) ++indeg[v];
                    mask &= mask - 1;
                }
            }
        }
        topo_order.clear();
        topo_order.reserve(N);
        for (int i = 1; i <= N; ++i) {
            if (indeg[i] == 0) topo_order.push_back(i);
        }
        for (size_t qi = 0; qi < topo_order.size(); ++qi) {
            int u = topo_order[qi];
            topo_rank[u] = static_cast<int>(qi);
            for (int w = 0; w < 8; ++w) {
                uint64_t mask = desc[u].w[w];
                while (mask) {
                    int bit = std::countr_zero(mask);
                    int v = (w << 6) + bit;
                    if (v >= 1 && v <= N) {
                        if (--indeg[v] == 0) topo_order.push_back(v);
                    }
                    mask &= mask - 1;
                }
            }
        }
        for (int idx = static_cast<int>(topo_order.size()) - 1; idx >= 0; --idx) {
            int u = topo_order[idx];
            for (int w = 0; w < 8; ++w) {
                uint64_t mask = desc[u].w[w];
                while (mask) {
                    int bit = std::countr_zero(mask);
                    int v = (w << 6) + bit;
                    if (v >= 1 && v <= N) desc[u] |= desc[v];
                    mask &= mask - 1;
                }
            }
        }
        for (int i = 1; i <= N; ++i) anc[i].clear();
        for (int u = 1; u <= N; ++u) {
            for (int w = 0; w < 8; ++w) {
                uint64_t mask = desc[u].w[w];
                while (mask) {
                    int bit = std::countr_zero(mask);
                    int v = (w << 6) + bit;
                    if (v >= 1 && v <= N) anc[v].set(u);
                    mask &= mask - 1;
                }
            }
        }
    }

    inline int64_t pair_min_cost(int u, int v) const {
        if (desc[u].test(v)) return O[u] * pin[v];
        if (desc[v].test(u)) return O[v] * pin[u];
        return std::min(O[u] * pin[v], O[v] * pin[u]);
    }

    inline int64_t pair_regret(int u, int v) const {
        // Non-negative regret d(u, v) when u precedes v
        return O[u] * pin[v] - pair_min_cost(u, v);
    }

    void tighten_constraints() {
        recompute_closure_and_topo();

        for (int iter = 0; iter < 12; ++iter) {
            bool changed = false;

            int cnt[MAXN];
            for (int u = 1; u <= N; ++u) {
                std::memset(cnt, 0, (N + 2) * sizeof(int));
                for (int w = 0; w < 8; ++w) {
                    uint64_t mask = anc[u].w[w];
                    while (mask) {
                        int bit = std::countr_zero(mask);
                        int a = (w << 6) + bit;
                        if (a >= 1 && a <= N) ++cnt[l[a]];
                        mask &= mask - 1;
                    }
                }
                int suf = 0, nl = l[u];
                for (int pos_a = N; pos_a >= 1; --pos_a) {
                    suf += cnt[pos_a];
                    if (suf > 0 && pos_a + suf > nl) nl = pos_a + suf;
                }
                if (nl > l[u] && nl <= r[u]) {
                    l[u] = nl;
                    changed = true;
                }

                std::memset(cnt, 0, (N + 2) * sizeof(int));
                for (int w = 0; w < 8; ++w) {
                    uint64_t mask = desc[u].w[w];
                    while (mask) {
                        int bit = std::countr_zero(mask);
                        int d = (w << 6) + bit;
                        if (d >= 1 && d <= N) ++cnt[r[d]];
                        mask &= mask - 1;
                    }
                }
                int pre = 0, nr = r[u];
                for (int pos_d = 1; pos_d <= N; ++pos_d) {
                    pre += cnt[pos_d];
                    if (pre > 0 && pos_d - pre < nr) nr = pos_d - pre;
                }
                if (nr < r[u] && nr >= l[u]) {
                    r[u] = nr;
                    changed = true;
                }
            }

            // Note GPT-6.3-Astra's sharper rule: r[u] <= l[v] CANNOT both share r[u]==l[v]?!
            // Wait: if r[u] == l[v], could pos(u) == r[u] == l[v] == pos(v)? NO, distinct positions!
            // Wait: if r[u] == l[v] == p, can v be at p and u at p-1? YES (u=p-1 <= r[u]=p, v=p >= l[v]=p),
            // which STILL gives pos(u) < pos(v)! Can v be <= p-1? NO (l[v]=p). Can u be >= p+1? NO (r[u]=p).
            // So r[u] <= l[v] ALWAYS implies pos(u) < pos(v)!!
            bool edge_added = false;
            for (int u = 1; u <= N; ++u) {
                for (int v = 1; v <= N; ++v) {
                    if (u != v && r[u] <= l[v] && !desc[u].test(v) && !desc[v].test(u)) {
                        desc[u].set(v);
                        edge_added = true;
                    }
                }
            }

            std::vector<int> by_r[MAXN];
            for (int a = 1; a <= N; ++a) {
                for (int b = a; b <= N; ++b) by_r[b].clear();
                for (int i = 1; i <= N; ++i) {
                    if (l[i] >= a) by_r[r[i]].push_back(i);
                }
                int inside = 0;
                Bit512 kmask;
                for (int b = a; b <= N; ++b) {
                    for (int u : by_r[b]) {
                        ++inside;
                        kmask.set(u);
                    }
                    if (inside == b - a + 1 && inside < N) {
                        for (int j = 1; j <= N; ++j) {
                            if (kmask.test(j)) continue;
                            if (l[j] >= a) {
                                if (l[j] <= b && b + 1 <= r[j]) {
                                    l[j] = b + 1;
                                    changed = true;
                                }
                                for (int x = 1; x <= N; ++x) {
                                    if (kmask.test(x) && !desc[x].test(j) && !desc[j].test(x)) {
                                        desc[x].set(j);
                                        edge_added = true;
                                    }
                                }
                            }
                            if (r[j] <= b) {
                                if (r[j] >= a && a - 1 >= l[j]) {
                                    r[j] = a - 1;
                                    changed = true;
                                }
                                for (int x = 1; x <= N; ++x) {
                                    if (kmask.test(x) && !desc[j].test(x) && !desc[x].test(j)) {
                                        desc[j].set(x);
                                        edge_added = true;
                                    }
                                }
                            }
                        }
                    }
                }
            }

            if (edge_added) {
                recompute_closure_and_topo();
                changed = true;
            }

            int64_t c_lb = 0;
            for (int u = 1; u <= N; ++u) {
                for (int v = u + 1; v <= N; ++v) c_lb += pair_min_cost(u, v);
            }
            C_lb_global = c_lb;
            int64_t slack = B_var - c_lb;
            if (slack >= 0) {
                bool budget_edge = false;
                for (int u = 1; u <= N; ++u) {
                    for (int v = u + 1; v <= N; ++v) {
                        if (desc[u].test(v) || desc[v].test(u)) continue;
                        int64_t uv = O[u] * pin[v];
                        int64_t vu = O[v] * pin[u];
                        if (uv - vu > slack) {
                            desc[v].set(u);
                            budget_edge = true;
                        } else if (vu - uv > slack) {
                            desc[u].set(v);
                            budget_edge = true;
                        }
                    }
                }
                if (budget_edge) {
                    recompute_closure_and_topo();
                    changed = true;
                }
            }

            if (!changed) break;
        }

        for (int u = 1; u <= N; ++u) {
            red_in[u].clear();
            red_out[u].clear();
            can_adj[u].clear();
        }
        int64_t budget_slack = B_var - C_lb_global;
        bool do_adj_budget_prune = (budget_slack >= 0 && budget_slack < std::max<int64_t>(1, C_lb_global / 3));

        for (int u = 1; u <= N; ++u) {
            for (int v = 1; v <= N; ++v) {
                if (u == v) continue;
                bool has_mid = desc[u].intersects(anc[v]);
                if (desc[u].test(v) && !has_mid) {
                    red_out[u].push_back(v);
                    red_in[v].push_back(u);
                }
                int pmin = std::max(l[u], l[v] - 1);
                int pmax = std::min(r[u], r[v] - 1);
                if (!desc[v].test(u) && !has_mid && pmin <= pmax) {
                    bool ok = true;
                    if (do_adj_budget_prune) {
                        int64_t extra = pair_regret(u, v);
                        if (extra > budget_slack) {
                            ok = false;
                        } else {
                            for (int w = 1; w <= N; ++w) {
                                if (w == u || w == v) continue;
                                bool canL = !desc[u].test(w) && !desc[v].test(w) && (l[w] <= pmax - 1);
                                bool canR = !anc[u].test(w) && !anc[v].test(w) && (r[w] >= pmin + 2);
                                if (!canL && !canR) {
                                    ok = false;
                                    break;
                                }
                                int64_t cL = canL ? (pair_regret(w, u) + pair_regret(w, v)) : std::numeric_limits<int64_t>::max();
                                int64_t cR = canR ? (pair_regret(u, w) + pair_regret(v, w)) : std::numeric_limits<int64_t>::max();
                                extra += std::min(cL, cR);
                                if (extra > budget_slack) {
                                    ok = false;
                                    break;
                                }
                            }
                        }
                    }
                    if (ok) can_adj[u].set(v);
                }
            }
        }

        int locked_cnt = 0;
        double sum_span = 0.0;
        for (int i = 1; i <= N; ++i) {
            if (l[i] == r[i]) ++locked_cnt;
            sum_span += (r[i] - l[i] + 1);
        }
        lock_ratio = static_cast<double>(locked_cnt) / std::max(1, N);
        double avg_rel_span = sum_span / std::max(1.0, static_cast<double>(N) * N);
        high_lock_regime = (lock_ratio > 0.04 || avg_rel_span < 0.25);
    }

    void compute_sidney_ranks() {
        if (N <= 1) {
            sidney_rank[1] = 0.0;
            return;
        }
        std::vector<bool> alive(N + 1, true);
        int rem = N, cur_rank = 0;
        Dinic dinic;

        while (rem > 0) {
            std::vector<int> nodes;
            nodes.reserve(rem);
            int64_t sumO = 0, sumP = 0;
            for (int u : topo_order) {
                if (alive[u]) {
                    nodes.push_back(u);
                    sumO += O[u];
                    sumP += pin[u];
                }
            }
            double lam = static_cast<double>(sumO) / static_cast<double>(std::max<int64_t>(1, sumP));
            std::vector<int> best_ideal = nodes;

            for (int d_iter = 0; d_iter < 6; ++d_iter) {
                int m = static_cast<int>(nodes.size());
                int S_node = m, T_node = m + 1;
                dinic.init(m + 2);
                int idx_of[MAXN];
                std::fill(idx_of, idx_of + N + 1, -1);
                for (int i = 0; i < m; ++i) idx_of[nodes[i]] = i;

                double pos_sum = 0.0;
                for (int i = 0; i < m; ++i) {
                    int u = nodes[i];
                    double w = lam * static_cast<double>(pin[u]) - static_cast<double>(O[u]);
                    if (w > 0.0) {
                        dinic.add_edge(S_node, i, w);
                        pos_sum += w;
                    } else if (w < 0.0) {
                        dinic.add_edge(i, T_node, -w);
                    }
                    for (int p : red_in[u]) {
                        if (idx_of[p] != -1) dinic.add_edge(i, idx_of[p], 1e18);
                    }
                }
                double flow = dinic.max_flow(S_node, T_node);
                if (pos_sum - flow <= 1e-6) break;

                dinic.bfs(S_node, T_node);
                std::vector<int> ideal;
                int64_t iO = 0, iP = 0;
                for (int i = 0; i < m; ++i) {
                    if (dinic.level[i] != -1) {
                        ideal.push_back(nodes[i]);
                        iO += O[nodes[i]];
                        iP += pin[nodes[i]];
                    }
                }
                if (ideal.empty() || ideal.size() == nodes.size()) break;
                double new_lam = static_cast<double>(iO) / static_cast<double>(std::max<int64_t>(1, iP));
                if (new_lam < lam - 1e-9) {
                    lam = new_lam;
                    best_ideal = std::move(ideal);
                } else {
                    break;
                }
            }

            for (int u : best_ideal) {
                sidney_rank[u] = static_cast<double>(cur_rank++) + 1e-4 * std::atan(wspt_ratio[u]);
                alive[u] = false;
                --rem;
            }
        }
    }

    void eval_full(State& st) const {
        st.prefO[0] = 0;
        st.prefP[0] = 0;
        st.pi[0] = 0;
        st.pi[N + 1] = 0;
        int64_t T = L0, cost = 0;
        for (int k = 1; k <= N; ++k) {
            int u = st.pi[k];
            st.pos[u] = k;
            st.prefO[k] = st.prefO[k - 1] + O[u];
            st.prefP[k] = st.prefP[k - 1] + pin[u];
            cost += pin[u] * T + pout[u] * O[u];
            T += O[u];
        }
        st.cost = cost;
        int64_t gm = 0, em = 0;
        for (int k = 1; k < N; ++k) {
            int u = st.pi[k], v = st.pi[k + 1];
            gm += getS(u, v);
            em += getR(u, v);
        }
        st.G_m = gm;
        st.E_m = em;

        bool ok = (st.cost <= B);
        if (ok) {
            for (int i = 1; i <= N; ++i) {
                if (st.pos[i] < l_orig[i] || st.pos[i] > r_orig[i]) {
                    ok = false;
                    break;
                }
            }
        }
        if (ok) {
            for (const auto& [u, v] : edges_orig) {
                if (st.pos[u] >= st.pos[v]) {
                    ok = false;
                    break;
                }
            }
        }
        st.valid = ok;
    }

    bool check_dag_pos_only(const State& st) const {
        for (int i = 1; i <= N; ++i) {
            if (st.pos[i] < l_orig[i] || st.pos[i] > r_orig[i]) return false;
        }
        for (const auto& [u, v] : edges_orig) {
            if (st.pos[u] >= st.pos[v]) return false;
        }
        return true;
    }

    // Forward OR Backward D_t (b_crit) completable constructor + Min-Incremental-Regret mode
    bool construct_bcrit(int mode, bool backward, double beta, double noise_amp, State& out) {
        int deg[MAXN]{};
        bool placed[MAXN]{};
        int cntD[MAXN]{};

        for (int u = 1; u <= N; ++u) {
            deg[u] = backward ? static_cast<int>(red_out[u].size()) : static_cast<int>(red_in[u].size());
            int d_val = backward ? (N + 1 - l[u]) : r[u];
            ++cntD[d_val];
        }

        // Incremental regret D_now[u] = sum_{y unplaced != u} regret(u before y) [or y before u if backward]
        int64_t rem_regret[MAXN]{};
        if (mode == 4) {
            for (int u = 1; u <= N; ++u) {
                int64_t acc = 0;
                for (int y = 1; y <= N; ++y) {
                    if (u == y) continue;
                    acc += backward ? pair_regret(y, u) : pair_regret(u, y);
                }
                rem_regret[u] = acc;
            }
        }

        double alpha_est = 1.0 / std::max(1000.0, static_cast<double>(Q_milli_sum) + 48000.0 * (N - 1));
        int64_t remP = 0, remO = 0;
        for (int i = 1; i <= N; ++i) {
            remP += pin[i];
            remO += O[i];
        }
        int64_t curO = L0;
        int64_t sufP = 0;

        for (int step = 1; step <= N; ++step) {
            int d_crit = N;
            int pref = 0;
            for (int d = step; d <= N; ++d) {
                pref += cntD[d];
                if (pref > d - step + 1) return false;
                if (pref == d - step + 1) {
                    d_crit = d;
                    break;
                }
            }

            int best_u = -1;
            double best_score = 1e100;
            int neighbor = (step > 1) ? (backward ? out.pi[N + 2 - step] : out.pi[step - 1]) : 0;

            for (int pass = 0; pass < 2 && best_u == -1; ++pass) {
                int d_cap = (pass == 0) ? d_crit : N;
                for (int u = 1; u <= N; ++u) {
                    if (placed[u] || deg[u] != 0) continue;
                    int rel_u = backward ? (N + 1 - r[u]) : l[u];
                    int dead_u = backward ? (N + 1 - l[u]) : r[u];
                    if (rel_u > step || dead_u > d_cap) continue;

                    double sc = 0.0;
                    if (mode == 0) {
                        sc = backward ? (-sidney_rank[u] + 1e-3 * dead_u) : (sidney_rank[u] + 1e-3 * dead_u);
                    } else if (mode == 1) {
                        sc = dead_u * 1000.0 + (backward ? -sidney_rank[u] : sidney_rank[u]);
                    } else if (mode == 2) {
                        sc = (backward ? -wspt_ratio[u] : wspt_ratio[u]) + 0.03 * (backward ? -sidney_rank[u] : sidney_rank[u]);
                    } else if (mode == 4) {
                        sc = static_cast<double>(rem_regret[u]) * inv_B + 1e-5 * dead_u;
                    } else {
                        double edge_val = 0.0;
                        if (neighbor > 0) {
                            edge_val = backward
                                           ? (alpha_est * getS(u, neighbor) - 0.000002 * getR(u, neighbor))
                                           : (alpha_est * getS(neighbor, u) - 0.000002 * getR(neighbor, u));
                        }
                        double mcost = backward
                                           ? static_cast<double>(O[u] * sufP + pin[u] * (L0 + remO - O[u])) * inv_B
                                           : static_cast<double>(pin[u] * curO + O[u] * (remP - pin[u])) * inv_B;
                        sc = -edge_val + beta * mcost + 1e-5 * (dead_u - step);
                    }
                    if (noise_amp > 0.0) sc += noise_amp * (rng.next_double() - 0.5);
                    if (sc < best_score) {
                        best_score = sc;
                        best_u = u;
                    }
                }
            }

            if (best_u == -1) return false;
            int real_pos = backward ? (N + 1 - step) : step;
            out.pi[real_pos] = best_u;
            placed[best_u] = true;
            int dead_best = backward ? (N + 1 - l[best_u]) : r[best_u];
            --cntD[dead_best];
            curO += O[best_u];
            remO -= O[best_u];
            remP -= pin[best_u];
            sufP += pin[best_u];

            if (mode == 4) {
                for (int x = 1; x <= N; ++x) {
                    if (!placed[x]) {
                        rem_regret[x] -= (backward ? pair_regret(best_u, x) : pair_regret(x, best_u));
                    }
                }
            }
            if (backward) {
                for (int w : red_in[best_u]) --deg[w];
            } else {
                for (int v : red_out[best_u]) --deg[v];
            }
        }

        eval_full(out);
        return check_dag_pos_only(out);
    }

    void repair_dag_and_intervals(State& st, double max_sec) {
        for (int k = 1; k <= N; ++k) {
            st.pi[k] = topo_order[k - 1];
            st.pos[st.pi[k]] = k;
        }
        auto calc_viol = [&](const State& s) -> int64_t {
            int64_t vp = 0, vi = 0;
            for (const auto& [u, v] : edges_orig) {
                if (s.pos[u] > s.pos[v]) vp += (s.pos[u] - s.pos[v]);
            }
            for (int i = 1; i <= N; ++i) {
                if (s.pos[i] < l_orig[i]) vi += (l_orig[i] - s.pos[i]);
                else if (s.pos[i] > r_orig[i]) vi += (s.pos[i] - r_orig[i]);
            }
            return vp * 100 + vi;
        };

        int64_t cur_v = calc_viol(st);
        double temp = 5.0;
        int iter = 0;
        while (cur_v > 0) {
            if ((++iter & 511) == 0 && timer.elapsed() > max_sec) break;
            int u = rng.randint(1, N);
            for (int tries = 0; tries < 6; ++tries) {
                int cand = rng.randint(1, N);
                if (st.pos[cand] < l_orig[cand] || st.pos[cand] > r_orig[cand]) {
                    u = cand;
                    break;
                }
            }
            int a = st.pos[u];
            int b = rng.randint(std::max(1, l[u]), std::min(N, r[u]));
            if (a == b) b = rng.randint(1, N);
            if (a == b) continue;
            int v = st.pi[b];
            std::swap(st.pi[a], st.pi[b]);
            st.pos[u] = b;
            st.pos[v] = a;
            int64_t nxt_v = calc_viol(st);
            if (nxt_v <= cur_v || rng.next_double() < std::exp(static_cast<double>(cur_v - nxt_v) / temp)) {
                cur_v = nxt_v;
            } else {
                std::swap(st.pi[a], st.pi[b]);
                st.pos[u] = a;
                st.pos[v] = b;
            }
            temp = std::max(0.15, temp * 0.9999);
        }
        eval_full(st);
    }

    inline void calc_prec_bounds(const State& st, int u, int& lo, int& hi) const {
        lo = l[u];
        hi = r[u];
        for (int w : red_in[u]) {
            if (st.pos[w] + 1 > lo) lo = st.pos[w] + 1;
        }
        for (int v : red_out[u]) {
            if (st.pos[v] - 1 < hi) hi = st.pos[v] - 1;
        }
    }

    inline void apply_right_shift(State& st, int a, int L, int b, int64_t dCost, int64_t dG, int64_t dE) {
        int tmp[MAXN];
        for (int t = 0; t < L; ++t) tmp[t] = st.pi[a + t];
        for (int p = a; p <= b - L; ++p) {
            st.pi[p] = st.pi[p + L];
            st.pos[st.pi[p]] = p;
        }
        for (int t = 0; t < L; ++t) {
            int p = b - L + 1 + t;
            st.pi[p] = tmp[t];
            st.pos[tmp[t]] = p;
        }
        for (int p = a; p <= b; ++p) {
            st.prefO[p] = st.prefO[p - 1] + O[st.pi[p]];
            st.prefP[p] = st.prefP[p - 1] + pin[st.pi[p]];
        }
        st.cost += dCost;
        st.G_m += dG;
        st.E_m += dE;
    }

    inline void apply_left_shift(State& st, int a, int L, int b, int64_t dCost, int64_t dG, int64_t dE) {
        int tmp[MAXN];
        for (int t = 0; t < L; ++t) tmp[t] = st.pi[a + t];
        for (int p = a + L - 1; p >= b + L; --p) {
            st.pi[p] = st.pi[p - L];
            st.pos[st.pi[p]] = p;
        }
        for (int t = 0; t < L; ++t) {
            int p = b + t;
            st.pi[p] = tmp[t];
            st.pos[tmp[t]] = p;
        }
        for (int p = b; p <= a + L - 1; ++p) {
            st.prefO[p] = st.prefO[p - 1] + O[st.pi[p]];
            st.prefP[p] = st.prefP[p - 1] + pin[st.pi[p]];
        }
        st.cost += dCost;
        st.G_m += dG;
        st.E_m += dE;
    }

    inline void apply_block_swap(State& st, int a, int b, int L, int64_t dCost, int64_t dG, int64_t dE) {
        for (int t = 0; t < L; ++t) {
            int u = st.pi[a + t], v = st.pi[b + t];
            st.pi[a + t] = v;
            st.pi[b + t] = u;
            st.pos[v] = a + t;
            st.pos[u] = b + t;
        }
        for (int p = a; p <= b + L - 1; ++p) {
            st.prefO[p] = st.prefO[p - 1] + O[st.pi[p]];
            st.prefP[p] = st.prefP[p - 1] + pin[st.pi[p]];
        }
        st.cost += dCost;
        st.G_m += dG;
        st.E_m += dE;
    }

    inline void apply_3cycle(State& st, int p1, int p2, int p3, int y1, int y2, int y3,
                             int64_t dCost, int64_t dG, int64_t dE) {
        st.pi[p1] = y1;
        st.pi[p2] = y2;
        st.pi[p3] = y3;
        st.pos[y1] = p1;
        st.pos[y2] = p2;
        st.pos[y3] = p3;
        for (int p = p1; p <= p3; ++p) {
            st.prefO[p] = st.prefO[p - 1] + O[st.pi[p]];
            st.prefP[p] = st.prefP[p - 1] + pin[st.pi[p]];
        }
        st.cost += dCost;
        st.G_m += dG;
        st.E_m += dE;
    }

    // =========================================================================
    // O(N^2) Two-Chain Interleaving Exact DP (GPT-6.3-Astra Max Section 13.4!)
    // Globally interleaves subsequence A[1..m] and B[1..n] across all N slots!
    // =========================================================================
    bool optimize_two_chain_dp(State& st, int color_mode, bool pure_min_cost) {
        if (N < 4 || timer.elapsed() >= HARD_DEADLINE_SEC) return false;

        double alpha = (U_real > 0.0) ? (1.0 / static_cast<double>(Q_milli_sum + st.G_m)) : 0.0;
        uint8_t col[MAXN]{};

        if (color_mode == 0) {
            // Alternating parity
            for (int k = 1; k <= N; ++k) col[k] = static_cast<uint8_t>(k & 1);
        } else if (color_mode == 1) {
            // Uniform random 2-coloring
            for (int k = 1; k <= N; ++k) col[k] = static_cast<uint8_t>(rng.next_u32() & 1);
        } else if (color_mode == 2) {
            // Good-chain block coloring: keep strong edges together, cut at weak edges!
            std::vector<double> evals(N - 1);
            for (int k = 1; k < N; ++k) {
                evals[k - 1] = alpha * getS(st.pi[k], st.pi[k + 1]) - 0.000002 * getR(st.pi[k], st.pi[k + 1]);
            }
            std::vector<double> sorted_e = evals;
            std::nth_element(sorted_e.begin(), sorted_e.begin() + sorted_e.size() / 2, sorted_e.end());
            double med_e = sorted_e[sorted_e.size() / 2];

            uint8_t cur_c = static_cast<uint8_t>(rng.next_u32() & 1);
            int run_len = 0;
            for (int k = 1; k <= N; ++k) {
                col[k] = cur_c;
                ++run_len;
                if (k < N) {
                    bool weak = (evals[k - 1] <= med_e);
                    if ((weak && (rng.next_u32() & 3) != 0) || run_len >= 18 || (rng.next_u32() & 15) == 0) {
                        cur_c = static_cast<uint8_t>(rng.next_u32() & 1);
                        run_len = 0;
                    }
                }
            }
        } else if (color_mode == 3) {
            // WSPT ratio split coloring (with 15% jitter)
            std::vector<double> ratios(N);
            for (int k = 1; k <= N; ++k) ratios[k - 1] = wspt_ratio[st.pi[k]];
            std::nth_element(ratios.begin(), ratios.begin() + N / 2, ratios.end());
            double med_r = ratios[N / 2];
            for (int k = 1; k <= N; ++k) {
                uint8_t c = (wspt_ratio[st.pi[k]] > med_r) ? 1 : 0;
                if ((rng.next_u32() & 7) == 0) c ^= 1;
                col[k] = c;
            }
        } else {
            // Worst-edge neighborhood extraction (~25% in A, ~75% backbone in B -> ultra fast!)
            std::vector<std::pair<double, int>> bad;
            bad.reserve(N);
            for (int k = 1; k <= N; ++k) {
                double left_v = (k > 1) ? (alpha * getS(st.pi[k - 1], st.pi[k]) - 0.000002 * getR(st.pi[k - 1], st.pi[k])) : 0.0;
                double right_v = (k < N) ? (alpha * getS(st.pi[k], st.pi[k + 1]) - 0.000002 * getR(st.pi[k], st.pi[k + 1])) : 0.0;
                bad.push_back({left_v + right_v + 1e-4 * rng.next_double(), k});
            }
            int pick = std::clamp(N / 4, 2, N - 2);
            std::nth_element(bad.begin(), bad.begin() + pick, bad.end());
            for (int i = 0; i < pick; ++i) col[bad[i].second] = 1;
        }

        int A[MAXN], B_ch[MAXN];
        int m = 0, n = 0;
        for (int k = 1; k <= N; ++k) {
            if (col[k] == 0) A[++m] = st.pi[k];
            else B_ch[++n] = st.pi[k];
        }
        if (m == 0 || n == 0) return false;

        int64_t pOA[MAXN]{}, pOB[MAXN]{};
        for (int i = 1; i <= m; ++i) pOA[i] = pOA[i - 1] + O[A[i]];
        for (int j = 1; j <= n; ++j) pOB[j] = pOB[j - 1] + O[B_ch[j]];

        int needB[MAXN]{}, needA[MAXN]{};
        for (int i = 1; i <= m; ++i) {
            int u = A[i];
            for (int j = n; j >= 1; --j) {
                if (anc[u].test(B_ch[j])) {
                    needB[i] = j;
                    break;
                }
            }
        }
        for (int j = 1; j <= n; ++j) {
            int v = B_ch[j];
            for (int i = m; i >= 1; --i) {
                if (anc[v].test(A[i])) {
                    needA[j] = i;
                    break;
                }
            }
        }

        const int stride = n + 1;
        const int total_cells = (m + 1) * stride;
        static constexpr double NEG_INF = -1e30;

        if (!pure_min_cost && st.cost > B) pure_min_cost = true;
        const double gammas[] = {inv_B, inv_B * 3.0, inv_B * 16.0, inv_B * 100.0};
        int num_g = pure_min_cost ? 1 : (tight_budget_regime ? 4 : 1);

        double best_obj = exact_log_obj(st.G_m, st.E_m, st.cost);
        int64_t best_cost = st.cost;
        bool improved = false;
        State best_cand;

        for (int gi = 0; gi < num_g; ++gi) {
            if (timer.elapsed() >= HARD_DEADLINE_SEC) break;
            double gamma = pure_min_cost ? 1.0 : gammas[gi];
            double w_alpha = pure_min_cost ? 0.0 : alpha;
            double w_beta = pure_min_cost ? 0.0 : 0.000002;

            std::fill_n(tc_sc[0], total_cells, NEG_INF);
            std::fill_n(tc_sc[1], total_cells, NEG_INF);

            if (needB[1] == 0 && l[A[1]] <= 1 && 1 <= r[A[1]]) {
                tc_sc[0][1 * stride + 0] = 0.0;
                tc_from[0][1 * stride + 0] = 0;
            }
            if (needA[1] == 0 && l[B_ch[1]] <= 1 && 1 <= r[B_ch[1]]) {
                tc_sc[1][0 * stride + 1] = 0.0;
                tc_from[1][0 * stride + 1] = 1;
            }

            for (int i = 0; i <= m; ++i) {
                int row = i * stride;
                int next_row = (i + 1) * stride;
                int u_cur = (i > 0) ? A[i] : 0;
                int u_nxt = (i < m) ? A[i + 1] : 0;
                int nb = (i < m) ? needB[i + 1] : 0;
                int lu_nxt = (i < m) ? l[u_nxt] : 0;
                int ru_nxt = (i < m) ? r[u_nxt] : 0;
                int64_t o_i = pOA[i];

                for (int j = 0; j <= n; ++j) {
                    if (i == 0 && j == 0) continue;
                    int cell = row + j;
                    double sc0 = tc_sc[0][cell];
                    double sc1 = tc_sc[1][cell];
                    if (sc0 <= NEG_INF * 0.5 && sc1 <= NEG_INF * 0.5) continue;

                    int t = i + j + 1;
                    int64_t curO = o_i + pOB[j];
                    int v_cur = (j > 0) ? B_ch[j] : 0;

                    // Transition 1: append u_nxt = A[i + 1]
                    if (i < m && j >= nb && lu_nxt <= t && t <= ru_nxt) {
                        double c_pen = gamma * static_cast<double>(pin[u_nxt] * curO);
                        double best_t = NEG_INF;
                        uint8_t best_f = 0;
                        if (sc0 > NEG_INF * 0.5) {
                            best_t = sc0 + w_alpha * getS(u_cur, u_nxt) - w_beta * getR(u_cur, u_nxt) - c_pen;
                            best_f = 0;
                        }
                        if (sc1 > NEG_INF * 0.5) {
                            double c1 = sc1 + w_alpha * getS(v_cur, u_nxt) - w_beta * getR(v_cur, u_nxt) - c_pen;
                            if (c1 > best_t) {
                                best_t = c1;
                                best_f = 1;
                            }
                        }
                        int dst = next_row + j;
                        if (best_t > tc_sc[0][dst]) {
                            tc_sc[0][dst] = best_t;
                            tc_from[0][dst] = best_f;
                        }
                    }

                    // Transition 2: append v_nxt = B_ch[j + 1]
                    if (j < n) {
                        int v_nxt = B_ch[j + 1];
                        if (i >= needA[j + 1] && l[v_nxt] <= t && t <= r[v_nxt]) {
                            double c_pen = gamma * static_cast<double>(pin[v_nxt] * curO);
                            double best_t = NEG_INF;
                            uint8_t best_f = 0;
                            if (sc0 > NEG_INF * 0.5) {
                                best_t = sc0 + w_alpha * getS(u_cur, v_nxt) - w_beta * getR(u_cur, v_nxt) - c_pen;
                                best_f = 0;
                            }
                            if (sc1 > NEG_INF * 0.5) {
                                double c1 = sc1 + w_alpha * getS(v_cur, v_nxt) - w_beta * getR(v_cur, v_nxt) - c_pen;
                                if (c1 > best_t) {
                                    best_t = c1;
                                    best_f = 1;
                                }
                            }
                            int dst = cell + 1;
                            if (best_t > tc_sc[1][dst]) {
                                tc_sc[1][dst] = best_t;
                                tc_from[1][dst] = best_f;
                            }
                        }
                    }
                }
            }

            int end_cell = m * stride + n;
            int end_s = (tc_sc[1][end_cell] > tc_sc[0][end_cell]) ? 1 : 0;
            if (tc_sc[end_s][end_cell] <= NEG_INF * 0.5) continue;

            State cand;
            int ci = m, cj = n, cs = end_s;
            for (int pos_k = N; pos_k >= 1; --pos_k) {
                int cell = ci * stride + cj;
                uint8_t prev_s = tc_from[cs][cell];
                if (cs == 0) {
                    cand.pi[pos_k] = A[ci];
                    --ci;
                } else {
                    cand.pi[pos_k] = B_ch[cj];
                    --cj;
                }
                cs = prev_s;
            }
            eval_full(cand);

            if (pure_min_cost) {
                if (check_dag_pos_only(cand) && cand.cost < best_cost) {
                    best_cost = cand.cost;
                    best_cand = cand;
                    improved = true;
                }
            } else {
                if (cand.valid) {
                    double obj = exact_log_obj(cand.G_m, cand.E_m, cand.cost);
                    if (obj > best_obj + 1e-13) {
                        best_obj = obj;
                        best_cand = cand;
                        improved = true;
                    }
                    if (gi == 0) break;  // Natural multiplier was already budget-feasible
                }
            }
        }

        if (improved) {
            st = best_cand;
            if (st.valid) update_global_best(st);
        }
        return improved;
    }

    void repair_cost_to_budget(State& st, double cutoff_sec) {
        if (st.cost <= B) return;

        // First try fast pure-cost Two-Chain Interleaving DP sweeps!
        for (int round = 0; round < 12 && st.cost > B && timer.elapsed() < cutoff_sec; ++round) {
            optimize_two_chain_dp(st, round % 4, true);
        }
        if (st.cost <= B) return;

        double scale = std::max(1.0, static_cast<double>(st.cost - C0) / std::max(1, N));
        double temp = scale * 0.25;
        int iter = 0;

        while (st.cost > B) {
            if ((++iter & 1023) == 0) {
                if (timer.elapsed() >= cutoff_sec) break;
                if ((iter & 8191) == 0) {
                    optimize_two_chain_dp(st, (iter >> 13) & 3, true);
                    if (st.cost <= B) break;
                    if (N >= 4) {
                        int K = std::min(N, 14);
                        int L = rng.randint(1, N - K + 1);
                        optimize_contiguous_dp(st, L, K, true);
                        if (st.cost <= B) break;
                    }
                }
            }

            int op = rng.randint(0, 2);
            if (op == 0 && N >= 2) {
                int k = rng.randint(1, N - 1);
                int u = st.pi[k], v = st.pi[k + 1];
                if (desc[u].test(v) || k + 1 > r[u] || k < l[v]) continue;
                int64_t dC = O[v] * pin[u] - O[u] * pin[v];
                if (dC <= 0 || rng.next_double() < std::exp(-static_cast<double>(dC) / temp)) {
                    int prev = st.pi[k - 1], nxt = st.pi[k + 2];
                    int64_t dG = (getS(prev, v) + getS(v, u) + getS(u, nxt)) -
                                 (getS(prev, u) + getS(u, v) + getS(v, nxt));
                    int64_t dE = (getR(prev, v) + getR(v, u) + getR(u, nxt)) -
                                 (getR(prev, u) + getR(u, v) + getR(v, nxt));
                    st.pi[k] = v;
                    st.pi[k + 1] = u;
                    st.pos[v] = k;
                    st.pos[u] = k + 1;
                    st.prefO[k] = st.prefO[k - 1] + O[v];
                    st.prefP[k] = st.prefP[k - 1] + pin[v];
                    st.cost += dC;
                    st.G_m += dG;
                    st.E_m += dE;
                }
            } else if (op == 1 && N >= 2) {
                int a = rng.randint(1, N);
                int u = st.pi[a];
                int lo, hi;
                calc_prec_bounds(st, u, lo, hi);
                int best_b = a;
                int64_t best_dC = 0;
                for (int b = a + 1; b <= hi; ++b) {
                    if (l[st.pi[b]] > b - 1) break;
                    int64_t OM = st.prefO[b] - st.prefO[a];
                    int64_t PM = st.prefP[b] - st.prefP[a];
                    int64_t dC = pin[u] * OM - O[u] * PM;
                    if (dC < best_dC) {
                        best_dC = dC;
                        best_b = b;
                    }
                }
                for (int b = a - 1; b >= lo; --b) {
                    if (r[st.pi[b]] < b + 1) break;
                    int64_t OM = st.prefO[a - 1] - st.prefO[b - 1];
                    int64_t PM = st.prefP[a - 1] - st.prefP[b - 1];
                    int64_t dC = O[u] * PM - pin[u] * OM;
                    if (dC < best_dC) {
                        best_dC = dC;
                        best_b = b;
                    }
                }
                if (best_b > a) {
                    int b = best_b;
                    int prev = st.pi[a - 1], mL = st.pi[a + 1], mR = st.pi[b], nxt = st.pi[b + 1];
                    int64_t dG = (getS(prev, mL) + getS(mR, u) + getS(u, nxt)) -
                                 (getS(prev, u) + getS(u, mL) + getS(mR, nxt));
                    int64_t dE = (getR(prev, mL) + getR(mR, u) + getR(u, nxt)) -
                                 (getR(prev, u) + getR(u, mL) + getR(mR, nxt));
                    apply_right_shift(st, a, 1, b, best_dC, dG, dE);
                } else if (best_b < a) {
                    int b = best_b;
                    int prev = st.pi[b - 1], mL = st.pi[b], mR = st.pi[a - 1], nxt = st.pi[a + 1];
                    int64_t dG = (getS(prev, u) + getS(u, mL) + getS(mR, nxt)) -
                                 (getS(prev, mL) + getS(mR, u) + getS(u, nxt));
                    int64_t dE = (getR(prev, u) + getR(u, mL) + getR(mR, nxt)) -
                                 (getR(prev, mL) + getR(mR, u) + getR(u, nxt));
                    apply_left_shift(st, a, 1, b, best_dC, dG, dE);
                }
            } else if (N >= 3) {
                int a = rng.randint(1, N - 2);
                int b = rng.randint(a + 2, N);
                int u = st.pi[a], v = st.pi[b];
                if (b < l[u] || b > r[u] || a < l[v] || a > r[v]) continue;
                int lo_u, hi_u, lo_v, hi_v;
                calc_prec_bounds(st, u, lo_u, hi_u);
                if (b > hi_u) continue;
                calc_prec_bounds(st, v, lo_v, hi_v);
                if (a < lo_v) continue;

                int64_t OM = st.prefO[b - 1] - st.prefO[a];
                int64_t PM = st.prefP[b - 1] - st.prefP[a];
                int64_t dC = (O[v] - O[u]) * PM + OM * (pin[u] - pin[v]) + (O[v] * pin[u] - O[u] * pin[v]);
                if (dC <= 0 || rng.next_double() < std::exp(-static_cast<double>(dC) / temp)) {
                    int pa = st.pi[a - 1], na = st.pi[a + 1], pb = st.pi[b - 1], nb = st.pi[b + 1];
                    int64_t dG = (getS(pa, v) + getS(v, na) + getS(pb, u) + getS(u, nb)) -
                                 (getS(pa, u) + getS(u, na) + getS(pb, v) + getS(v, nb));
                    int64_t dE = (getR(pa, v) + getR(v, na) + getR(pb, u) + getR(u, nb)) -
                                 (getR(pa, u) + getR(u, na) + getR(pb, v) + getR(v, nb));
                    apply_block_swap(st, a, b, 1, dC, dG, dE);
                }
            }
            temp = std::max(1.0, temp * 0.99985);
        }
        eval_full(st);
    }

    void refresh_candidates(int64_t G_ref_milli) {
        double alpha = (U_real > 0.0) ? (1.0 / static_cast<double>(Q_milli_sum + G_ref_milli)) : 0.0;
        double lam_wspt = tight_budget_regime ? 0.55 : 0.12;
        std::pair<double, int> buf[MAXN];

        for (int u = 1; u <= N; ++u) {
            int cnt = 0;
            for (int w = 0; w < 8; ++w) {
                uint64_t mask = can_adj[u].w[w];
                while (mask) {
                    int bit = std::countr_zero(mask);
                    int v = (w << 6) + bit;
                    if (v >= 1 && v <= N) {
                        double regret = static_cast<double>(pair_regret(u, v)) * inv_B;
                        double util = alpha * getS(u, v) - 0.000002 * getR(u, v) - lam_wspt * regret;
                        buf[cnt++] = {-util, v};
                    }
                    mask &= mask - 1;
                }
            }
            int k = std::min(cnt, KCAND);
            if (cnt > k) std::partial_sort(buf, buf + k, buf + cnt);
            else std::sort(buf, buf + cnt);
            cand_out_sz[u] = k;
            for (int i = 0; i < k; ++i) cand_out[u][i] = buf[i].second;
        }

        for (int v = 1; v <= N; ++v) {
            int cnt = 0;
            for (int u = 1; u <= N; ++u) {
                if (!can_adj[u].test(v)) continue;
                double regret = static_cast<double>(pair_regret(u, v)) * inv_B;
                double util = alpha * getS(u, v) - 0.000002 * getR(u, v) - lam_wspt * regret;
                buf[cnt++] = {-util, u};
            }
            int k = std::min(cnt, KCAND);
            if (cnt > k) std::partial_sort(buf, buf + k, buf + cnt);
            else std::sort(buf, buf + cnt);
            cand_in_sz[v] = k;
            for (int i = 0; i < k; ++i) cand_in[v][i] = buf[i].second;
        }
    }

    void update_global_best(const State& st) {
        if (!st.valid || st.cost > B) return;
        if (!best_feas.valid ||
            exact_log_obj(st.G_m, st.E_m, st.cost) > exact_log_obj(best_feas.G_m, best_feas.E_m, best_feas.cost) + 1e-13) {
            best_feas = st;
        }
    }

    std::vector<State> build_initial_pool() {
        std::vector<State> pool;
        pool.reserve(32);

        struct Cfg { int mode; bool bwd; double beta; double noise; };
        const Cfg cfgs[] = {
            {0, false, 0.0, 0.0},   {0, true,  0.0, 0.0},
            {1, false, 0.0, 0.0},   {1, true,  0.0, 0.0},
            {2, false, 0.0, 0.0},   {2, true,  0.0, 0.0},
            {4, false, 0.0, 0.0},   {4, true,  0.0, 0.0},  // Min incremental regret (forward & backward!)
            {3, false, 0.1, 0.0},   {3, true,  0.1, 0.0},
            {3, false, 0.6, 0.0},   {3, true,  0.6, 0.0},
            {3, false, 1.5, 0.0},   {3, true,  1.5, 0.0},
            {3, false, 4.0, 0.0},   {3, false, 0.02, 0.0},
            {3, false, 0.8, 0.0007},{3, true,  0.8, 0.0007},
            {0, false, 0.0, 1.0},   {4, false, 0.0, 0.002},
        };

        int64_t min_cost_seen = std::numeric_limits<int64_t>::max();
        int64_t max_cost_seen = 0;

        for (const auto& c : cfgs) {
            if (timer.elapsed() > 0.28 && !pool.empty()) break;
            State st;
            if (construct_bcrit(c.mode, c.bwd, c.beta, c.noise, st)) {
                min_cost_seen = std::min(min_cost_seen, st.cost);
                max_cost_seen = std::max(max_cost_seen, st.cost);
                pool.push_back(st);
                if (st.valid) update_global_best(st);
            }
        }

        if (pool.empty()) {
            State st;
            repair_dag_and_intervals(st, 0.80);
            if (check_dag_pos_only(st)) {
                min_cost_seen = st.cost;
                max_cost_seen = st.cost;
                pool.push_back(st);
                if (st.valid) update_global_best(st);
            }
        }

        if (!pool.empty()) {
            double var_min = static_cast<double>(std::max<int64_t>(0, min_cost_seen - C0));
            double var_B = static_cast<double>(std::max<int64_t>(1, B_var));
            tight_budget_regime = (min_cost_seen > B || var_min / var_B > 0.82 ||
                                   static_cast<double>(B - min_cost_seen) < 0.04 * static_cast<double>(std::max<int64_t>(1, max_cost_seen - min_cost_seen)));
        }

        if (!best_feas.valid && !pool.empty()) {
            std::sort(pool.begin(), pool.end(), [](const State& a, const State& b) { return a.cost < b.cost; });
            for (size_t i = 0; i < std::min<size_t>(3, pool.size()) && !best_feas.valid; ++i) {
                repair_cost_to_budget(pool[i], 1.40);
                if (pool[i].valid) update_global_best(pool[i]);
            }
        }

        if (best_feas.valid) backup_feas = best_feas;
        return pool;
    }

    // Empirical median uphill delta temperature calibration (GPT-6.3-Astra Max Section 9.3!)
    double calibrate_temperature(const State& st) {
        double base_obj = exact_log_obj(st.G_m, st.E_m, st.cost);
        std::vector<double> neg_deltas;
        neg_deltas.reserve(1024);

        for (int tries = 0; tries < 2400 && neg_deltas.size() < 800; ++tries) {
            if ((tries & 1) == 0 && N >= 2) {
                int k = rng.randint(1, N - 1);
                int u = st.pi[k], v = st.pi[k + 1];
                if (desc[u].test(v) || k + 1 > r[u] || k < l[v]) continue;
                int64_t dC = O[v] * pin[u] - O[u] * pin[v];
                if (st.cost + dC > B) continue;
                int prev = st.pi[k - 1], nxt = st.pi[k + 2];
                int64_t dG = (getS(prev, v) + getS(v, u) + getS(u, nxt)) -
                             (getS(prev, u) + getS(u, v) + getS(v, nxt));
                int64_t dE = (getR(prev, v) + getR(v, u) + getR(u, nxt)) -
                             (getR(prev, u) + getR(u, v) + getR(v, nxt));
                double dF = exact_log_obj(st.G_m + dG, st.E_m + dE, st.cost + dC) - base_obj;
                if (dF < -1e-9) neg_deltas.push_back(-dF);
            } else if (N >= 3) {
                int a = rng.randint(1, N - 2);
                int b = rng.randint(a + 2, N);
                int u = st.pi[a], v = st.pi[b];
                int lo_u, hi_u, lo_v, hi_v;
                calc_prec_bounds(st, u, lo_u, hi_u);
                if (b < lo_u || b > hi_u) continue;
                calc_prec_bounds(st, v, lo_v, hi_v);
                if (a < lo_v || a > hi_v) continue;
                int64_t OM = st.prefO[b - 1] - st.prefO[a];
                int64_t PM = st.prefP[b - 1] - st.prefP[a];
                int64_t dC = (O[v] - O[u]) * PM + OM * (pin[u] - pin[v]) + (O[v] * pin[u] - O[u] * pin[v]);
                if (st.cost + dC > B) continue;
                int pa = st.pi[a - 1], na = st.pi[a + 1], pb = st.pi[b - 1], nb = st.pi[b + 1];
                int64_t dG = (getS(pa, v) + getS(v, na) + getS(pb, u) + getS(u, nb)) -
                             (getS(pa, u) + getS(u, na) + getS(pb, v) + getS(v, nb));
                int64_t dE = (getR(pa, v) + getR(v, na) + getR(pb, u) + getR(u, nb)) -
                             (getR(pa, u) + getR(u, na) + getR(pb, v) + getR(v, nb));
                double dF = exact_log_obj(st.G_m + dG, st.E_m + dE, st.cost + dC) - base_obj;
                if (dF < -1e-9) neg_deltas.push_back(-dF);
            }
        }

        if (neg_deltas.size() >= 16) {
            std::nth_element(neg_deltas.begin(), neg_deltas.begin() + neg_deltas.size() / 4, neg_deltas.end());
            double q25 = neg_deltas[neg_deltas.size() / 4];
            return std::clamp(q25 * 1.35, 0.0025, 0.0095);
        }
        return 0.0065;
    }

    // Core high-throughput SA with Guided Variable-Length 3-Opt Chain Splicing, Swap Fallback & 3-Cycles
    void run_sa(State& st, double end_sec, double t_start, double t_end, bool allow_oscillation) {
        if (N <= 1) return;

        double inv_QG = (U_real > 0.0) ? (1.0 / static_cast<double>(Q_milli_sum + st.G_m)) : 0.0;
        double mu = tight_budget_regime ? 12.0 : 40.0;
        double margin_inv = 1.0 / std::max(1.0, 1e-4 * static_cast<double>(B));

        auto calc_pen = [&](int64_t c) -> double {
            return (c <= B) ? 0.0 : (mu * static_cast<double>(c - B) * margin_inv);
        };

        double t0 = timer.elapsed();
        double span = std::max(1e-4, end_sec - t0);
        double temp = t_start;
        double ratio_t = t_end / std::max(1e-12, t_start);

        int feas_steps = 0;
        int window_steps = 0;
        int64_t last_cand_G = st.G_m;
        uint64_t iter = 0;

        auto fast_delta_obj = [&](int64_t dG, int64_t dE, int64_t dC) -> double {
            double d_ln = 0.0;
            if (U_real > 0.0 && dG != 0) {
                double x = static_cast<double>(dG) * inv_QG;
                if (x > -0.02 && x < 0.02) d_ln = x * (1.0 - 0.5 * x);
                else d_ln = std::log(1.0 + x);
            }
            return d_ln - static_cast<double>(dC) * inv_B - 0.000002 * static_cast<double>(dE);
        };

        auto accept_delta = [&](int64_t dG, int64_t dE, int64_t dC) -> bool {
            int64_t ncost = st.cost + dC;
            if (!allow_oscillation && ncost > B) return false;
            double dF = fast_delta_obj(dG, dE, dC) - (calc_pen(ncost) - calc_pen(st.cost));
            return (dF >= 0.0) || (dF > temp * neg_log_u[(log_u_idx++) & 65535]);
        };

        auto try_nonadj_pair_swap = [&](int a, int b) -> bool {
            if (a > b) std::swap(a, b);
            if (a < 1 || b > N || b - a < 2) return false;
            int u = st.pi[a], v = st.pi[b];
            if (b < l[u] || b > r[u] || a < l[v] || a > r[v]) return false;
            int lo_u, hi_u, lo_v, hi_v;
            calc_prec_bounds(st, u, lo_u, hi_u);
            if (b > hi_u) return false;
            calc_prec_bounds(st, v, lo_v, hi_v);
            if (a < lo_v) return false;

            int64_t OM = st.prefO[b - 1] - st.prefO[a];
            int64_t PM = st.prefP[b - 1] - st.prefP[a];
            int64_t dC = (O[v] - O[u]) * PM + OM * (pin[u] - pin[v]) + (O[v] * pin[u] - O[u] * pin[v]);
            int pa = st.pi[a - 1], na = st.pi[a + 1], pb = st.pi[b - 1], nb = st.pi[b + 1];
            int64_t dG = (getS(pa, v) + getS(v, na) + getS(pb, u) + getS(u, nb)) -
                         (getS(pa, u) + getS(u, na) + getS(pb, v) + getS(v, nb));
            int64_t dE = (getR(pa, v) + getR(v, na) + getR(pb, u) + getR(u, nb)) -
                         (getR(pa, u) + getR(u, na) + getR(pb, v) + getR(v, nb));
            if (accept_delta(dG, dE, dC)) {
                apply_block_swap(st, a, b, 1, dC, dG, dE);
                st.valid = (st.cost <= B);
                if (U_real > 0.0) inv_QG = 1.0 / static_cast<double>(Q_milli_sum + st.G_m);
                if (st.valid) update_global_best(st);
                return true;
            }
            return false;
        };

        while (true) {
            if ((++iter & 1023) == 0) {
                double now = timer.elapsed();
                if (now >= end_sec || now >= HARD_DEADLINE_SEC) break;
                double prog = (now - t0) / span;
                temp = t_start * std::pow(ratio_t, prog);
                if (prog > 0.85) allow_oscillation = false;

                if (!allow_oscillation && st.cost > B && best_feas.valid) {
                    st = best_feas;
                    inv_QG = (U_real > 0.0) ? (1.0 / static_cast<double>(Q_milli_sum + st.G_m)) : 0.0;
                }
                if (std::abs(st.G_m - last_cand_G) > std::max<int64_t>(2000, (Q_milli_sum + st.G_m) / 80)) {
                    refresh_candidates(st.G_m);
                    last_cand_G = st.G_m;
                }
            }

            if (++window_steps == 2048) {
                if (allow_oscillation) {
                    double r_feas = static_cast<double>(feas_steps) / 2048.0;
                    if (r_feas < 0.35) mu = std::min(5000.0, mu * 1.5);
                    else if (r_feas > 0.85) mu = std::max(5.0, mu * 0.82);
                    if (feas_steps == 0 && best_feas.valid) {
                        st = best_feas;
                        inv_QG = (U_real > 0.0) ? (1.0 / static_cast<double>(Q_milli_sum + st.G_m)) : 0.0;
                    }
                }
                feas_steps = 0;
                window_steps = 0;
            }
            if (st.cost <= B) ++feas_steps;

            uint32_t rdraw = rng.next_u32() & 127;
            int op_type = 0;
            if (high_lock_regime) {
                if (rdraw < 12) op_type = 0;       // adj swap
                else if (rdraw < 42) op_type = 1;  // candidate-guided relocate + swap fallback
                else if (rdraw < 60) op_type = 2;  // Or-opt block shift
                else if (rdraw < 92) op_type = 3;  // non-adjacent pair swap
                else if (rdraw < 110) op_type = 4; // equal-length non-adjacent block swap
                else if (rdraw < 120) op_type = 5; // 3-cycle
                else op_type = 6;                  // guided variable-length 3-opt chain splice
            } else {
                if (rdraw < 12) op_type = 0;
                else if (rdraw < 50) op_type = 1;
                else if (rdraw < 82) op_type = 2;
                else if (rdraw < 98) op_type = 3;
                else if (rdraw < 107) op_type = 4;
                else if (rdraw < 114) op_type = 5;
                else op_type = 6;                  // guided variable-length 3-opt chain splice (11%!)
            }

            if (op_type == 0) {
                int k = rng.randint(1, N - 1);
                int u = st.pi[k], v = st.pi[k + 1];
                if (desc[u].test(v) || k + 1 > r[u] || k < l[v]) continue;
                int64_t dC = O[v] * pin[u] - O[u] * pin[v];
                int prev = st.pi[k - 1], nxt = st.pi[k + 2];
                int64_t dG = (getS(prev, v) + getS(v, u) + getS(u, nxt)) -
                             (getS(prev, u) + getS(u, v) + getS(v, nxt));
                int64_t dE = (getR(prev, v) + getR(v, u) + getR(u, nxt)) -
                             (getR(prev, u) + getR(u, v) + getR(v, nxt));
                if (accept_delta(dG, dE, dC)) {
                    st.pi[k] = v;
                    st.pi[k + 1] = u;
                    st.pos[v] = k;
                    st.pos[u] = k + 1;
                    st.prefO[k] = st.prefO[k - 1] + O[v];
                    st.prefP[k] = st.prefP[k - 1] + pin[v];
                    st.cost += dC;
                    st.G_m += dG;
                    st.E_m += dE;
                    st.valid = (st.cost <= B);
                    if (U_real > 0.0) inv_QG = 1.0 / static_cast<double>(Q_milli_sum + st.G_m);
                    if (st.valid) update_global_best(st);
                }
            } else if (op_type == 1) {
                // Bias anchor selection toward worse outgoing edges (2-tournament!)
                int k1 = rng.randint(1, N - 1), k2 = rng.randint(1, N - 1);
                double e1 = inv_QG * getS(st.pi[k1], st.pi[k1 + 1]) - 0.000002 * getR(st.pi[k1], st.pi[k1 + 1]);
                double e2 = inv_QG * getS(st.pi[k2], st.pi[k2 + 1]) - 0.000002 * getR(st.pi[k2], st.pi[k2 + 1]);
                int anchor_u = (e1 <= e2) ? st.pi[k1] : st.pi[k2];
                if ((rng.next_u32() & 3) == 0) anchor_u = rng.randint(1, N);

                int pu = st.pos[anchor_u];
                int mov_u = anchor_u;
                int a = pu;
                int target_b = -1;
                int swap_slot = -1;

                if (cand_out_sz[anchor_u] > 0 && (rng.next_u32() & 3) != 0) {
                    int v = cand_out[anchor_u][rng.randint(0, cand_out_sz[anchor_u] - 1)];
                    int pv = st.pos[v];
                    if (pv == pu + 1) continue;
                    if ((rng.next_u32() & 1) == 0) {
                        mov_u = anchor_u;
                        a = pu;
                        target_b = (pu < pv) ? (pv - 1) : pv;
                        swap_slot = pv - 1;
                    } else {
                        mov_u = v;
                        a = pv;
                        target_b = (pv < pu) ? pu : (pu + 1);
                        swap_slot = pu + 1;
                    }
                }

                int lo, hi;
                calc_prec_bounds(st, mov_u, lo, hi);
                if (lo > hi) continue;

                if (target_b < lo || target_b > hi || target_b == a) {
                    if (swap_slot >= 1 && swap_slot <= N && std::abs(a - swap_slot) >= 2) {
                        if (try_nonadj_pair_swap(a, swap_slot)) continue;
                    }
                    if (lo == hi) continue;
                    target_b = rng.randint(lo, hi);
                    if (target_b == a) continue;
                    swap_slot = -1;
                }

                if (target_b > a) {
                    int last_ok = a;
                    for (int t = a + 1; t <= target_b; ++t) {
                        if (l[st.pi[t]] > t - 1) break;
                        last_ok = t;
                    }
                    if (last_ok < target_b && swap_slot >= 1 && swap_slot <= N && std::abs(a - swap_slot) >= 2) {
                        if (try_nonadj_pair_swap(a, swap_slot)) continue;
                    }
                    if (last_ok <= a) continue;
                    int b = last_ok;
                    int64_t OM = st.prefO[b] - st.prefO[a];
                    int64_t PM = st.prefP[b] - st.prefP[a];
                    int64_t dC = pin[mov_u] * OM - O[mov_u] * PM;
                    int prev = st.pi[a - 1], mL = st.pi[a + 1], mR = st.pi[b], nxt = st.pi[b + 1];
                    int64_t dG = (getS(prev, mL) + getS(mR, mov_u) + getS(mov_u, nxt)) -
                                 (getS(prev, mov_u) + getS(mov_u, mL) + getS(mR, nxt));
                    int64_t dE = (getR(prev, mL) + getR(mR, mov_u) + getR(mov_u, nxt)) -
                                 (getR(prev, mov_u) + getR(mov_u, mL) + getR(mR, nxt));
                    if (accept_delta(dG, dE, dC)) {
                        apply_right_shift(st, a, 1, b, dC, dG, dE);
                        st.valid = (st.cost <= B);
                        if (U_real > 0.0) inv_QG = 1.0 / static_cast<double>(Q_milli_sum + st.G_m);
                        if (st.valid) update_global_best(st);
                    }
                } else {
                    int last_ok = a;
                    for (int t = a - 1; t >= target_b; --t) {
                        if (r[st.pi[t]] < t + 1) break;
                        last_ok = t;
                    }
                    if (last_ok > target_b && swap_slot >= 1 && swap_slot <= N && std::abs(a - swap_slot) >= 2) {
                        if (try_nonadj_pair_swap(a, swap_slot)) continue;
                    }
                    if (last_ok >= a) continue;
                    int b = last_ok;
                    int64_t OM = st.prefO[a - 1] - st.prefO[b - 1];
                    int64_t PM = st.prefP[a - 1] - st.prefP[b - 1];
                    int64_t dC = O[mov_u] * PM - pin[mov_u] * OM;
                    int prev = st.pi[b - 1], mL = st.pi[b], mR = st.pi[a - 1], nxt = st.pi[a + 1];
                    int64_t dG = (getS(prev, mov_u) + getS(mov_u, mL) + getS(mR, nxt)) -
                                 (getS(prev, mL) + getS(mR, mov_u) + getS(mov_u, nxt));
                    int64_t dE = (getR(prev, mov_u) + getR(mov_u, mL) + getR(mR, nxt)) -
                                 (getR(prev, mL) + getR(mR, mov_u) + getR(mov_u, nxt));
                    if (accept_delta(dG, dE, dC)) {
                        apply_left_shift(st, a, 1, b, dC, dG, dE);
                        st.valid = (st.cost <= B);
                        if (U_real > 0.0) inv_QG = 1.0 / static_cast<double>(Q_milli_sum + st.G_m);
                        if (st.valid) update_global_best(st);
                    }
                }
            } else if (op_type == 2) {
                int maxL = std::min(10, N - 1);
                if (maxL < 2) continue;
                int L = rng.randint(2, maxL);
                int a = rng.randint(1, N - L + 1);

                int max_rshift = N - (a + L - 1);
                int max_lshift = a - 1;
                for (int t = 0; t < L; ++t) {
                    int x = st.pi[a + t];
                    max_rshift = std::min(max_rshift, r[x] - (a + t));
                    max_lshift = std::min(max_lshift, (a + t) - l[x]);
                    for (int v : red_out[x]) {
                        int pv = st.pos[v];
                        if (pv >= a + L) max_rshift = std::min(max_rshift, pv - 1 - (a + L - 1));
                    }
                    for (int w : red_in[x]) {
                        int pw = st.pos[w];
                        if (pw <= a - 1) max_lshift = std::min(max_lshift, a - (pw + 1));
                    }
                }
                if (max_rshift <= 0 && max_lshift <= 0) continue;

                bool go_right = (max_rshift > 0) && (max_lshift <= 0 || (rng.next_u32() & 1));
                if (go_right) {
                    int b_lim = a + L - 1 + max_rshift;
                    int b_goal = b_lim;
                    int tail = st.pi[a + L - 1];
                    if (cand_out_sz[tail] > 0 && (rng.next_u32() & 1)) {
                        int v = cand_out[tail][rng.randint(0, cand_out_sz[tail] - 1)];
                        int pv = st.pos[v];
                        if (pv > a + L && pv - 1 <= b_lim) b_goal = pv - 1;
                        else b_goal = rng.randint(a + L, b_lim);
                    } else {
                        b_goal = rng.randint(a + L, b_lim);
                    }
                    int valid_b = a + L - 1;
                    for (int t = a + L; t <= b_goal; ++t) {
                        if (l[st.pi[t]] > t - L) break;
                        valid_b = t;
                    }
                    if (valid_b < a + L) continue;
                    int b = valid_b;
                    int64_t OA = st.prefO[a + L - 1] - st.prefO[a - 1];
                    int64_t PA = st.prefP[a + L - 1] - st.prefP[a - 1];
                    int64_t OM = st.prefO[b] - st.prefO[a + L - 1];
                    int64_t PM = st.prefP[b] - st.prefP[a + L - 1];
                    int64_t dC = PA * OM - OA * PM;
                    int prev = st.pi[a - 1], uL = st.pi[a], uR = st.pi[a + L - 1];
                    int mL = st.pi[a + L], mR = st.pi[b], nxt = st.pi[b + 1];
                    int64_t dG = (getS(prev, mL) + getS(mR, uL) + getS(uR, nxt)) -
                                 (getS(prev, uL) + getS(uR, mL) + getS(mR, nxt));
                    int64_t dE = (getR(prev, mL) + getR(mR, uL) + getR(uR, nxt)) -
                                 (getR(prev, uL) + getR(uR, mL) + getR(mR, nxt));
                    if (accept_delta(dG, dE, dC)) {
                        apply_right_shift(st, a, L, b, dC, dG, dE);
                        st.valid = (st.cost <= B);
                        if (U_real > 0.0) inv_QG = 1.0 / static_cast<double>(Q_milli_sum + st.G_m);
                        if (st.valid) update_global_best(st);
                    }
                } else {
                    int b_lim = a - max_lshift;
                    int b_goal = b_lim;
                    int head = st.pi[a];
                    if (cand_in_sz[head] > 0 && (rng.next_u32() & 1)) {
                        int w = cand_in[head][rng.randint(0, cand_in_sz[head] - 1)];
                        int pw = st.pos[w];
                        if (pw + 1 >= b_lim && pw + 1 <= a - 1) b_goal = pw + 1;
                        else b_goal = rng.randint(b_lim, a - 1);
                    } else {
                        b_goal = rng.randint(b_lim, a - 1);
                    }
                    int valid_b = a;
                    for (int t = a - 1; t >= b_goal; --t) {
                        if (r[st.pi[t]] < t + L) break;
                        valid_b = t;
                    }
                    if (valid_b >= a) continue;
                    int b = valid_b;
                    int64_t OA = st.prefO[a + L - 1] - st.prefO[a - 1];
                    int64_t PA = st.prefP[a + L - 1] - st.prefP[a - 1];
                    int64_t OM = st.prefO[a - 1] - st.prefO[b - 1];
                    int64_t PM = st.prefP[a - 1] - st.prefP[b - 1];
                    int64_t dC = OA * PM - PA * OM;
                    int prev = st.pi[b - 1], mL = st.pi[b], mR = st.pi[a - 1];
                    int uL = st.pi[a], uR = st.pi[a + L - 1], nxt = st.pi[a + L];
                    int64_t dG = (getS(prev, uL) + getS(uR, mL) + getS(mR, nxt)) -
                                 (getS(prev, mL) + getS(mR, uL) + getS(uR, nxt));
                    int64_t dE = (getR(prev, uL) + getR(uR, mL) + getR(mR, nxt)) -
                                 (getR(prev, mL) + getR(mR, uL) + getR(uR, nxt));
                    if (accept_delta(dG, dE, dC)) {
                        apply_left_shift(st, a, L, b, dC, dG, dE);
                        st.valid = (st.cost <= B);
                        if (U_real > 0.0) inv_QG = 1.0 / static_cast<double>(Q_milli_sum + st.G_m);
                        if (st.valid) update_global_best(st);
                    }
                }
            } else if (op_type == 3 && N >= 3) {
                int a = rng.randint(1, N);
                int b = -1;
                if ((rng.next_u32() & 1) && a > 1) {
                    int prev = st.pi[a - 1];
                    if (cand_out_sz[prev] > 0) {
                        int v = cand_out[prev][rng.randint(0, cand_out_sz[prev] - 1)];
                        b = st.pos[v];
                    }
                }
                if (b <= 0 || std::abs(a - b) < 2) {
                    a = rng.randint(1, N - 2);
                    b = rng.randint(a + 2, N);
                }
                try_nonadj_pair_swap(a, b);
            } else if (op_type == 4 && N >= 6) {
                int L = (N >= 10 && (rng.next_u32() & 3) == 0) ? 3 : 2;
                if (2 * L + 1 > N) continue;
                int a = rng.randint(1, N - 2 * L);
                int b = rng.randint(a + L + 1, N - L + 1);

                bool ok = true;
                for (int t = 0; t < L; ++t) {
                    int x = st.pi[a + t], y = st.pi[b + t];
                    if (b + t < l[x] || b + t > r[x] || a + t < l[y] || a + t > r[y]) {
                        ok = false;
                        break;
                    }
                    for (int v : red_out[x]) {
                        int pv = st.pos[v];
                        if (pv >= a + L && pv <= b + L - 1) {
                            ok = false;
                            break;
                        }
                    }
                    if (!ok) break;
                    for (int w : red_in[y]) {
                        int pw = st.pos[w];
                        if (pw >= a && pw <= b - 1) {
                            ok = false;
                            break;
                        }
                    }
                    if (!ok) break;
                }
                if (!ok) continue;

                int64_t OA = st.prefO[a + L - 1] - st.prefO[a - 1];
                int64_t PA = st.prefP[a + L - 1] - st.prefP[a - 1];
                int64_t OB = st.prefO[b + L - 1] - st.prefO[b - 1];
                int64_t PB = st.prefP[b + L - 1] - st.prefP[b - 1];
                int64_t OM = st.prefO[b - 1] - st.prefO[a + L - 1];
                int64_t PM = st.prefP[b - 1] - st.prefP[a + L - 1];
                int64_t dC = (OB - OA) * PM + OM * (PA - PB) + (OB * PA - OA * PB);

                int pa = st.pi[a - 1], aL = st.pi[a], aR = st.pi[a + L - 1], na = st.pi[a + L];
                int pb = st.pi[b - 1], bL = st.pi[b], bR = st.pi[b + L - 1], nb = st.pi[b + L];
                int64_t dG = (getS(pa, bL) + getS(bR, na) + getS(pb, aL) + getS(aR, nb)) -
                             (getS(pa, aL) + getS(aR, na) + getS(pb, bL) + getS(bR, nb));
                int64_t dE = (getR(pa, bL) + getR(bR, na) + getR(pb, aL) + getR(aR, nb)) -
                             (getR(pa, aL) + getR(aR, na) + getR(pb, bL) + getR(bR, nb));

                if (accept_delta(dG, dE, dC)) {
                    apply_block_swap(st, a, b, L, dC, dG, dE);
                    st.valid = (st.cost <= B);
                    if (U_real > 0.0) inv_QG = 1.0 / static_cast<double>(Q_milli_sum + st.G_m);
                    if (st.valid) update_global_best(st);
                }
            } else if (op_type == 5 && N >= 7) {
                int p1 = rng.randint(1, N - 4);
                int p2 = rng.randint(p1 + 2, N - 2);
                int p3 = rng.randint(p2 + 2, N);
                int x1 = st.pi[p1], x2 = st.pi[p2], x3 = st.pi[p3];

                int y1, y2, y3;
                if (rng.next_u32() & 1) {
                    y1 = x2; y2 = x3; y3 = x1;
                } else {
                    y1 = x3; y2 = x1; y3 = x2;
                }
                if (p1 < l[y1] || p1 > r[y1] || p2 < l[y2] || p2 > r[y2] || p3 < l[y3] || p3 > r[y3]) continue;
                if (desc[y2].test(y1) || desc[y3].test(y1) || desc[y3].test(y2)) continue;

                auto ok_fixed = [&](int u, int target_p) -> bool {
                    for (int w : red_in[u]) {
                        if (w == x1 || w == x2 || w == x3) continue;
                        if (st.pos[w] >= target_p) return false;
                    }
                    for (int v : red_out[u]) {
                        if (v == x1 || v == x2 || v == x3) continue;
                        if (st.pos[v] <= target_p) return false;
                    }
                    return true;
                };
                if (!ok_fixed(y1, p1) || !ok_fixed(y2, p2) || !ok_fixed(y3, p3)) continue;

                int64_t OM1 = st.prefO[p2 - 1] - st.prefO[p1];
                int64_t PM1 = st.prefP[p2 - 1] - st.prefP[p1];
                int64_t OM2 = st.prefO[p3 - 1] - st.prefO[p2];
                int64_t PM2 = st.prefP[p3 - 1] - st.prefP[p2];

                auto c3 = [&](int z1, int z2, int z3) -> int64_t {
                    return O[z1] * (PM1 + pin[z2] + PM2 + pin[z3]) +
                           OM1 * (pin[z2] + pin[z3]) +
                           O[z2] * (PM2 + pin[z3]) +
                           OM2 * pin[z3];
                };
                int64_t dC = c3(y1, y2, y3) - c3(x1, x2, x3);

                int l1 = st.pi[p1 - 1], r1 = st.pi[p1 + 1];
                int l2 = st.pi[p2 - 1], r2 = st.pi[p2 + 1];
                int l3 = st.pi[p3 - 1], r3 = st.pi[p3 + 1];
                int64_t dG = (getS(l1, y1) + getS(y1, r1) + getS(l2, y2) + getS(y2, r2) + getS(l3, y3) + getS(y3, r3)) -
                             (getS(l1, x1) + getS(x1, r1) + getS(l2, x2) + getS(x2, r2) + getS(l3, x3) + getS(x3, r3));
                int64_t dE = (getR(l1, y1) + getR(y1, r1) + getR(l2, y2) + getR(y2, r2) + getR(l3, y3) + getR(y3, r3)) -
                             (getR(l1, x1) + getR(x1, r1) + getR(l2, x2) + getR(x2, r2) + getR(l3, x3) + getR(x3, r3));

                if (accept_delta(dG, dE, dC)) {
                    apply_3cycle(st, p1, p2, p3, y1, y2, y3, dC, dG, dE);
                    st.valid = (st.cost <= B);
                    if (U_real > 0.0) inv_QG = 1.0 / static_cast<double>(Q_milli_sum + st.G_m);
                    if (st.valid) update_global_best(st);
                }
            } else if (op_type == 6 && N >= 6) {
                // Op6: Guided Bad-Edge Variable-Length 3-Opt Chain Splicing (A | B | C | D -> A | C | B | D)
                // Pick Cut 1 (c1) via 3-tournament for worst edge!
                int c1 = rng.randint(1, N - 2);
                double worst_e = inv_QG * getS(st.pi[c1], st.pi[c1 + 1]) - 0.000002 * getR(st.pi[c1], st.pi[c1 + 1]);
                for (int tr = 0; tr < 2; ++tr) {
                    int ck = rng.randint(1, N - 2);
                    double ek = inv_QG * getS(st.pi[ck], st.pi[ck + 1]) - 0.000002 * getR(st.pi[ck], st.pi[ck + 1]);
                    if (ek < worst_e) {
                        worst_e = ek;
                        c1 = ck;
                    }
                }
                int u1 = st.pi[c1];
                if (cand_out_sz[u1] == 0) continue;
                int v = cand_out[u1][rng.randint(0, cand_out_sz[u1] - 1)];
                int pv = st.pos[v];
                if (pv <= c1 + 1) continue;  // Here v = pi[c2 + 1] with c2 = pv - 1 > c1

                int c2 = pv - 1;
                int LB = c2 - c1;
                if (LB > 48) continue;  // Keep B check fast

                // Compute max allowed LC (right shift of B) from B's own [l, r] and red_out
                int max_LC = N - c2;
                for (int p = c1 + 1; p <= c2; ++p) {
                    int x = st.pi[p];
                    max_LC = std::min(max_LC, r[x] - p);
                    for (int y : red_out[x]) {
                        if (st.pos[y] > c2) max_LC = std::min(max_LC, st.pos[y] - 1 - c2);
                    }
                }
                if (max_LC <= 0) continue;

                // Scan c3 = c2 + 1 .. min(c2 + max_LC, c2 + 36), stopping if pi[c3] cannot shift left by LB,
                // and pick the BEST 3-opt cut c3 (which naturally stops right at the end of v's good chain!)
                int lim_c3 = std::min(c2 + max_LC, c2 + 36);
                int best_c3 = -1;
                double best_dF = -1e30;
                int64_t best_dC = 0, best_dG = 0, best_dE = 0;

                int64_t OB = st.prefO[c2] - st.prefO[c1];
                int64_t PB = st.prefP[c2] - st.prefP[c1];
                int b_head = st.pi[c1 + 1], b_tail = st.pi[c2], c_head = v;

                for (int c3 = c2 + 1; c3 <= lim_c3; ++c3) {
                    if (l[st.pi[c3]] > c3 - LB) break;
                    int64_t OC = st.prefO[c3] - st.prefO[c2];
                    int64_t PC = st.prefP[c3] - st.prefP[c2];
                    int64_t dC = PB * OC - OB * PC;
                    if (!allow_oscillation && st.cost + dC > B) continue;

                    int c_tail = st.pi[c3], d_head = st.pi[c3 + 1];
                    int64_t dG = (getS(u1, c_head) + getS(c_tail, b_head) + getS(b_tail, d_head)) -
                                 (getS(u1, b_head) + getS(b_tail, c_head) + getS(c_tail, d_head));
                    int64_t dE = (getR(u1, c_head) + getR(c_tail, b_head) + getR(b_tail, d_head)) -
                                 (getR(u1, b_head) + getR(b_tail, c_head) + getR(c_tail, d_head));
                    double dF = fast_delta_obj(dG, dE, dC) - (calc_pen(st.cost + dC) - calc_pen(st.cost));
                    if (dF > best_dF) {
                        best_dF = dF;
                        best_c3 = c3;
                        best_dC = dC;
                        best_dG = dG;
                        best_dE = dE;
                    }
                }

                if (best_c3 != -1 && ((best_dF >= 0.0) || (best_dF > temp * neg_log_u[(log_u_idx++) & 65535]))) {
                    apply_right_shift(st, c1 + 1, LB, best_c3, best_dC, best_dG, best_dE);
                    st.valid = (st.cost <= B);
                    if (U_real > 0.0) inv_QG = 1.0 / static_cast<double>(Q_milli_sum + st.G_m);
                    if (st.valid) update_global_best(st);
                }
            }
        }
    }

    bool optimize_slots_dp(State& st, const int* slots, int K, bool pure_min_cost) {
        if (K <= 1 || K > 18) return false;

        int nodes[20];
        Bit512 S_mask;
        bool is_active_pos[MAXN]{};
        for (int i = 0; i < K; ++i) {
            int p = slots[i];
            nodes[i] = st.pi[p];
            S_mask.set(nodes[i]);
            is_active_pos[p] = true;
        }

        int fix_lo[20], fix_hi[20];
        uint32_t local_pred[20]{};
        for (int i = 0; i < K; ++i) {
            int u = nodes[i];
            int lo = l[u], hi = r[u];
            for (int w = 0; w < 8; ++w) {
                uint64_t m = anc[u].w[w] & ~S_mask.w[w];
                while (m) {
                    int bit = std::countr_zero(m);
                    int x = (w << 6) + bit;
                    if (x >= 1 && x <= N && st.pos[x] + 1 > lo) lo = st.pos[x] + 1;
                    m &= m - 1;
                }
            }
            for (int w = 0; w < 8; ++w) {
                uint64_t m = desc[u].w[w] & ~S_mask.w[w];
                while (m) {
                    int bit = std::countr_zero(m);
                    int y = (w << 6) + bit;
                    if (y >= 1 && y <= N && st.pos[y] - 1 < hi) hi = st.pos[y] - 1;
                    m &= m - 1;
                }
            }
            fix_lo[i] = lo;
            fix_hi[i] = hi;
            for (int j = 0; j < K; ++j) {
                if (i != j && anc[u].test(nodes[j])) local_pred[i] |= (1U << j);
            }
        }

        int64_t fix_prefO[MAXN]{}, fix_sufP[MAXN]{};
        for (int p = 1; p <= N; ++p) {
            fix_prefO[p] = fix_prefO[p - 1] + (is_active_pos[p] ? 0 : O[st.pi[p]]);
        }
        for (int p = N; p >= 1; --p) {
            fix_sufP[p] = fix_sufP[p + 1] + (is_active_pos[p] ? 0 : pin[st.pi[p]]);
        }

        int64_t c_fix[20][20]{};
        uint32_t valid_slot_mask[20]{};
        for (int step = 0; step < K; ++step) {
            int p = slots[step];
            int64_t fO = fix_prefO[p - 1];
            int64_t fP = fix_sufP[p + 1];
            for (int i = 0; i < K; ++i) {
                int u = nodes[i];
                c_fix[i][step] = pin[u] * fO + O[u] * fP;
                if (fix_lo[i] <= p && p <= fix_hi[i]) valid_slot_mask[step] |= (1U << i);
            }
        }

        int64_t old_sub_cost = 0, run_O = 0;
        int64_t old_sub_G = 0, old_sub_E = 0;
        for (int step = 0; step < K; ++step) {
            int u = nodes[step];
            int p = slots[step];
            old_sub_cost += c_fix[step][step] + pin[u] * run_O;
            run_O += O[u];

            if (step == 0 || slots[step] > slots[step - 1] + 1) {
                int fl = st.pi[p - 1];
                old_sub_G += getS(fl, u);
                old_sub_E += getR(fl, u);
            } else {
                int ul = nodes[step - 1];
                old_sub_G += getS(ul, u);
                old_sub_E += getR(ul, u);
            }
            if (step == K - 1 || slots[step + 1] > p + 1) {
                int fr = st.pi[p + 1];
                old_sub_G += getS(u, fr);
                old_sub_E += getR(u, fr);
            }
        }

        if (!pure_min_cost && st.cost > B) pure_min_cost = true;
        double alpha = (U_real > 0.0) ? (1.0 / static_cast<double>(Q_milli_sum + st.G_m)) : 0.0;

        struct DPNode {
            uint32_t mask;
            int8_t last;
            double score;
            int64_t sub_cost;
            int64_t sumO;
            int32_t prev_idx;
        };

        const double gammas_normal[] = {inv_B, inv_B * 3.5, inv_B * 20.0, inv_B * 120.0};
        int num_g = pure_min_cost ? 1 : (tight_budget_regime ? 4 : 1);

        static constexpr int BEAM_CAP = 2048;
        std::vector<std::vector<DPNode>> layers(K);

        static constexpr uint32_t HT_SZ = 1 << 17;
        static uint64_t ht_key[HT_SZ];
        static int32_t ht_val[HT_SZ];
        static uint32_t ht_ver[HT_SZ]{};
        static uint32_t cur_ver = 1;

        bool improved = false;
        int best_order[20]{};
        double best_exact_obj = exact_log_obj(st.G_m, st.E_m, st.cost);
        int64_t best_new_cost = st.cost;

        for (int gi = 0; gi < num_g; ++gi) {
            if (timer.elapsed() >= HARD_DEADLINE_SEC) break;
            double gamma = pure_min_cost ? 1.0 : gammas_normal[gi];
            double w_alpha = pure_min_cost ? 0.0 : alpha;
            double w_beta = pure_min_cost ? 0.0 : 0.000002;

            for (int step = 0; step < K; ++step) layers[step].clear();

            int p0 = slots[0];
            int fl0 = st.pi[p0 - 1];
            bool gap_right0 = (K == 1 || slots[1] > p0 + 1);
            int fr0 = gap_right0 ? st.pi[p0 + 1] : 0;

            for (int i = 0; i < K; ++i) {
                if (local_pred[i] != 0 || !(valid_slot_mask[0] & (1U << i))) continue;
                int u = nodes[i];
                int64_t scost = c_fix[i][0];
                double sc = -gamma * static_cast<double>(scost);
                sc += w_alpha * getS(fl0, u) - w_beta * getR(fl0, u);
                if (gap_right0) sc += w_alpha * getS(u, fr0) - w_beta * getR(u, fr0);
                layers[0].push_back({1U << i, static_cast<int8_t>(i), sc, scost, O[u], -1});
            }

            for (int step = 1; step < K; ++step) {
                auto& prev_layer = layers[step - 1];
                if (prev_layer.empty()) break;

                if (static_cast<int>(prev_layer.size()) > BEAM_CAP) {
                    std::nth_element(prev_layer.begin(), prev_layer.begin() + BEAM_CAP, prev_layer.end(),
                                     [](const DPNode& a, const DPNode& b) { return a.score > b.score; });
                    prev_layer.resize(BEAM_CAP);
                }

                auto& cur_layer = layers[step];
                cur_layer.reserve(std::min<size_t>(BEAM_CAP * 2, prev_layer.size() * 4));
                ++cur_ver;
                if (cur_ver == 0) {
                    std::memset(ht_ver, 0, sizeof(ht_ver));
                    cur_ver = 1;
                }

                int p = slots[step];
                bool gap_left = (p > slots[step - 1] + 1);
                bool gap_right = (step == K - 1 || slots[step + 1] > p + 1);
                int fl = gap_left ? st.pi[p - 1] : 0;
                int fr = gap_right ? st.pi[p + 1] : 0;
                uint32_t vmask = valid_slot_mask[step];

                for (int pidx = 0; pidx < static_cast<int>(prev_layer.size()); ++pidx) {
                    const DPNode pn = prev_layer[pidx];
                    uint32_t cand = (((1U << K) - 1U) ^ pn.mask) & vmask;
                    int u_prev = nodes[pn.last];

                    while (cand) {
                        int nxt = std::countr_zero(cand);
                        cand &= cand - 1;
                        if ((local_pred[nxt] & pn.mask) != local_pred[nxt]) continue;

                        int u_nxt = nodes[nxt];
                        int64_t step_c = c_fix[nxt][step] + pin[u_nxt] * pn.sumO;
                        int64_t ncost = pn.sub_cost + step_c;
                        double sc = pn.score - gamma * static_cast<double>(step_c);
                        if (gap_left) sc += w_alpha * getS(fl, u_nxt) - w_beta * getR(fl, u_nxt);
                        else sc += w_alpha * getS(u_prev, u_nxt) - w_beta * getR(u_prev, u_nxt);
                        if (gap_right) sc += w_alpha * getS(u_nxt, fr) - w_beta * getR(u_nxt, fr);

                        uint32_t nmask = pn.mask | (1U << nxt);
                        uint64_t key_last = gap_right ? 0ULL : static_cast<uint64_t>(nxt);
                        uint64_t full_key = (static_cast<uint64_t>(nmask) << 5) | key_last;
                        uint32_t h = static_cast<uint32_t>((full_key * 11400714819323198485ULL) >> 47);
                        while (ht_ver[h] == cur_ver && ht_key[h] != full_key) {
                            h = (h + 1) & (HT_SZ - 1);
                        }
                        if (ht_ver[h] != cur_ver) {
                            if (cur_layer.size() >= (HT_SZ >> 1)) continue;
                            ht_ver[h] = cur_ver;
                            ht_key[h] = full_key;
                            ht_val[h] = static_cast<int32_t>(cur_layer.size());
                            cur_layer.push_back({nmask, static_cast<int8_t>(nxt), sc, ncost, pn.sumO + O[u_nxt], pidx});
                        } else {
                            auto& ex = cur_layer[ht_val[h]];
                            if (sc > ex.score) {
                                ex.score = sc;
                                ex.last = static_cast<int8_t>(nxt);
                                ex.sub_cost = ncost;
                                ex.prev_idx = pidx;
                            }
                        }
                    }
                }
            }

            const auto& final_layer = layers[K - 1];
            for (int fidx = 0; fidx < static_cast<int>(final_layer.size()); ++fidx) {
                const auto& fn = final_layer[fidx];
                int64_t total_cost = st.cost - old_sub_cost + fn.sub_cost;
                if (!pure_min_cost && total_cost > B) continue;

                int ord[20];
                int cur_i = fidx;
                for (int s = K - 1; s >= 0; --s) {
                    ord[s] = nodes[layers[s][cur_i].last];
                    cur_i = layers[s][cur_i].prev_idx;
                }

                int64_t n_sub_G = 0, n_sub_E = 0;
                for (int s = 0; s < K; ++s) {
                    int u = ord[s];
                    int p = slots[s];
                    if (s == 0 || slots[s] > slots[s - 1] + 1) {
                        int fl = st.pi[p - 1];
                        n_sub_G += getS(fl, u);
                        n_sub_E += getR(fl, u);
                    } else {
                        int ul = ord[s - 1];
                        n_sub_G += getS(ul, u);
                        n_sub_E += getR(ul, u);
                    }
                    if (s == K - 1 || slots[s + 1] > p + 1) {
                        int fr = st.pi[p + 1];
                        n_sub_G += getS(u, fr);
                        n_sub_E += getR(u, fr);
                    }
                }

                int64_t total_G = st.G_m - old_sub_G + n_sub_G;
                int64_t total_E = st.E_m - old_sub_E + n_sub_E;

                if (pure_min_cost) {
                    if (total_cost < best_new_cost) {
                        best_new_cost = total_cost;
                        for (int i = 0; i < K; ++i) best_order[i] = ord[i];
                        improved = true;
                    }
                } else {
                    double obj = exact_log_obj(total_G, total_E, total_cost);
                    if (obj > best_exact_obj + 1e-13) {
                        best_exact_obj = obj;
                        best_new_cost = total_cost;
                        for (int i = 0; i < K; ++i) best_order[i] = ord[i];
                        improved = true;
                    }
                }
            }
            if (!pure_min_cost && gi == 0 && improved) break;
        }

        if (improved) {
            for (int i = 0; i < K; ++i) {
                st.pi[slots[i]] = best_order[i];
                st.pos[best_order[i]] = slots[i];
            }
            eval_full(st);
            if (st.valid) update_global_best(st);
        }
        return improved;
    }

    bool optimize_contiguous_dp(State& st, int L, int K, bool pure_min_cost) {
        if (K <= 1 || L < 1 || L + K - 1 > N) return false;
        int slots[20];
        for (int i = 0; i < K; ++i) slots[i] = L + i;
        return optimize_slots_dp(st, slots, K, pure_min_cost);
    }

    bool optimize_movable_window_dp(State& st, int start_p, int targetK) {
        int slots[20];
        int K = 0;
        for (int p = start_p; p <= N && K < targetK; ++p) {
            int u = st.pi[p];
            if (l[u] < r[u]) slots[K++] = p;
        }
        if (K < 2) return false;
        return optimize_slots_dp(st, slots, K, false);
    }

    bool optimize_antichain_lap(State& st, int parity_mode) {
        if (N < 6 || timer.elapsed() >= HARD_DEADLINE_SEC) return false;

        std::vector<int> cand_slots;
        cand_slots.reserve(N / 2 + 1);
        if (parity_mode == 0) {
            for (int p = 1; p <= N; p += 2) cand_slots.push_back(p);
        } else if (parity_mode == 1) {
            for (int p = 2; p <= N; p += 2) cand_slots.push_back(p);
        } else {
            int p = rng.randint(1, 2);
            while (p <= N) {
                cand_slots.push_back(p);
                p += rng.randint(2, 4);
            }
        }
        for (int i = static_cast<int>(cand_slots.size()) - 1; i > 0; --i) {
            std::swap(cand_slots[i], cand_slots[rng.randint(0, i)]);
        }

        Bit512 S_mask;
        std::vector<int> slots;
        slots.reserve(112);
        for (int p : cand_slots) {
            int u = st.pi[p];
            if (l[u] == r[u]) continue;
            if (!anc[u].intersects(S_mask) && !desc[u].intersects(S_mask)) {
                S_mask.set(u);
                slots.push_back(p);
                if (slots.size() >= 108) break;
            }
        }
        int K = static_cast<int>(slots.size());
        if (K < 3) return false;
        std::sort(slots.begin(), slots.end());

        std::vector<int> agents(K);
        for (int i = 0; i < K; ++i) agents[i] = st.pi[slots[i]];

        std::vector<int> fix_lo(K), fix_hi(K);
        for (int i = 0; i < K; ++i) {
            int u = agents[i];
            int lo = l[u], hi = r[u];
            for (int w = 0; w < 8; ++w) {
                uint64_t m = anc[u].w[w] & ~S_mask.w[w];
                while (m) {
                    int bit = std::countr_zero(m);
                    int x = (w << 6) + bit;
                    if (x >= 1 && x <= N && st.pos[x] + 1 > lo) lo = st.pos[x] + 1;
                    m &= m - 1;
                }
            }
            for (int w = 0; w < 8; ++w) {
                uint64_t m = desc[u].w[w] & ~S_mask.w[w];
                while (m) {
                    int bit = std::countr_zero(m);
                    int y = (w << 6) + bit;
                    if (y >= 1 && y <= N && st.pos[y] - 1 < hi) hi = st.pos[y] - 1;
                    m &= m - 1;
                }
            }
            fix_lo[i] = lo;
            fix_hi[i] = hi;
        }

        double alpha = (U_real > 0.0) ? (1.0 / static_cast<double>(Q_milli_sum + st.G_m)) : 0.0;
        int64_t totalP = st.prefP[N];
        static constexpr double BIG = 1e12;
        std::vector<double> mat((K + 1) * (K + 1), BIG);

        for (int i = 0; i < K; ++i) {
            int u = agents[i];
            for (int j = 0; j < K; ++j) {
                int p = slots[j];
                if (p < fix_lo[i] || p > fix_hi[i]) continue;
                int left = st.pi[p - 1];
                int right = st.pi[p + 1];
                double edge_gain = alpha * (getS(left, u) + getS(u, right)) -
                                   0.000002 * (getR(left, u) + getR(u, right));
                int64_t preO_excl = st.prefO[p - 1];
                int64_t sufP_excl = totalP - st.prefP[p];
                double c_term = static_cast<double>(pin[u] * preO_excl + O[u] * sufP_excl) * inv_B;
                mat[(i + 1) * (K + 1) + (j + 1)] = -(edge_gain - c_term);
            }
        }

        std::vector<double> u_pot(K + 1, 0.0), v_pot(K + 1, 0.0);
        std::vector<int> p_match(K + 1, 0), way(K + 1, 0);
        for (int i = 1; i <= K; ++i) {
            p_match[0] = i;
            int j0 = 0;
            std::vector<double> minv(K + 1, 1e30);
            std::vector<char> used(K + 1, 0);
            do {
                used[j0] = 1;
                int i0 = p_match[j0], j1 = 0;
                double delta = 1e30;
                for (int j = 1; j <= K; ++j) {
                    if (!used[j]) {
                        double cur = mat[i0 * (K + 1) + j] - u_pot[i0] - v_pot[j];
                        if (cur < minv[j]) {
                            minv[j] = cur;
                            way[j] = j0;
                        }
                        if (minv[j] < delta) {
                            delta = minv[j];
                            j1 = j;
                        }
                    }
                }
                for (int j = 0; j <= K; ++j) {
                    if (used[j]) {
                        u_pot[p_match[j]] += delta;
                        v_pot[j] -= delta;
                    } else {
                        minv[j] -= delta;
                    }
                }
                j0 = j1;
            } while (p_match[j0] != 0);
            do {
                int j1 = way[j0];
                p_match[j0] = p_match[j1];
                j0 = j1;
            } while (j0);
        }

        std::vector<int> agent_to_slot(K, -1);
        for (int j = 1; j <= K; ++j) {
            if (p_match[j] >= 1 && p_match[j] <= K) agent_to_slot[p_match[j] - 1] = j - 1;
        }

        std::vector<char> vis(K, 0);
        bool any_applied = false;
        for (int i = 0; i < K; ++i) {
            if (vis[i] || agent_to_slot[i] == i || agent_to_slot[i] < 0) {
                vis[i] = 1;
                continue;
            }
            std::vector<int> cyc;
            int cur = i;
            bool bad = false;
            while (!vis[cur]) {
                vis[cur] = 1;
                cyc.push_back(cur);
                cur = agent_to_slot[cur];
                if (cur < 0) {
                    bad = true;
                    break;
                }
                int slot_p = slots[agent_to_slot[cyc.back()]];
                if (slot_p < fix_lo[cyc.back()] || slot_p > fix_hi[cyc.back()]) bad = true;
            }
            if (bad || cyc.size() <= 1) continue;

            State cand = st;
            for (int idx : cyc) cand.pi[slots[agent_to_slot[idx]]] = agents[idx];
            eval_full(cand);
            if (cand.valid &&
                exact_log_obj(cand.G_m, cand.E_m, cand.cost) > exact_log_obj(st.G_m, st.E_m, st.cost) + 1e-13) {
                st = cand;
                update_global_best(st);
                any_applied = true;
            }
        }
        return any_applied;
    }

    bool run_vnd_polish(State& st) {
        if (N <= 1) return false;
        bool any_imp = false;
        for (int pass = 0; pass < 3; ++pass) {
            if (timer.elapsed() >= HARD_DEADLINE_SEC) break;
            bool imp = false;
            double base_obj = exact_log_obj(st.G_m, st.E_m, st.cost);

            for (int L = 1; L <= std::min(4, N - 1); ++L) {
                if (timer.elapsed() >= HARD_DEADLINE_SEC) break;
                for (int a = 1; a <= N - L + 1; ++a) {
                    int max_rshift = N - (a + L - 1);
                    int max_lshift = a - 1;
                    for (int t = 0; t < L; ++t) {
                        int x = st.pi[a + t];
                        max_rshift = std::min(max_rshift, r[x] - (a + t));
                        max_lshift = std::min(max_lshift, (a + t) - l[x]);
                        for (int v : red_out[x]) {
                            if (st.pos[v] >= a + L) max_rshift = std::min(max_rshift, st.pos[v] - 1 - (a + L - 1));
                        }
                        for (int w : red_in[x]) {
                            if (st.pos[w] <= a - 1) max_lshift = std::min(max_lshift, a - (st.pos[w] + 1));
                        }
                    }

                    int64_t OA = st.prefO[a + L - 1] - st.prefO[a - 1];
                    int64_t PA = st.prefP[a + L - 1] - st.prefP[a - 1];
                    int best_b = -1;
                    bool best_right = true;
                    int64_t best_dC = 0, best_dG = 0, best_dE = 0;
                    double best_obj = base_obj;

                    int prev_a = st.pi[a - 1], uL = st.pi[a], uR = st.pi[a + L - 1];
                    if (max_rshift > 0) {
                        int mL = st.pi[a + L];
                        for (int b = a + L; b <= a + L - 1 + max_rshift; ++b) {
                            if (l[st.pi[b]] > b - L) break;
                            int64_t OM = st.prefO[b] - st.prefO[a + L - 1];
                            int64_t PM = st.prefP[b] - st.prefP[a + L - 1];
                            int64_t dC = PA * OM - OA * PM;
                            if (st.cost + dC > B) continue;
                            int mR = st.pi[b], nxt = st.pi[b + 1];
                            int64_t dG = (getS(prev_a, mL) + getS(mR, uL) + getS(uR, nxt)) -
                                         (getS(prev_a, uL) + getS(uR, mL) + getS(mR, nxt));
                            int64_t dE = (getR(prev_a, mL) + getR(mR, uL) + getR(uR, nxt)) -
                                         (getR(prev_a, uL) + getR(uR, mL) + getR(mR, nxt));
                            double obj = exact_log_obj(st.G_m + dG, st.E_m + dE, st.cost + dC);
                            if (obj > best_obj + 1e-13) {
                                best_obj = obj;
                                best_b = b;
                                best_right = true;
                                best_dC = dC;
                                best_dG = dG;
                                best_dE = dE;
                            }
                        }
                    }
                    if (max_lshift > 0) {
                        int mR = st.pi[a - 1], nxt_a = st.pi[a + L];
                        for (int b = a - 1; b >= a - max_lshift; --b) {
                            if (r[st.pi[b]] < b + L) break;
                            int64_t OM = st.prefO[a - 1] - st.prefO[b - 1];
                            int64_t PM = st.prefP[a - 1] - st.prefP[b - 1];
                            int64_t dC = OA * PM - PA * OM;
                            if (st.cost + dC > B) continue;
                            int prev = st.pi[b - 1], mL = st.pi[b];
                            int64_t dG = (getS(prev, uL) + getS(uR, mL) + getS(mR, nxt_a)) -
                                         (getS(prev, mL) + getS(mR, uL) + getS(uR, nxt_a));
                            int64_t dE = (getR(prev, uL) + getR(uR, mL) + getR(mR, nxt_a)) -
                                         (getR(prev, mL) + getR(mR, uL) + getR(uR, nxt_a));
                            double obj = exact_log_obj(st.G_m + dG, st.E_m + dE, st.cost + dC);
                            if (obj > best_obj + 1e-13) {
                                best_obj = obj;
                                best_b = b;
                                best_right = false;
                                best_dC = dC;
                                best_dG = dG;
                                best_dE = dE;
                            }
                        }
                    }

                    if (best_b != -1) {
                        if (best_right) apply_right_shift(st, a, L, best_b, best_dC, best_dG, best_dE);
                        else apply_left_shift(st, a, L, best_b, best_dC, best_dG, best_dE);
                        st.valid = (st.cost <= B);
                        base_obj = best_obj;
                        update_global_best(st);
                        imp = true;
                        any_imp = true;
                    }
                }
            }

            if (timer.elapsed() < HARD_DEADLINE_SEC) {
                int lo_arr[MAXN], hi_arr[MAXN];
                for (int i = 1; i <= N; ++i) calc_prec_bounds(st, i, lo_arr[i], hi_arr[i]);
                for (int a = 1; a <= N - 2; ++a) {
                    if ((a & 31) == 0 && timer.elapsed() >= HARD_DEADLINE_SEC) break;
                    int u = st.pi[a];
                    int lim = std::min(N, hi_arr[u]);
                    for (int b = std::max(a + 2, l[u]); b <= lim; ++b) {
                        int v = st.pi[b];
                        if (a < lo_arr[v] || a > hi_arr[v]) continue;
                        int64_t OM = st.prefO[b - 1] - st.prefO[a];
                        int64_t PM = st.prefP[b - 1] - st.prefP[a];
                        int64_t dC = (O[v] - O[u]) * PM + OM * (pin[u] - pin[v]) + (O[v] * pin[u] - O[u] * pin[v]);
                        if (st.cost + dC > B) continue;
                        int pa = st.pi[a - 1], na = st.pi[a + 1], pb = st.pi[b - 1], nb = st.pi[b + 1];
                        int64_t dG = (getS(pa, v) + getS(v, na) + getS(pb, u) + getS(u, nb)) -
                                     (getS(pa, u) + getS(u, na) + getS(pb, v) + getS(v, nb));
                        int64_t dE = (getR(pa, v) + getR(v, na) + getR(pb, u) + getR(u, nb)) -
                                     (getR(pa, u) + getR(u, na) + getR(pb, v) + getR(v, nb));
                        double obj = exact_log_obj(st.G_m + dG, st.E_m + dE, st.cost + dC);
                        if (obj > base_obj + 1e-13) {
                            apply_block_swap(st, a, b, 1, dC, dG, dE);
                            st.valid = (st.cost <= B);
                            base_obj = obj;
                            update_global_best(st);
                            calc_prec_bounds(st, u, lo_arr[u], hi_arr[u]);
                            calc_prec_bounds(st, v, lo_arr[v], hi_arr[v]);
                            imp = true;
                            any_imp = true;
                            break;
                        }
                    }
                }
            }

            if (!imp) break;
        }
        return any_imp;
    }

    void perturb_state(State& st, int strength) {
        if (N <= 4) return;
        for (int s = 0; s < strength; ++s) {
            for (int tries = 0; tries < 30; ++tries) {
                int a = rng.randint(1, N - 2);
                int b = rng.randint(a + 2, std::min(N, a + std::max(4, N / 3)));
                int u = st.pi[a], v = st.pi[b];
                int lo_u, hi_u, lo_v, hi_v;
                calc_prec_bounds(st, u, lo_u, hi_u);
                if (b < lo_u || b > hi_u) continue;
                calc_prec_bounds(st, v, lo_v, hi_v);
                if (a < lo_v || a > hi_v) continue;
                int64_t OM = st.prefO[b - 1] - st.prefO[a];
                int64_t PM = st.prefP[b - 1] - st.prefP[a];
                int64_t dC = (O[v] - O[u]) * PM + OM * (pin[u] - pin[v]) + (O[v] * pin[u] - O[u] * pin[v]);
                if (st.cost + dC > B) continue;
                int pa = st.pi[a - 1], na = st.pi[a + 1], pb = st.pi[b - 1], nb = st.pi[b + 1];
                int64_t dG = (getS(pa, v) + getS(v, na) + getS(pb, u) + getS(u, nb)) -
                             (getS(pa, u) + getS(u, na) + getS(pb, v) + getS(v, nb));
                int64_t dE = (getR(pa, v) + getR(v, na) + getR(pb, u) + getR(u, nb)) -
                             (getR(pa, u) + getR(u, na) + getR(pb, v) + getR(v, nb));
                apply_block_swap(st, a, b, 1, dC, dG, dE);
                st.valid = (st.cost <= B);
                break;
            }
        }
    }

    void run_two_chain_burst(State& st, int num_calls) {
        const int modes[] = {4, 2, 0, 3, 4, 2, 1, 4};
        for (int c = 0; c < num_calls && timer.elapsed() < HARD_DEADLINE_SEC; ++c) {
            optimize_two_chain_dp(st, modes[c & 7], false);
        }
    }

    void run_exact_polish_pass(State& fin, int round_id) {
        if (timer.elapsed() >= HARD_DEADLINE_SEC) return;

        // 0. Fast O(N^2) Two-Chain Interleaving DP across 6 high-yield colorings
        run_two_chain_burst(fin, 6);

        // 1. Contiguous sliding-window DP (K = 14)
        int winK = std::min(N, 14);
        int stride = std::max(1, winK / 2);
        int offset = (round_id % 2) * std::max(1, stride / 2);
        for (int L = 1 + offset; L + winK - 1 <= N; L += stride) {
            if (timer.elapsed() >= HARD_DEADLINE_SEC) return;
            optimize_contiguous_dp(fin, L, winK, false);
        }

        // 2. Barrier-skipping movable-slot DP (K = 15)
        if (lock_ratio > 0.0 && timer.elapsed() < HARD_DEADLINE_SEC) {
            int movK = std::min(N, 15);
            for (int L = 1 + offset; L <= N; L += std::max(4, movK / 2)) {
                if (timer.elapsed() >= HARD_DEADLINE_SEC) return;
                optimize_movable_window_dp(fin, L, movK);
            }
        }

        // 3. Non-adjacent Antichain Hungarian LAP + cycle decomposition
        if (timer.elapsed() < HARD_DEADLINE_SEC) {
            optimize_antichain_lap(fin, round_id % 3);
        }

        // 4. Deterministic VND sweep + Two-Chain polish
        if (timer.elapsed() < HARD_DEADLINE_SEC) {
            run_vnd_polish(fin);
        }
        if (timer.elapsed() < HARD_DEADLINE_SEC) {
            run_two_chain_burst(fin, 4);
        }
    }

    void solve() {
        init_tables();
        read_input();

        if (N == 1) {
            std::printf("1\n");
            return;
        }

        tighten_constraints();
        compute_sidney_ranks();
        auto pool = build_initial_pool();

        if (!best_feas.valid && !pool.empty()) {
            repair_cost_to_budget(pool[0], 2.60);
            if (pool[0].valid) {
                update_global_best(pool[0]);
                backup_feas = best_feas;
            }
        }

        if (N <= 18 && best_feas.valid) {
            State dp_st = best_feas;
            optimize_contiguous_dp(dp_st, 1, N, false);
            optimize_contiguous_dp(dp_st, 1, N, false);
            refresh_candidates(best_feas.G_m);
            double t0 = calibrate_temperature(best_feas);
            run_sa(dp_st, std::min(1.60, HARD_DEADLINE_SEC), t0 * 1.4, t0 * 0.005, true);
            if (best_feas.valid) {
                State fin = best_feas;
                optimize_contiguous_dp(fin, 1, N, false);
                run_vnd_polish(fin);
            }
        } else if (!pool.empty()) {
            refresh_candidates(best_feas.valid ? best_feas.G_m : pool[0].G_m);

            std::sort(pool.begin(), pool.end(), [&](const State& a, const State& b) {
                if (a.valid != b.valid) return a.valid > b.valid;
                if (!a.valid) return a.cost < b.cost;
                return exact_log_obj(a.G_m, a.E_m, a.cost) > exact_log_obj(b.G_m, b.E_m, b.cost);
            });

            double t0_emp = calibrate_temperature(best_feas.valid ? best_feas : pool[0]);

            int num_seeds = std::min<int>(3, static_cast<int>(pool.size()));
            for (int s = 0; s < num_seeds; ++s) {
                if (pool[s].valid) run_two_chain_burst(pool[s], 4);
            }

            double explore_end = 1.30;
            double now = timer.elapsed();
            if (now < explore_end && num_seeds > 1) {
                double per_seed = (explore_end - now) / num_seeds;
                for (int s = 0; s < num_seeds; ++s) {
                    run_sa(pool[s], timer.elapsed() + per_seed, t0_emp * 1.35, t0_emp * 0.03, true);
                    if (pool[s].valid) run_two_chain_burst(pool[s], 4);
                }
            }

            // Uninterrupted Smooth Deep Main SA (1.30s -> 3.45s) — no mid-run reheating!
            State work = best_feas.valid ? best_feas : pool[0];
            refresh_candidates(work.G_m);
            run_sa(work, 3.45, t0_emp * 1.15, t0_emp * 0.003, true);

            // Continuous Endgame Loop: Two-Chain DP + Window/Movable DP + Antichain LAP + VND + ILS up to 4.74s
            int round_id = 0;
            while (best_feas.valid && timer.elapsed() < HARD_DEADLINE_SEC) {
                State fin = best_feas;
                double prev_best = exact_log_obj(best_feas.G_m, best_feas.E_m, best_feas.cost);
                run_exact_polish_pass(fin, round_id++);
                double cur_best = exact_log_obj(best_feas.G_m, best_feas.E_m, best_feas.cost);

                if (timer.elapsed() >= HARD_DEADLINE_SEC) break;

                if (cur_best <= prev_best + 1e-13) {
                    State kicked = best_feas;
                    perturb_state(kicked, std::max(3, N / 50));
                    run_two_chain_burst(kicked, 8);
                    double burst_end = std::min(HARD_DEADLINE_SEC, timer.elapsed() + 0.20);
                    refresh_candidates(best_feas.G_m);
                    run_sa(kicked, burst_end, t0_emp * 0.40, t0_emp * 0.004, true);
                }
            }
        }

        State out_st = best_feas.valid ? best_feas : backup_feas;
        eval_full(out_st);
        if (!out_st.valid && backup_feas.valid) {
            out_st = backup_feas;
            eval_full(out_st);
        }
        if (!out_st.valid && !pool.empty()) out_st = pool[0];

        for (int k = 1; k <= N; ++k) {
            if (k > 1) std::putchar(' ');
            std::printf("%d", out_st.pi[k]);
        }
        std::putchar('\n');
    }
};

}  // namespace

int main() {
    static Solver solver;
    solver.solve();
    return 0;
}
