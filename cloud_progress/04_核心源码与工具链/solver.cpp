#if defined(__GNUC__) && !defined(__clang__)
#pragma GCC diagnostic ignored "-Wmisleading-indentation"
#define FAST_TARGET
#define NOINL __attribute__((noinline))
#define HOT_NOINL __attribute__((noinline, optimize("O3")))
#else
#define FAST_TARGET
#define NOINL
#define HOT_NOINL
#endif

#include <algorithm>
#include <array>
#include <bit>
#include <chrono>
#include <ctime>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <limits>
#include <numeric>
#include <utility>
#include <vector>

#if defined(__GNUC__) && !defined(__clang__) && (defined(__x86_64__) || defined(_M_X64))
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt,fma")
#endif

namespace {

constexpr int MAXN = 512;
constexpr double HARD_DEADLINE_SEC = 4.68;

struct Timer {
    std::chrono::steady_clock::time_point t0;
    double cpu0;
    static double cpu_now() {
        timespec ts{};
        if (clock_gettime(CLOCK_PROCESS_CPUTIME_ID, &ts) == 0)
            return static_cast<double>(ts.tv_sec) + static_cast<double>(ts.tv_nsec) * 1e-9;
        return std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count();
    }
    Timer() : t0(std::chrono::steady_clock::now()), cpu0(cpu_now()) {}
    inline double elapsed() const {
        double cpu = cpu_now() - cpu0;
        double wall = std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();
        return cpu > wall * 0.60 ? cpu : wall * 0.60;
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
        return (hi <= lo) ? lo : (lo + static_cast<int>(next_u32() % static_cast<uint32_t>(hi - lo + 1)));
    }
    inline double next_double() {
        return static_cast<double>(next_u64() >> 11) * (1.0 / 9007199254740992.0);
    }
};

struct alignas(64) Bit512 {
    uint64_t w[8]{};

    FAST_TARGET inline void clear() { std::memset(w, 0, sizeof(w)); }
    FAST_TARGET inline void set(int idx) { w[idx >> 6] |= (1ULL << (idx & 63)); }
    FAST_TARGET inline void assign_bit(int idx, bool val) {
        uint64_t m = 1ULL << (idx & 63);
        if (val) w[idx >> 6] |= m;
        else w[idx >> 6] &= ~m;
    }
    FAST_TARGET inline bool test(int idx) const { return (w[idx >> 6] >> (idx & 63)) & 1ULL; }
    FAST_TARGET inline void operator|=(const Bit512& o) {
        for (int i = 0; i < 8; ++i) w[i] |= o.w[i];
    }
    FAST_TARGET inline bool intersects(const Bit512& o) const {
        uint64_t acc = 0;
        for (int i = 0; i < 8; ++i) acc |= (w[i] & o.w[i]);
        return acc != 0;
    }
    FAST_TARGET inline int count() const {
        int c = 0;
        for (int i = 0; i < 8; ++i) c += __builtin_popcountll(w[i]);
        return c;
    }
    // First set bit in [lo, hi], or hi + 1 if none
    FAST_TARGET inline int next_one(int lo, int hi) const {
        if (lo > hi) return hi + 1;
        int wi = lo >> 6;
        uint64_t m = w[wi] & (~0ULL << (lo & 63));
        while (!m) {
            if (++wi >= 8 || (wi << 6) > hi) return hi + 1;
            m = w[wi];
        }
        int p = (wi << 6) + __builtin_ctzll(m);
        return (p <= hi) ? p : (hi + 1);
    }
};

inline int64_t sat_add_i64(int64_t a, int64_t b) {
    constexpr int64_t CAP = (1LL << 61);
    __int128 s = static_cast<__int128>(a) + static_cast<__int128>(b);
    return (s > CAP) ? CAP : static_cast<int64_t>(s);
}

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
        int32_t frac = 0, digits = 0;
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

// Compact static-array Dinic for Sidney decomposition (zero std::vector allocation!)
struct StaticDinic {
    static constexpr int MAXV = 520;
    static constexpr int MAXE = 140000;
    int head[MAXV], level[MAXV], ptr[MAXV], q[MAXV];
    int to[MAXE], nxt[MAXE];
    double cap[MAXE];
    int ecnt = 0, n = 0;

    void init(int nodes) {
        n = nodes;
        ecnt = 0;
        std::memset(head, -1, n * sizeof(int));
    }
    inline void add_edge(int u, int v, double c) {
        if (ecnt + 2 >= MAXE) return;
        to[ecnt] = v; cap[ecnt] = c; nxt[ecnt] = head[u]; head[u] = ecnt++;
        to[ecnt] = u; cap[ecnt] = 0.0; nxt[ecnt] = head[v]; head[v] = ecnt++;
    }
    bool bfs(int s, int t) {
        std::memset(level, -1, n * sizeof(int));
        int qh = 0, qt = 0;
        level[s] = 0;
        q[qt++] = s;
        while (qh < qt) {
            int u = q[qh++];
            for (int e = head[u]; e != -1; e = nxt[e]) {
                if (cap[e] > 1e-9 && level[to[e]] == -1) {
                    level[to[e]] = level[u] + 1;
                    q[qt++] = to[e];
                }
            }
        }
        return level[t] != -1;
    }
    double dfs(int u, int t, double pushed) {
        if (pushed <= 1e-9 || u == t) return pushed;
        for (int& e = ptr[u]; e != -1; e = nxt[e]) {
            int v = to[e];
            if (cap[e] <= 1e-9 || level[v] != level[u] + 1) continue;
            double tr = dfs(v, t, std::min(pushed, cap[e]));
            if (tr <= 1e-9) continue;
            cap[e] -= tr;
            cap[e ^ 1] += tr;
            return tr;
        }
        return 0.0;
    }
    double max_flow(int s, int t) {
        double flow = 0.0;
        while (bfs(s, t)) {
            std::memcpy(ptr, head, n * sizeof(int));
            while (double pushed = dfs(s, t, 1e30)) flow += pushed;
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
    int64_t O[MAXN]{}, pin[MAXN]{}, pout[MAXN]{};
    alignas(64) int32_t O32[MAXN]{}, pin32[MAXN]{};

    int l_orig[MAXN]{}, r_orig[MAXN]{};
    int l[MAXN]{}, r[MAXN]{};
    int orig_u[5005]{}, orig_v[5005]{};

    alignas(64) int32_t S_m[MAXN * MAXN]{};
    alignas(64) int32_t R_m[MAXN * MAXN]{};

    Bit512 desc[MAXN], anc[MAXN], can_adj[MAXN];
    int adj_deg_out[MAXN]{}, adj_deg_in[MAXN]{};
    double avg_adj_deg = 0.0;

    // Flat CSR transitive reduction graph
    int16_t red_in_csr[MAXN * MAXN]{}, red_out_csr[MAXN * MAXN]{};
    int32_t red_in_beg[MAXN + 1]{}, red_out_beg[MAXN + 1]{};

    int topo_order[MAXN]{}, topo_sz = 0, topo_rank[MAXN]{};
    double sidney_rank[MAXN]{}, wspt_ratio[MAXN]{};
    int wspt_ord[MAXN]{};
    int64_t wspt_pO[MAXN]{}, wspt_pP[MAXN]{}, wspt_F1[MAXN]{};
    alignas(64) double wspt_fgap[MAXN * MAXN]{};
    int ref_cost_pos[MAXN]{};
    bool has_ref_pos = false;
    StaticDinic dinic;

    bool tight_budget_regime = false;
    bool loose_atsp_regime = false;
    int locked_cnt = 0;
    double lock_ratio = 0.0;
    double comparable_ratio = 0.0;

    // Global Hungarian Assignment & Dual Potentials
    static constexpr int MAX_LAP = 505;
    double lap_mat[MAX_LAP * MAX_LAP]{};
    double lap_u[MAX_LAP]{}, lap_v[MAX_LAP]{};
    int lap_p[MAX_LAP]{}, lap_way[MAX_LAP]{};
    int succ_lap[MAXN]{}, pred_lap[MAXN]{};
    bool has_global_lap = false;
    double lap_alpha_ref = 0.0;
    int64_t lap_G_upper = 0;
    int64_t min_cost_pool = 0;
    double last_t_edge = 0.00035;

    static constexpr int KCAND = 16;
    int cand_out[MAXN][KCAND]{}, cand_out_sz[MAXN]{};
    int cand_in[MAXN][KCAND]{}, cand_in_sz[MAXN]{};
    double row_med_util[MAXN]{};
    double row_med_e[MAXN]{}, row_top_e[MAXN]{};
    std::pair<double, int> in_pool_buf[MAXN][MAXN];

    double log_u_tbl[65536]{};
    uint32_t log_u_idx = 0;
    uint32_t tc_cursor = 0;

    // Workspace for Narrow-Band Two-Chain DP & Two-Parent Prefix-Merge DP
    static constexpr int MAX_TC_STRIDE = 504;
    static constexpr int MAX_TC_CELLS = 504 * 504;
    double tc_sc[2][MAX_TC_CELLS];
    uint8_t tc_from[2][MAX_TC_CELLS];
    int j_lo_band[MAXN]{}, j_hi_band[MAXN]{};

    struct PMNode {
        int16_t i, j;
        int16_t last_u;
        int32_t prev_idx;
        int64_t curW;
        double score;
    };
    std::vector<PMNode> pm_layers[MAXN];
    uint32_t pm_vis[MAX_TC_CELLS]{};
    int32_t pm_idx[2][MAX_TC_CELLS]{};
    uint32_t pm_ver = 1;

    // Workspace for Static Flat Exact Held-Karp Subset & Macro-Chain DP (K <= 13)
    static constexpr int HK_MAXK = 13;
    double hk_dp[1 << HK_MAXK][HK_MAXK];
    int64_t hk_cost[1 << HK_MAXK][HK_MAXK];
    uint8_t hk_par[1 << HK_MAXK][HK_MAXK];
    int64_t hk_maskO[1 << HK_MAXK];
    int hk_maskLen[1 << HK_MAXK];

    // Workspace for j-Collapsed Compressed-Skeleton Multi-Chain Ruin-and-Recreate Exact DP (K <= 9, m <= 140)
    static constexpr int MC_MAXK = 9;
    static constexpr int MC_MAXSK = 140;
    double mc_after[1 << MC_MAXK];
    int64_t mc_after_c[1 << MC_MAXK];
    uint8_t mc_after_ok[1 << MC_MAXK];
    double mc_nxt[1 << MC_MAXK];
    int64_t mc_nxt_c[1 << MC_MAXK];
    uint8_t mc_nxt_ok[1 << MC_MAXK];
    double mc_gap[1 << MC_MAXK][MC_MAXK];
    int64_t mc_gap_c[1 << MC_MAXK][MC_MAXK];
    uint32_t mc_gap_act[1 << MC_MAXK];
    uint8_t mc_par_close[MC_MAXSK + 1][1 << MC_MAXK];
    uint8_t mc_par_gap[MC_MAXSK + 1][1 << MC_MAXK][MC_MAXK];
    int64_t mc_maskO[1 << MC_MAXK];
    int mc_maskLen[1 << MC_MAXK];

    struct State {
        int16_t pi[MAXN]{};
        int16_t pos[MAXN]{};
        alignas(64) int32_t prefO32[MAXN]{};
        alignas(64) int32_t prefP32[MAXN]{};
        Bit512 tight_L, tight_R;
        int64_t cost = 0;
        int64_t G_m = 0;
        int64_t E_m = 0;
        bool valid = false;
    };

    State best_feas;
    State last_verified_best;
    double best_feas_obj = -1e100;

    static constexpr int MAX_ELITES = 6;
    std::vector<State> elites;

    FAST_TARGET inline int32_t getS(int u, int v) const { return S_m[(u << 9) | v]; }
    FAST_TARGET inline int32_t getR(int u, int v) const { return R_m[(u << 9) | v]; }
    inline double e_val(double al, int u, int v) const { return al * getS(u, v) - 0.000002 * getR(u, v); }

    inline double safe_inv_QG(int64_t G_m) const {
        if (U_real <= 0.0) return 0.0;
        int64_t den = Q_milli_sum + G_m;
        return (den > 0) ? (1.0 / static_cast<double>(den)) : 1.0;
    }

    inline double exact_log_obj(int64_t G_m, int64_t E_m, int64_t cost) const {
        double q_term = 0.0;
        if (U_real > 0.0) {
            int64_t num = Q_milli_sum + G_m;
            if (num <= 0) return -1e90 - static_cast<double>(cost) * inv_B;
            q_term = std::log(static_cast<double>(num));
        }
        return q_term - static_cast<double>(cost) * inv_B - 0.000002 * static_cast<double>(E_m);
    }

    FAST_TARGET inline int64_t range_O(const State& st, int l_idx, int r_idx) const {
        return (l_idx > r_idx) ? 0 : static_cast<int64_t>(st.prefO32[r_idx] - st.prefO32[l_idx - 1]);
    }
    FAST_TARGET inline int64_t range_P(const State& st, int l_idx, int r_idx) const {
        return (l_idx > r_idx) ? 0 : static_cast<int64_t>(st.prefP32[r_idx] - st.prefP32[l_idx - 1]);
    }

    void init_tables() {
        for (int i = 0; i < 65536; ++i) {
            double u = (static_cast<double>(i) + 0.5) / 65536.0;
            log_u_tbl[i] = std::log(u);
        }
        for (int i = 65535; i > 0; --i) {
            int j = rng.randint(0, i);
            std::swap(log_u_tbl[i], log_u_tbl[j]);
        }
    }

    NOINL void read_input() {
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
            O32[i] = static_cast<int32_t>(O[i]);
            pin32[i] = static_cast<int32_t>(pin[i]);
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
            for (int j = 1; j <= N; ++j) R_m[base | j] = sc.read_milli();
        }

        M_orig = static_cast<int>(sc.read_i64());
        for (int e = 0; e < M_orig; ++e) {
            int u = static_cast<int>(sc.read_i64());
            int v = static_cast<int>(sc.read_i64());
            orig_u[e] = u;
            orig_v[e] = v;
            desc[u].set(v);
        }

        for (int i = 1; i <= N; ++i) {
            l_orig[i] = l[i] = static_cast<int>(sc.read_i64());
            r_orig[i] = r[i] = static_cast<int>(sc.read_i64());
        }
    }

    NOINL FAST_TARGET void recompute_closure_and_topo() {
        int indeg[MAXN]{};
        for (int u = 1; u <= N; ++u) {
            for (int w = 0; w < 8; ++w) {
                uint64_t mask = desc[u].w[w];
                while (mask) {
                    int v = (w << 6) + __builtin_ctzll(mask);
                    if (v >= 1 && v <= N) ++indeg[v];
                    mask &= mask - 1;
                }
            }
        }
        topo_sz = 0;
        for (int i = 1; i <= N; ++i) {
            if (indeg[i] == 0) topo_order[topo_sz++] = i;
        }
        for (int qi = 0; qi < topo_sz; ++qi) {
            int u = topo_order[qi];
            topo_rank[u] = qi;
            for (int w = 0; w < 8; ++w) {
                uint64_t mask = desc[u].w[w];
                while (mask) {
                    int v = (w << 6) + __builtin_ctzll(mask);
                    if (v >= 1 && v <= N && --indeg[v] == 0) topo_order[topo_sz++] = v;
                    mask &= mask - 1;
                }
            }
        }
        for (int idx = topo_sz - 1; idx >= 0; --idx) {
            int u = topo_order[idx];
            for (int w = 0; w < 8; ++w) {
                uint64_t mask = desc[u].w[w];
                while (mask) {
                    int v = (w << 6) + __builtin_ctzll(mask);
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
                    int v = (w << 6) + __builtin_ctzll(mask);
                    if (v >= 1 && v <= N) anc[v].set(u);
                    mask &= mask - 1;
                }
            }
        }
    }

    FAST_TARGET inline int64_t pair_min_cost(int u, int v) const {
        if (desc[u].test(v)) return O[u] * pin[v];
        if (desc[v].test(u)) return O[v] * pin[u];
        int64_t a = O[u] * pin[v], b = O[v] * pin[u];
        return (a < b) ? a : b;
    }

    FAST_TARGET inline int64_t pair_regret(int u, int v) const {
        return O[u] * pin[v] - pair_min_cost(u, v);
    }

    NOINL FAST_TARGET bool sweep_windows_from_dag() {
        bool changed = false;
        int cnt[MAXN];
        for (int u = 1; u <= N; ++u) {
            std::memset(cnt, 0, (N + 2) * sizeof(int));
            for (int w = 0; w < 8; ++w) {
                uint64_t mask = anc[u].w[w];
                while (mask) {
                    int a = (w << 6) + __builtin_ctzll(mask);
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
                    int d = (w << 6) + __builtin_ctzll(mask);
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
        return changed;
    }

    NOINL void tighten_constraints() {
        recompute_closure_and_topo();

        int by_r_head[MAXN], by_r_nxt[MAXN];
        for (int iter = 0; iter < 12; ++iter) {
            if (iter > 0 && timer.elapsed() > 0.22) break;
            bool changed = sweep_windows_from_dag();

            // O(N^3) Hall interval window tightening (no redundant O(N^4) inner x-loop!)
            for (int a = 1; a <= N; ++a) {
                std::memset(by_r_head + a, -1, (N - a + 1) * sizeof(int));
                for (int i = 1; i <= N; ++i) {
                    if (l[i] >= a) {
                        by_r_nxt[i] = by_r_head[r[i]];
                        by_r_head[r[i]] = i;
                    }
                }
                int inside = 0;
                Bit512 kmask;
                for (int b = a; b <= N; ++b) {
                    for (int u = by_r_head[b]; u != -1; u = by_r_nxt[u]) {
                        ++inside;
                        kmask.set(u);
                    }
                    if (inside == b - a + 1 && inside < N) {
                        for (int j = 1; j <= N; ++j) {
                            if (kmask.test(j)) continue;
                            if (l[j] >= a && l[j] <= b && b + 1 <= r[j]) {
                                l[j] = b + 1;
                                changed = true;
                            }
                            if (r[j] <= b && r[j] >= a && a - 1 >= l[j]) {
                                r[j] = a - 1;
                                changed = true;
                            }
                        }
                    }
                }
            }

            // Now r[u] <= l[v] automatically captures all Hall-induced edges too!
            bool edge_added = false;
            for (int u = 1; u <= N; ++u) {
                int ru = r[u];
                for (int v = 1; v <= N; ++v) {
                    if (u != v && ru <= l[v] && !desc[u].test(v) && !desc[v].test(u)) {
                        desc[u].set(v);
                        edge_added = true;
                    }
                }
            }
            if (edge_added) {
                recompute_closure_and_topo();
                changed = true;
            }

            int64_t c_lb = 0;
            for (int u = 1; u <= N; ++u) {
                for (int v = u + 1; v <= N; ++v) c_lb = sat_add_i64(c_lb, pair_min_cost(u, v));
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

            int cur_locked = 0;
            for (int i = 1; i <= N; ++i) {
                if (l[i] == r[i]) ++cur_locked;
            }
            if (cur_locked == N || !changed) break;
        }
        // Final consistency sweep after last added edges
        sweep_windows_from_dag();

        // Build flat CSR transitive reduction & exact can_adj bitsets
        int64_t budget_slack = B_var - C_lb_global;
        bool do_adj_budget_prune = (budget_slack >= 0 && budget_slack < std::max<int64_t>(1, C_lb_global / 3));

        int out_cnt = 0;
        red_out_beg[1] = 0;
        for (int u = 1; u <= N; ++u) {
            can_adj[u].clear();
            adj_deg_out[u] = 0;
            adj_deg_in[u] = 0;
        }

        int16_t tmp_in_deg[MAXN]{};
        for (int u = 1; u <= N; ++u) {
            if (do_adj_budget_prune && (u & 7) == 0 && timer.elapsed() > 0.24) do_adj_budget_prune = false;
            red_out_beg[u] = out_cnt;
            for (int v = 1; v <= N; ++v) {
                if (u == v) continue;
                bool has_mid = desc[u].intersects(anc[v]);
                if (desc[u].test(v) && !has_mid) {
                    red_out_csr[out_cnt++] = static_cast<int16_t>(v);
                    ++tmp_in_deg[v];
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
                                constexpr int64_t INF64 = (1LL << 61);
                                int64_t cL = canL ? sat_add_i64(pair_regret(w, u), pair_regret(w, v)) : INF64;
                                int64_t cR = canR ? sat_add_i64(pair_regret(u, w), pair_regret(v, w)) : INF64;
                                extra = sat_add_i64(extra, std::min(cL, cR));
                                if (extra > budget_slack) {
                                    ok = false;
                                    break;
                                }
                            }
                        }
                    }
                    if (ok) {
                        can_adj[u].set(v);
                        ++adj_deg_out[u];
                        ++adj_deg_in[v];
                    }
                }
            }
        }
        red_out_beg[N + 1] = out_cnt;

        red_in_beg[1] = 0;
        for (int v = 1; v <= N; ++v) red_in_beg[v + 1] = red_in_beg[v] + tmp_in_deg[v];
        int32_t cur_in_ptr[MAXN];
        std::memcpy(cur_in_ptr, red_in_beg, (N + 1) * sizeof(int32_t));
        for (int u = 1; u <= N; ++u) {
            for (int e = red_out_beg[u]; e < red_out_beg[u + 1]; ++e) {
                int v = red_out_csr[e];
                red_in_csr[cur_in_ptr[v]++] = static_cast<int16_t>(u);
            }
        }

        locked_cnt = 0;
        int64_t comp_pairs = 0;
        int64_t total_adj = 0;
        for (int i = 1; i <= N; ++i) {
            if (l[i] == r[i]) ++locked_cnt;
            comp_pairs += desc[i].count();
            total_adj += adj_deg_out[i];
        }
        lock_ratio = static_cast<double>(locked_cnt) / std::max(1, N);
        comparable_ratio = (N > 1) ? (2.0 * static_cast<double>(comp_pairs) / (static_cast<double>(N) * (N - 1))) : 1.0;
        avg_adj_deg = static_cast<double>(total_adj) / std::max(1, N);
        loose_atsp_regime = (comparable_ratio < 0.48 && lock_ratio < 0.06);
        init_wspt_fusion_table();
    }

    FAST_TARGET inline int64_t eval_wspt_F(int64_t OX, int64_t PX) const {
        int lo = 1, hi = N, ans = 0;
        while (lo <= hi) {
            int mid = (lo + hi) >> 1;
            int w = wspt_ord[mid];
            if (O[w] * PX <= OX * pin[w]) {
                ans = mid;
                lo = mid + 1;
            } else {
                hi = mid - 1;
            }
        }
        return PX * wspt_pO[ans] + OX * (wspt_pP[N] - wspt_pP[ans]);
    }

    NOINL void init_wspt_fusion_table() {
        for (int i = 1; i <= N; ++i) wspt_ord[i] = i;
        std::sort(wspt_ord + 1, wspt_ord + N + 1, [&](int a, int b) {
            int64_t lhs = O[a] * pin[b], rhs = O[b] * pin[a];
            return (lhs != rhs) ? (lhs < rhs) : (a < b);
        });
        wspt_pO[0] = 0;
        wspt_pP[0] = 0;
        for (int i = 1; i <= N; ++i) {
            int w = wspt_ord[i];
            wspt_pO[i] = wspt_pO[i - 1] + O[w];
            wspt_pP[i] = wspt_pP[i - 1] + pin[w];
        }
        for (int u = 1; u <= N; ++u) {
            wspt_F1[u] = eval_wspt_F(O[u], pin[u]);
        }
        for (int u = 1; u <= N; ++u) {
            wspt_fgap[(u << 9) | u] = 0.0;
            for (int v = u + 1; v <= N; ++v) {
                int64_t d = eval_wspt_F(O[u] + O[v], pin[u] + pin[v]) - wspt_F1[u] - wspt_F1[v];
                double val = (d > 0) ? (static_cast<double>(d) * inv_B) : 0.0;
                wspt_fgap[(u << 9) | v] = val;
                wspt_fgap[(v << 9) | u] = val;
            }
        }
    }

    // O(1) precomputed orthogonal intermediate-node WSPT rank-gap cost (already scaled by inv_B)
    FAST_TARGET inline double get_fgap_norm(int u, int v) const {
        return wspt_fgap[(u << 9) | v];
    }

    // Exact O(1) prefix-sum minimum meeting-point cost delta of making (u, v) adjacent in live state st
    FAST_TARGET inline int64_t min_meet_delta_cost(const State& st, int u, int v) const {
        int pmin = std::max(1, std::max(l[u], l[v] - 1));
        int pmax = std::min(N - 1, std::min(r[u], r[v] - 1));
        if (pmin > pmax) return (1LL << 60);
        int pu = st.pos[u], pv = st.pos[v];
        int a = (pu < pv) ? pu : pv;
        int b = (pu < pv) ? pv : pu;
        int64_t totP = st.prefP32[N];
        int64_t c_old = pin[u] * st.prefO32[pu - 1] + O[u] * (totP - st.prefP32[pu]) +
                        pin[v] * st.prefO32[pv - 1] + O[v] * (totP - st.prefP32[pv]) -
                        ((pu < pv) ? (O[u] * pin[v]) : (O[v] * pin[u]));
        int64_t remP = totP - pin[u] - pin[v];
        int64_t sumO = O[u] + O[v], sumP = pin[u] + pin[v], uv_c = O[u] * pin[v];

        auto eval_k = [&](int k) -> int64_t {
            int r_idx = k - 1;
            int64_t preO = 0, preP = 0;
            if (a <= r_idx) {
                ++r_idx;
                int xa = st.pi[a];
                preO -= O[xa];
                preP -= pin[xa];
            }
            if (b <= r_idx) {
                ++r_idx;
                int xb = st.pi[b];
                preO -= O[xb];
                preP -= pin[xb];
            }
            preO += st.prefO32[r_idx];
            preP += st.prefP32[r_idx];
            return (sumP * preO + uv_c + sumO * (remP - preP)) - c_old;
        };

        int ku = std::clamp((pu < pv) ? pu : (pu - 1), pmin, pmax);
        int kv = std::clamp((pu < pv) ? (pv - 1) : pv, pmin, pmax);
        int km = (ku + kv) >> 1;
        int kw = (sumP > 0) ? std::clamp(static_cast<int>((pin[u] * ku + pin[v] * kv) / sumP), pmin, pmax) : km;

        int64_t best = eval_k(ku);
        if (kv != ku) best = std::min(best, eval_k(kv));
        if (km != ku && km != kv) best = std::min(best, eval_k(km));
        if (kw != ku && kw != kv && kw != km) best = std::min(best, eval_k(kw));
        return best;
    }

    NOINL void compute_sidney_ranks() {
        if (N <= 1) {
            sidney_rank[1] = 0.0;
            return;
        }
        bool alive[MAXN]{};
        for (int i = 1; i <= N; ++i) alive[i] = true;
        int rem = N, cur_rank = 0;
        int nodes[MAXN], idx_of[MAXN], ideal[MAXN];

        while (rem > 0) {
            int m = 0;
            int64_t sumO = 0, sumP = 0;
            for (int ti = 0; ti < topo_sz; ++ti) {
                int u = topo_order[ti];
                if (alive[u]) {
                    nodes[m++] = u;
                    sumO += O[u];
                    sumP += pin[u];
                }
            }
            double lam = static_cast<double>(sumO) / static_cast<double>(std::max<int64_t>(1, sumP));
            int best_sz = m;
            int best_ideal[MAXN];
            std::memcpy(best_ideal, nodes, m * sizeof(int));

            for (int d_iter = 0; d_iter < 5; ++d_iter) {
                int S_node = m, T_node = m + 1;
                dinic.init(m + 2);
                std::memset(idx_of, -1, (N + 1) * sizeof(int));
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
                    for (int e = red_in_beg[u]; e < red_in_beg[u + 1]; ++e) {
                        int p = red_in_csr[e];
                        if (idx_of[p] != -1) dinic.add_edge(i, idx_of[p], 1e18);
                    }
                }
                double flow = dinic.max_flow(S_node, T_node);
                if (pos_sum - flow <= 1e-6) break;

                dinic.bfs(S_node, T_node);
                int isz = 0;
                int64_t iO = 0, iP = 0;
                for (int i = 0; i < m; ++i) {
                    if (dinic.level[i] != -1) {
                        ideal[isz++] = nodes[i];
                        iO += O[nodes[i]];
                        iP += pin[nodes[i]];
                    }
                }
                if (isz == 0 || isz == m) break;
                double new_lam = static_cast<double>(iO) / static_cast<double>(std::max<int64_t>(1, iP));
                if (new_lam < lam - 1e-9) {
                    lam = new_lam;
                    best_sz = isz;
                    std::memcpy(best_ideal, ideal, isz * sizeof(int));
                } else {
                    break;
                }
            }

            for (int i = 0; i < best_sz; ++i) {
                int u = best_ideal[i];
                sidney_rank[u] = static_cast<double>(cur_rank++) + 1e-4 * std::atan(wspt_ratio[u]);
                alive[u] = false;
                --rem;
            }
        }
    }

    FAST_TARGET bool check_dag_pos_only(const State& st) const {
        for (int i = 1; i <= N; ++i) {
            if (st.pos[i] < l_orig[i] || st.pos[i] > r_orig[i]) return false;
        }
        for (int e = 0; e < M_orig; ++e) {
            if (st.pos[orig_u[e]] >= st.pos[orig_v[e]]) return false;
        }
        return true;
    }

    FAST_TARGET void eval_full(State& st) const {
        st.prefO32[0] = 0;
        st.prefP32[0] = 0;
        st.pi[0] = 0;
        st.pi[N + 1] = 0;
        st.tight_L.clear();
        st.tight_R.clear();
        int64_t T = L0, cost = 0;
        for (int k = 1; k <= N; ++k) {
            int u = st.pi[k];
            st.pos[u] = static_cast<int16_t>(k);
            st.prefO32[k] = st.prefO32[k - 1] + O32[u];
            st.prefP32[k] = st.prefP32[k - 1] + pin32[u];
            if (l[u] == k) st.tight_L.set(k);
            if (r[u] == k) st.tight_R.set(k);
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
        st.valid = (st.cost <= B) && check_dag_pos_only(st);
    }

    FAST_TARGET inline void sync_span(State& st, int lo, int hi) const {
        for (int p = lo; p <= hi; ++p) {
            int x = st.pi[p];
            st.pos[x] = static_cast<int16_t>(p);
            st.prefO32[p] = st.prefO32[p - 1] + O32[x];
            st.prefP32[p] = st.prefP32[p - 1] + pin32[x];
            st.tight_L.assign_bit(p, l[x] == p);
            st.tight_R.assign_bit(p, r[x] == p);
        }
    }

    // Verified global best archival (0.2ms total across full run; prevents ANY stale/corrupt state rollback!)
    void update_global_best(const State& st) {
        if (st.cost > B) return;
        double obj = exact_log_obj(st.G_m, st.E_m, st.cost);
        if (!best_feas.valid || obj > best_feas_obj + 1e-13) {
            if (!check_dag_pos_only(st)) return;
            best_feas = st;
            best_feas.valid = true;
            best_feas_obj = obj;
            last_verified_best = best_feas;
        }
    }

    int edge_overlap_count(const State& a, const State& b) const {
        int next_of[MAXN]{};
        for (int k = 1; k < N; ++k) next_of[a.pi[k]] = a.pi[k + 1];
        int same = 0;
        for (int k = 1; k < N; ++k) {
            if (next_of[b.pi[k]] == b.pi[k + 1]) ++same;
        }
        return same;
    }

    void archive_elite(const State& st) {
        if (!st.valid || st.cost > B) return;
        update_global_best(st);
        double obj = exact_log_obj(st.G_m, st.E_m, st.cost);
        int max_sim = std::max(1, static_cast<int>((N - 1) * 0.90));
        for (auto& ex : elites) {
            if (edge_overlap_count(ex, st) >= max_sim) {
                if (obj > exact_log_obj(ex.G_m, ex.E_m, ex.cost) + 1e-13) ex = st;
                return;
            }
        }
        if (static_cast<int>(elites.size()) < MAX_ELITES) {
            elites.push_back(st);
        } else {
            int worst_i = 0;
            double worst_o = exact_log_obj(elites[0].G_m, elites[0].E_m, elites[0].cost);
            for (int i = 1; i < MAX_ELITES; ++i) {
                double oi = exact_log_obj(elites[i].G_m, elites[i].E_m, elites[i].cost);
                if (oi < worst_o) {
                    worst_o = oi;
                    worst_i = i;
                }
            }
            if (obj > worst_o + 1e-13) elites[worst_i] = st;
        }
    }

    // =========================================================================
    // Flat O(M^3) Hungarian Min-Cost Assignment & Global Cycle-Patching ATSP
    // =========================================================================
    NOINL FAST_TARGET void solve_hungarian_flat(int M) {
        for (int j = 0; j <= M; ++j) {
            lap_u[j] = 0.0;
            lap_v[j] = 0.0;
            lap_p[j] = 0;
            lap_way[j] = 0;
        }

        double minv[MAX_LAP];
        uint8_t used[MAX_LAP];

        for (int i = 1; i <= M; ++i) {
            lap_p[0] = i;
            int j0 = 0;
            for (int j = 0; j <= M; ++j) {
                minv[j] = 1e30;
                used[j] = 0;
            }
            do {
                used[j0] = 1;
                int i0 = lap_p[j0], j1 = 0;
                double delta = 1e30;
                const double* row = lap_mat + i0 * MAX_LAP;
                double ui0 = lap_u[i0];
                for (int j = 1; j <= M; ++j) {
                    if (!used[j]) {
                        double cur = row[j] - ui0 - lap_v[j];
                        if (cur < minv[j]) {
                            minv[j] = cur;
                            lap_way[j] = j0;
                        }
                        if (minv[j] < delta) {
                            delta = minv[j];
                            j1 = j;
                        }
                    }
                }
                for (int j = 0; j <= M; ++j) {
                    if (used[j]) {
                        lap_u[lap_p[j]] += delta;
                        lap_v[j] -= delta;
                    } else {
                        minv[j] -= delta;
                    }
                }
                j0 = j1;
            } while (lap_p[j0] != 0);
            do {
                int j1 = lap_way[j0];
                lap_p[j0] = lap_p[j1];
                j0 = j1;
            } while (j0);
        }
    }

    // Project ANY raw tour/order onto 100% legal DAG + Hall-window polytope while preserving LAP chains!
    NOINL bool project_order_via_bcrit(const int16_t* raw_pi, double beta_reg, State& out) {
        int raw_rank[MAXN]{};
        int raw_succ[MAXN]{};
        for (int k = 1; k <= N; ++k) {
            int u = raw_pi[k];
            if (u >= 1 && u <= N) {
                raw_rank[u] = k;
                if (k < N && raw_pi[k + 1] >= 1 && raw_pi[k + 1] <= N) raw_succ[u] = raw_pi[k + 1];
            }
        }
        int deg[MAXN]{};
        bool placed[MAXN]{};
        int cntD[MAXN]{};
        int64_t rem_regret[MAXN]{};

        for (int u = 1; u <= N; ++u) {
            deg[u] = red_in_beg[u + 1] - red_in_beg[u];
            ++cntD[r[u]];
            if (beta_reg > 0.0) {
                int64_t acc = 0;
                for (int y = 1; y <= N; ++y) {
                    if (u != y) acc += pair_regret(u, y);
                }
                rem_regret[u] = acc;
            }
        }

        double alpha_est = lap_alpha_ref > 0.0
                               ? lap_alpha_ref
                               : (1.0 / std::max(1000.0, static_cast<double>(Q_milli_sum) + 65000.0 * (N - 1)));
        double invN = 1.0 / std::max(1, N);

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

            int prev = (step > 1) ? out.pi[step - 1] : 0;
            int pref_v1 = (prev > 0) ? raw_succ[prev] : 0;
            int pref_v2 = (prev > 0 && has_global_lap) ? succ_lap[prev] : 0;

            int best_u = -1;
            double best_sc = 1e100;
            for (int pass = 0; pass < 2 && best_u == -1; ++pass) {
                int d_cap = (pass == 0) ? d_crit : N;
                for (int u = 1; u <= N; ++u) {
                    if (placed[u] || deg[u] != 0 || l[u] > step || r[u] > d_cap) continue;
                    double edge_val = (prev > 0) ? (e_val(alpha_est, prev, u)) : 0.0;
                    double chain_bonus = 0.0;
                    double cb_scale = (beta_reg <= 0.25) ? 0.22 : 0.045;
                    if (u == pref_v1 && pref_v1 > 0) chain_bonus += cb_scale;
                    if (u == pref_v2 && pref_v2 > 0) chain_bonus += cb_scale * 0.75;
                    int nxt_u = raw_succ[u] ? raw_succ[u] : (has_global_lap ? succ_lap[u] : 0);
                    if (nxt_u >= 1 && nxt_u <= N && !placed[nxt_u]) chain_bonus += 0.004;

                    double rank_pen = 0.012 * static_cast<double>(raw_rank[u]) * invN;
                    double reg_pen = (beta_reg > 0.0) ? (beta_reg * static_cast<double>(rem_regret[u]) * inv_B) : 0.0;
                    double sc = rank_pen + reg_pen - edge_val - chain_bonus + 1e-6 * (r[u] - step);
                    if (sc < best_sc) {
                        best_sc = sc;
                        best_u = u;
                    }
                }
            }
            if (best_u == -1) return false;
            out.pi[step] = static_cast<int16_t>(best_u);
            placed[best_u] = true;
            --cntD[r[best_u]];
            if (beta_reg > 0.0) {
                for (int x = 1; x <= N; ++x) {
                    if (!placed[x]) rem_regret[x] -= pair_regret(x, best_u);
                }
            }
            for (int e = red_out_beg[best_u]; e < red_out_beg[best_u + 1]; ++e) --deg[red_out_csr[e]];
        }
        eval_full(out);
        return check_dag_pos_only(out);
    }

    // Fast In-Place Minimum-Breakage Repair of Hungarian Tours (preserves 85%-96% of tour edges on sparse/medium DAGs!)
    NOINL bool repair_tour_inplace(State& st) {
        for (int k = 1; k <= N; ++k) st.pos[st.pi[k]] = static_cast<int16_t>(k);
        auto shift_one = [&](int from, int to) {
            if (from == to) return;
            int16_t u = st.pi[from];
            if (from < to) {
                for (int p = from; p < to; ++p) {
                    st.pi[p] = st.pi[p + 1];
                    st.pos[st.pi[p]] = static_cast<int16_t>(p);
                }
            } else {
                for (int p = from; p > to; --p) {
                    st.pi[p] = st.pi[p - 1];
                    st.pos[st.pi[p]] = static_cast<int16_t>(p);
                }
            }
            st.pi[to] = u;
            st.pos[u] = static_cast<int16_t>(to);
        };

        int max_iters = N * 3 + 40;
        for (int it = 0; it < max_iters; ++it) {
            int best_e = -1, best_span = N + 5;
            for (int e = 0; e < M_orig; ++e) {
                int pu = st.pos[orig_u[e]], pv = st.pos[orig_v[e]];
                if (pu >= pv) {
                    int sp = pu - pv;
                    if (sp < best_span) {
                        best_span = sp;
                        best_e = e;
                    }
                }
            }
            if (best_e != -1) {
                int u = orig_u[best_e], v = orig_v[best_e];
                int pu = st.pos[u], pv = st.pos[v];
                bool can_u_left = (pv >= l[u] && pv <= r[u]);
                bool can_v_right = (pu >= l[v] && pu <= r[v]);
                if (can_u_left && can_v_right) {
                    double al = lap_alpha_ref > 0.0 ? lap_alpha_ref : (1.0 / std::max(1000.0, static_cast<double>(Q_milli_sum) + 65000.0 * (N - 1)));
                    double loss_u = al * (getS(st.pi[pu - 1], u) + (pu < N ? getS(u, st.pi[pu + 1]) : 0)) -
                                    0.000002 * (getR(st.pi[pu - 1], u) + (pu < N ? getR(u, st.pi[pu + 1]) : 0));
                    double loss_v = al * ((pv > 1 ? getS(st.pi[pv - 1], v) : 0) + getS(v, st.pi[pv + 1])) -
                                    0.000002 * ((pv > 1 ? getR(st.pi[pv - 1], v) : 0) + getR(v, st.pi[pv + 1]));
                    if (loss_u <= loss_v) shift_one(pu, pv);
                    else shift_one(pv, pu);
                } else if (can_u_left) {
                    shift_one(pu, pv);
                } else if (can_v_right) {
                    shift_one(pv, pu);
                } else {
                    int mid = std::clamp((pu + pv) / 2, l[u], std::min(r[u], N - 1));
                    shift_one(pu, mid);
                    if (st.pos[v] <= st.pos[u]) {
                        int tv = std::clamp(st.pos[u] + 1, l[v], r[v]);
                        shift_one(st.pos[v], tv);
                    }
                }
                continue;
            }

            int win_u = -1;
            for (int u = 1; u <= N; ++u) {
                int p = st.pos[u];
                if (p < l[u] || p > r[u]) { win_u = u; break; }
            }
            if (win_u == -1) {
                eval_full(st);
                return check_dag_pos_only(st);
            }
            int p = st.pos[win_u];
            int target = (p < l[win_u]) ? l[win_u] : r[win_u];
            shift_one(p, target);
        }
        eval_full(st);
        return check_dag_pos_only(st);
    }

    NOINL bool run_global_lap_and_patch(int64_t G_ref_milli, double lam_reg, double lam_fuse, double lam_span,
                                  double beta_proj, const State* ref_st,
                                  State& patched_out, State* alt_proj_out = nullptr, bool* has_alt_out = nullptr) {
        if (has_alt_out) *has_alt_out = false;
        if (N < 2) return false;
        const int D = N + 1;
        const int M = N + 1;
        static constexpr double FORBID = 1e6;

        double alpha = safe_inv_QG(G_ref_milli);
        lap_alpha_ref = alpha;

        auto edge_w = [&](int u, int v) -> double {
            if (u == D && v == D) return -FORBID;
            if (u == D) {
                return (l[v] == 1 && red_in_beg[v] == red_in_beg[v + 1]) ? 0.0 : -FORBID;
            }
            if (v == D) {
                return (r[u] == N && red_out_beg[u] == red_out_beg[u + 1]) ? 0.0 : -FORBID;
            }
            if (!can_adj[u].test(v)) return -FORBID;
            double reg_c = static_cast<double>(pair_regret(u, v)) * inv_B;
            double fgap_c = (lam_fuse > 0.0 || lam_span > 0.0) ? get_fgap_norm(u, v) : 0.0;
            double span_c = 0.0;
            if (ref_st != nullptr && lam_span > 0.0) {
                double meet_c = static_cast<double>(min_meet_delta_cost(*ref_st, u, v)) * inv_B;
                if (meet_c >= 0.0) {
                    span_c = std::max(0.0, meet_c - (reg_c + fgap_c)) + 0.25 * meet_c;
                } else {
                    span_c = std::max(-0.0012, 0.20 * meet_c);
                }
            } else if (has_ref_pos && lam_fuse > 0.0) {
                int pmin = std::max(l[u], l[v] - 1), pmax = std::min(r[u], r[v] - 1);
                int pu = ref_cost_pos[u], pv_ref = ref_cost_pos[v];
                int disp = (pu < pmin) ? (pmin - pu) : ((pu > pmax) ? (pu - pmax) : 0);
                double win_c = 0.00008 * lam_fuse * static_cast<double>(disp);
                if (comparable_ratio >= 0.12) {
                    win_c += 0.000010 * lam_fuse * static_cast<double>(std::abs(pv_ref - (pu + 1)));
                }
                return e_val(alpha, u, v) - lam_reg * reg_c - lam_fuse * fgap_c - win_c;
            }
            return e_val(alpha, u, v) - lam_reg * reg_c - lam_fuse * fgap_c - lam_span * span_c;
        };

        for (int u = 1; u <= M; ++u) {
            double* row = lap_mat + u * MAX_LAP;
            row[0] = 0.0;
            for (int v = 1; v <= M; ++v) row[v] = -edge_w(u, v);
        }

        solve_hungarian_flat(M);

        int nxt[MAX_LAP]{}, prv[MAX_LAP]{};
        for (int j = 1; j <= M; ++j) {
            int u = lap_p[j];
            if (u >= 1 && u <= M) {
                nxt[u] = j;
                prv[j] = u;
            }
        }
        int64_t g_up = 0;
        for (int u = 1; u <= N; ++u) {
            succ_lap[u] = (nxt[u] >= 1 && nxt[u] <= N) ? nxt[u] : 0;
            pred_lap[u] = (prv[u] >= 1 && prv[u] <= N) ? prv[u] : 0;
            if (succ_lap[u] > 0) g_up += getS(u, succ_lap[u]);
        }
        lap_G_upper = std::max(lap_G_upper, g_up);
        has_global_lap = true;

        // DAG-aware greedy asymmetric cycle patching (preserves orientation of all edges!)
        int cyc_id[MAX_LAP];
        while (true) {
            std::memset(cyc_id, 0, (M + 1) * sizeof(int));
            int num_cyc = 0;
            for (int s = 1; s <= M; ++s) {
                if (cyc_id[s] != 0) continue;
                ++num_cyc;
                int cur = s, steps = 0;
                while (cyc_id[cur] == 0 && steps <= M + 2) {
                    cyc_id[cur] = num_cyc;
                    cur = nxt[cur];
                    ++steps;
                }
            }
            if (num_cyc <= 1) break;

            int main_c = cyc_id[D];
            double best_dw = -1e30;
            int best_a = -1, best_c = -1;

            for (int a = 1; a <= M; ++a) {
                if (cyc_id[a] != main_c) continue;
                int b = nxt[a];
                double wab = -lap_mat[a * MAX_LAP + b];
                for (int c = 1; c <= M; ++c) {
                    if (cyc_id[c] == main_c) continue;
                    int d = nxt[c];
                    double wad = -lap_mat[a * MAX_LAP + d];
                    double wcb = -lap_mat[c * MAX_LAP + b];
                    if (wad <= -FORBID * 0.5 || wcb <= -FORBID * 0.5) continue;
                    double wcd = -lap_mat[c * MAX_LAP + d];
                    double dag_pen = 0.0;
                    if (a <= N && d <= N && desc[d].test(a)) dag_pen += 0.05;
                    if (c <= N && b <= N && desc[b].test(c)) dag_pen += 0.05;
                    double dw = wad + wcb - wab - wcd - dag_pen;
                    if (dw > best_dw) {
                        best_dw = dw;
                        best_a = a;
                        best_c = c;
                    }
                }
            }
            if (best_a == -1) {
                for (int a = 1; a <= M; ++a) {
                    if (cyc_id[a] != main_c) continue;
                    int b = nxt[a];
                    for (int c = 1; c <= M; ++c) {
                        if (cyc_id[c] == main_c) continue;
                        int d = nxt[c];
                        double dag_pen = 0.0;
                        if (a <= N && d <= N && desc[d].test(a)) dag_pen += 2.0;
                        if (c <= N && b <= N && desc[b].test(c)) dag_pen += 2.0;
                        double dw = (-lap_mat[a * MAX_LAP + d]) + (-lap_mat[c * MAX_LAP + b]) -
                                    (-lap_mat[a * MAX_LAP + b]) - (-lap_mat[c * MAX_LAP + d]) - dag_pen;
                        if (dw > best_dw) {
                            best_dw = dw;
                            best_a = a;
                            best_c = c;
                        }
                    }
                }
            }
            if (best_a == -1) return false;
            int b = nxt[best_a], d = nxt[best_c];
            nxt[best_a] = d;
            prv[d] = best_a;
            nxt[best_c] = b;
            prv[b] = best_c;
        }

        int cur = nxt[D];
        bool seen[MAXN]{};
        for (int k = 1; k <= N; ++k) {
            if (cur < 1 || cur > N || seen[cur]) return false;
            seen[cur] = true;
            patched_out.pi[k] = static_cast<int16_t>(cur);
            cur = nxt[cur];
        }
        if (cur != D) return false;
        eval_full(patched_out);
        if (check_dag_pos_only(patched_out)) return true;

        // Generate BOTH In-Place Minimum-Breakage Repair (90%+ tour edges) AND Polytope b_crit Projection (WSPT-aligned)!
        State rep = patched_out;
        bool ok_rep = repair_tour_inplace(rep);
        State proj;
        bool ok_proj = project_order_via_bcrit(patched_out.pi, beta_proj, proj);
        if (ok_rep && ok_proj) {
            patched_out = rep;
            if (alt_proj_out && has_alt_out) {
                *alt_proj_out = proj;
                *has_alt_out = true;
            }
            return true;
        }
        if (ok_rep) { patched_out = rep; return true; }
        if (ok_proj) { patched_out = proj; return true; }
        return false;
    }

    // =========================================================================
    // Live-Span + WSPT-Fusion + Dual Reduced-Cost Stratified (13+3) Candidate Builder
    // =========================================================================
    NOINL void refresh_candidates(int64_t G_ref_milli, const State* ref_st = nullptr) {
        double alpha = safe_inv_QG(G_ref_milli);
        double lam_wspt = tight_budget_regime ? 0.65 : 0.15;
        int64_t ref_c = (ref_st != nullptr && ref_st->cost > 0) ? ref_st->cost : min_cost_pool;
        bool near_B = tight_budget_regime ||
                      (ref_st != nullptr && ref_st->valid &&
                       static_cast<double>(B - ref_st->cost) * inv_B < 0.025);
        bool ultra_loose = (!near_B && static_cast<double>(ref_c) * inv_B < 0.45);
        double w_cost = near_B ? 0.52 : (ultra_loose ? 0.0 : 0.22);

        struct CandItem {
            double live_sc;
            double pure_sc;
            double pure_u;
            int v;
        };
        CandItem buf[MAXN];
        double utils[MAXN], evs[MAXN];

        int in_cnt[MAXN]{};

        for (int u = 1; u <= N; ++u) {
            int cnt = 0;
            for (int w = 0; w < 8; ++w) {
                uint64_t mask = can_adj[u].w[w];
                while (mask) {
                    int v = (w << 6) + __builtin_ctzll(mask);
                    mask &= mask - 1;
                    if (v < 1 || v > N) continue;
                    double reg_c = static_cast<double>(pair_regret(u, v)) * inv_B;
                    double ev = e_val(alpha, u, v);
                    double pure_u = ev - lam_wspt * reg_c;
                    double fgap_c = get_fgap_norm(u, v);
                    double net_u;
                    if (ref_st != nullptr && !ultra_loose) {
                        double meet_c = static_cast<double>(min_meet_delta_cost(*ref_st, u, v)) * inv_B;
                        if (meet_c >= 0.0) {
                            net_u = ev - w_cost * (0.45 * (reg_c + fgap_c) + 0.55 * meet_c);
                        } else if (near_B) {
                            double relief = std::min(0.0012, -0.30 * meet_c);
                            net_u = ev + relief - 0.14 * (reg_c + fgap_c);
                        } else {
                            double relief = std::min(0.00016, -0.40 * w_cost * meet_c);
                            net_u = ev + relief - 0.35 * w_cost * (reg_c + fgap_c);
                        }
                    } else {
                        net_u = ev - w_cost * (reg_c + fgap_c);
                    }
                    double pure_sc = pure_u;
                    double live_sc = net_u;
                    if (has_global_lap) {
                        double red_loss = std::max(0.0, lap_mat[u * MAX_LAP + v] - lap_u[u] - lap_v[v]);
                        double bonus = (succ_lap[u] == v) ? 0.0025 : 0.0;
                        pure_sc = 0.45 * pure_u - 0.55 * red_loss + bonus;
                        live_sc = 0.45 * net_u - 0.55 * red_loss + bonus;
                    }
                    buf[cnt] = {live_sc, pure_sc, pure_u, v};
                    utils[cnt] = pure_u;
                    evs[cnt] = ev;
                    ++cnt;
                }
            }
            if (cnt == 0) {
                cand_out_sz[u] = 0;
                row_med_util[u] = 0.0;
                row_med_e[u] = 0.0;
                row_top_e[u] = 0.0;
                continue;
            }
            std::nth_element(utils, utils + cnt / 2, utils + cnt);
            double med_u = utils[cnt / 2];
            row_med_util[u] = med_u;

            std::nth_element(evs, evs + cnt / 2, evs + cnt);
            double med_e = evs[cnt / 2];
            int top_q = std::max(cnt / 2, cnt - 1 - std::min(3, (cnt - 1) / 8));
            std::nth_element(evs + cnt / 2, evs + top_q, evs + cnt);
            row_med_e[u] = med_e;
            row_top_e[u] = evs[top_q];

            std::sort(buf, buf + cnt, [](const CandItem& a, const CandItem& b) { return a.live_sc > b.live_sc; });

            const int klive = ultra_loose ? KCAND : (KCAND - 3);
            int k = 0;
            for (int i = 0; i < cnt && k < klive; ++i) {
                if (buf[i].pure_u >= med_u || k < 3) {
                    cand_out[u][k++] = buf[i].v;
                }
            }
            for (int i = 0; i < cnt && k < std::min(cnt, 4); ++i) {
                bool dup = false;
                for (int j = 0; j < k; ++j) if (cand_out[u][j] == buf[i].v) dup = true;
                if (!dup) cand_out[u][k++] = buf[i].v;
            }
            // Protected pure-dual slots strictly respect pure_u >= med_u (never leak high-risk / zero-S mines!)
            while (k < KCAND && k < cnt) {
                int best_i = -1;
                double best_ps = -1e30;
                for (int i = 0; i < cnt; ++i) {
                    if (buf[i].pure_u < med_u || buf[i].pure_sc <= best_ps) continue;
                    bool dup = false;
                    for (int j = 0; j < k; ++j) if (cand_out[u][j] == buf[i].v) { dup = true; break; }
                    if (!dup) {
                        best_ps = buf[i].pure_sc;
                        best_i = i;
                    }
                }
                if (best_i < 0) break;
                cand_out[u][k++] = buf[best_i].v;
            }
            cand_out_sz[u] = k;

            for (int i = 0; i < cnt; ++i) {
                int v = buf[i].v;
                if (buf[i].pure_u >= med_u || cnt <= 6 || i < 6) {
                    in_pool_buf[v][in_cnt[v]++] = {-buf[i].live_sc, u};
                }
            }
        }

        for (int v = 1; v <= N; ++v) {
            int cnt = in_cnt[v];
            int k = std::min(cnt, KCAND);
            if (cnt > k) std::partial_sort(in_pool_buf[v], in_pool_buf[v] + k, in_pool_buf[v] + cnt);
            else std::sort(in_pool_buf[v], in_pool_buf[v] + cnt);
            cand_in_sz[v] = k;
            for (int i = 0; i < k; ++i) cand_in[v][i] = in_pool_buf[v][i].second;
        }
    }

    // =========================================================================
    // Fixed Incremental-Regret & LAP-Chain-Guided b_crit Constructor
    // =========================================================================
    NOINL bool construct_bcrit(int mode, bool backward, double beta, double noise_amp, State& out) {
        int deg[MAXN]{};
        bool placed[MAXN]{};
        int cntD[MAXN]{};

        for (int u = 1; u <= N; ++u) {
            deg[u] = backward ? (red_out_beg[u + 1] - red_out_beg[u]) : (red_in_beg[u + 1] - red_in_beg[u]);
            int d_val = backward ? (N + 1 - l[u]) : r[u];
            ++cntD[d_val];
        }

        // Exact incremental pairwise regret D_t[u] (fixes v4's anti-WSPT sunk-cost bug!)
        int64_t rem_regret[MAXN]{};
        if (mode >= 3) {
            for (int u = 1; u <= N; ++u) {
                int64_t acc = 0;
                for (int y = 1; y <= N; ++y) {
                    if (u != y) acc += backward ? pair_regret(y, u) : pair_regret(u, y);
                }
                rem_regret[u] = acc;
            }
        }

        double alpha_est = 1.0 / std::max(1000.0, static_cast<double>(Q_milli_sum) + 65000.0 * (N - 1));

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
            int lap_pref = 0;
            if (has_global_lap && neighbor > 0) {
                lap_pref = backward ? pred_lap[neighbor] : succ_lap[neighbor];
            }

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
                        sc = (backward ? -wspt_ratio[u] : wspt_ratio[u]) +
                             0.03 * (backward ? -sidney_rank[u] : sidney_rank[u]);
                    } else if (mode == 4) {
                        sc = static_cast<double>(rem_regret[u]) * inv_B + 1e-5 * dead_u;
                    } else {
                        // Mode 3 & Mode 5 (LAP-guided + 1-step lookahead + exact incremental regret!)
                        double edge_val = 0.0;
                        if (neighbor > 0) {
                            edge_val = backward
                                           ? (e_val(alpha_est, u, neighbor))
                                           : (e_val(alpha_est, neighbor, u));
                        }
                        if (mode == 5 && has_global_lap) {
                            if (u == lap_pref) edge_val += 0.0030;
                            if (neighbor > 0) {
                                double rloss = backward ? (lap_mat[u * MAX_LAP + neighbor] - lap_u[u] - lap_v[neighbor])
                                                        : (lap_mat[neighbor * MAX_LAP + u] - lap_u[neighbor] - lap_v[u]);
                                edge_val -= 0.45 * std::max(0.0, rloss);
                            }
                            int nxt_p = backward ? pred_lap[u] : succ_lap[u];
                            if (nxt_p >= 1 && nxt_p <= N && !placed[nxt_p]) edge_val += 0.0008;
                        }
                        double reg_cost = static_cast<double>(rem_regret[u]) * inv_B;
                        sc = -edge_val + beta * reg_cost + 1e-5 * (dead_u - step);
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
            out.pi[real_pos] = static_cast<int16_t>(best_u);
            placed[best_u] = true;
            int dead_best = backward ? (N + 1 - l[best_u]) : r[best_u];
            --cntD[dead_best];

            if (mode >= 3) {
                for (int x = 1; x <= N; ++x) {
                    if (!placed[x]) {
                        rem_regret[x] -= (backward ? pair_regret(best_u, x) : pair_regret(x, best_u));
                    }
                }
            }
            if (backward) {
                for (int e = red_in_beg[best_u]; e < red_in_beg[best_u + 1]; ++e) --deg[red_in_csr[e]];
            } else {
                for (int e = red_out_beg[best_u]; e < red_out_beg[best_u + 1]; ++e) --deg[red_out_csr[e]];
            }
        }

        eval_full(out);
        return check_dag_pos_only(out);
    }

    // =========================================================================
    // Fast One-Sided Short-Circuit Precedence Checks & AVX2 Array Updates
    // =========================================================================
    FAST_TARGET inline bool can_move_right_to(const State& st, int u, int b) const {
        if (b < l[u] || b > r[u]) return false;
        for (int e = red_out_beg[u], lim = red_out_beg[u + 1]; e < lim; ++e) {
            if (st.pos[red_out_csr[e]] <= b) return false;
        }
        return true;
    }

    FAST_TARGET inline bool can_move_left_to(const State& st, int u, int b) const {
        if (b < l[u] || b > r[u]) return false;
        for (int e = red_in_beg[u], lim = red_in_beg[u + 1]; e < lim; ++e) {
            if (st.pos[red_in_csr[e]] >= b) return false;
        }
        return true;
    }

    FAST_TARGET inline bool can_swap_slots(const State& st, int a, int b) const {
        // Assumes 1 <= a < b <= N and b - a >= 2
        int u = st.pi[a], v = st.pi[b];
        return can_move_right_to(st, u, b) && can_move_left_to(st, v, a);
    }

    FAST_TARGET inline void delta_shift_right(const State& st, int a, int L, int b,
                                              int64_t& dC, int64_t& dG, int64_t& dE) const {
        int64_t OA = range_O(st, a, a + L - 1), PA = range_P(st, a, a + L - 1);
        int64_t OM = range_O(st, a + L, b),     PM = range_P(st, a + L, b);
        dC = PA * OM - OA * PM;
        int prev = st.pi[a - 1], uL = st.pi[a], uR = st.pi[a + L - 1];
        int mL = st.pi[a + L], mR = st.pi[b], nxt = st.pi[b + 1];
        dG = (getS(prev, mL) + getS(mR, uL) + getS(uR, nxt)) -
             (getS(prev, uL) + getS(uR, mL) + getS(mR, nxt));
        dE = (getR(prev, mL) + getR(mR, uL) + getR(uR, nxt)) -
             (getR(prev, uL) + getR(uR, mL) + getR(mR, nxt));
    }

    FAST_TARGET inline void delta_shift_left(const State& st, int a, int L, int b,
                                             int64_t& dC, int64_t& dG, int64_t& dE) const {
        int64_t OA = range_O(st, a, a + L - 1), PA = range_P(st, a, a + L - 1);
        int64_t OM = range_O(st, b, a - 1),     PM = range_P(st, b, a - 1);
        dC = OA * PM - PA * OM;
        int prev = st.pi[b - 1], mL = st.pi[b], mR = st.pi[a - 1];
        int uL = st.pi[a], uR = st.pi[a + L - 1], nxt = st.pi[a + L];
        dG = (getS(prev, uL) + getS(uR, mL) + getS(mR, nxt)) -
             (getS(prev, mL) + getS(mR, uL) + getS(uR, nxt));
        dE = (getR(prev, uL) + getR(uR, mL) + getR(mR, nxt)) -
             (getR(prev, mL) + getR(mR, uL) + getR(uR, nxt));
    }

    FAST_TARGET inline void delta_pair_swap(const State& st, int a, int b,
                                            int64_t& dC, int64_t& dG, int64_t& dE) const {
        // Assumes a + 2 <= b
        int u = st.pi[a], v = st.pi[b];
        int64_t OM = range_O(st, a + 1, b - 1), PM = range_P(st, a + 1, b - 1);
        dC = (O[v] - O[u]) * PM + OM * (pin[u] - pin[v]) + (O[v] * pin[u] - O[u] * pin[v]);
        int pa = st.pi[a - 1], na = st.pi[a + 1], pb = st.pi[b - 1], nb = st.pi[b + 1];
        dG = (getS(pa, v) + getS(v, na) + getS(pb, u) + getS(u, nb)) -
             (getS(pa, u) + getS(u, na) + getS(pb, v) + getS(v, nb));
        dE = (getR(pa, v) + getR(v, na) + getR(pb, u) + getR(u, nb)) -
             (getR(pa, u) + getR(u, na) + getR(pb, v) + getR(v, nb));
    }

    FAST_TARGET inline void apply_adj_swap(State& st, int k) {
        int u = st.pi[k], v = st.pi[k + 1];
        int prev = st.pi[k - 1], nxt = st.pi[k + 2];
        int64_t dC = O[v] * pin[u] - O[u] * pin[v];
        int64_t dG = (getS(prev, v) + getS(v, u) + getS(u, nxt)) -
                     (getS(prev, u) + getS(u, v) + getS(v, nxt));
        int64_t dE = (getR(prev, v) + getR(v, u) + getR(u, nxt)) -
                     (getR(prev, u) + getR(u, v) + getR(v, nxt));
        st.pi[k] = static_cast<int16_t>(v);
        st.pi[k + 1] = static_cast<int16_t>(u);
        st.pos[v] = static_cast<int16_t>(k);
        st.pos[u] = static_cast<int16_t>(k + 1);
        st.prefO32[k] = st.prefO32[k - 1] + O32[v];
        st.prefP32[k] = st.prefP32[k - 1] + pin32[v];
        st.tight_L.assign_bit(k, l[v] == k);
        st.tight_R.assign_bit(k, r[v] == k);
        st.tight_L.assign_bit(k + 1, l[u] == k + 1);
        st.tight_R.assign_bit(k + 1, r[u] == k + 1);
        st.cost += dC;
        st.G_m += dG;
        st.E_m += dE;
        st.valid = (st.cost <= B);
    }

    FAST_TARGET inline void apply_right_shift(State& st, int a, int L, int b,
                                              int64_t dCost, int64_t dG, int64_t dE) {
        int16_t tmp[MAXN];
        for (int t = 0; t < L; ++t) tmp[t] = st.pi[a + t];
        for (int p = a; p <= b - L; ++p) st.pi[p] = st.pi[p + L];
        for (int t = 0; t < L; ++t) st.pi[b - L + 1 + t] = tmp[t];
        sync_span(st, a, b);
        st.cost += dCost;
        st.G_m += dG;
        st.E_m += dE;
        st.valid = (st.cost <= B);
    }

    FAST_TARGET inline void apply_left_shift(State& st, int a, int L, int b,
                                             int64_t dCost, int64_t dG, int64_t dE) {
        int16_t tmp[MAXN];
        for (int t = 0; t < L; ++t) tmp[t] = st.pi[a + t];
        for (int p = a + L - 1; p >= b + L; --p) st.pi[p] = st.pi[p - L];
        for (int t = 0; t < L; ++t) st.pi[b + t] = tmp[t];
        sync_span(st, b, a + L - 1);
        st.cost += dCost;
        st.G_m += dG;
        st.E_m += dE;
        st.valid = (st.cost <= B);
    }

    FAST_TARGET inline void apply_pair_swap(State& st, int a, int b,
                                            int64_t dCost, int64_t dG, int64_t dE) {
        int16_t u = st.pi[a], v = st.pi[b];
        st.pi[a] = v;
        st.pi[b] = u;
        st.pos[v] = static_cast<int16_t>(a);
        st.pos[u] = static_cast<int16_t>(b);
        int32_t dO = O32[v] - O32[u];
        int32_t dP = pin32[v] - pin32[u];
        for (int p = a; p < b; ++p) {
            st.prefO32[p] += dO;
            st.prefP32[p] += dP;
        }
        st.tight_L.assign_bit(a, l[v] == a);
        st.tight_R.assign_bit(a, r[v] == a);
        st.tight_L.assign_bit(b, l[u] == b);
        st.tight_R.assign_bit(b, r[u] == b);
        st.cost += dCost;
        st.G_m += dG;
        st.E_m += dE;
        st.valid = (st.cost <= B);
    }

    // =========================================================================
    // O(1 + m) Barrier-Skipping Single-Node Relocate (m <= 3 isolated barriers)
    // =========================================================================
    struct RelocPlan {
        bool ok = false;
        bool right = true;
        int a = 0, b = 0, m = 0;
        int bars[3]{};
        int64_t dC = 0, dG = 0, dE = 0;
    };

    FAST_TARGET RelocPlan eval_relocate_one(const State& st, int a, int b) const {
        RelocPlan pl;
        if (a == b || b < 1 || b > N) return pl;
        int u = st.pi[a];
        if (b > a) {
            if (!can_move_right_to(st, u, b)) return pl;
            if (st.tight_L.test(b)) return pl;
            int cur = a + 1;
            while (cur <= b - 1) {
                int t = st.tight_L.next_one(cur, b - 1);
                if (t > b - 1) break;
                if (pl.m >= 3 || (pl.m > 0 && t < pl.bars[pl.m - 1] + 3)) return pl;
                int w = st.pi[t], z = st.pi[t + 1];
                if (l[z] > t - 1 || desc[w].test(z)) return pl;
                pl.bars[pl.m++] = t;
                cur = t + 1;
            }
            delta_shift_right(st, a, 1, b, pl.dC, pl.dG, pl.dE);
            for (int j = 0; j < pl.m; ++j) {
                int t = pl.bars[j];
                int w = st.pi[t], z = st.pi[t + 1];
                int L_nb = (t == a + 1) ? st.pi[a - 1] : st.pi[t - 1];
                int R_nb = (t == b - 1) ? u : st.pi[t + 2];
                pl.dC += O[z] * pin[w] - O[w] * pin[z];
                pl.dG += (getS(L_nb, z) + getS(z, w) + getS(w, R_nb)) -
                         (getS(L_nb, w) + getS(w, z) + getS(z, R_nb));
                pl.dE += (getR(L_nb, z) + getR(z, w) + getR(w, R_nb)) -
                         (getR(L_nb, w) + getR(w, z) + getR(z, R_nb));
            }
            pl.ok = true;
            pl.right = true;
            pl.a = a;
            pl.b = b;
            return pl;
        } else {
            if (!can_move_left_to(st, u, b)) return pl;
            if (st.tight_R.test(b)) return pl;
            int cur = b + 1;
            while (cur <= a - 1) {
                int t = st.tight_R.next_one(cur, a - 1);
                if (t > a - 1) break;
                if (pl.m >= 3 || (pl.m > 0 && t < pl.bars[pl.m - 1] + 3)) return pl;
                int z = st.pi[t - 1], w = st.pi[t];
                if (r[z] < t + 1 || desc[z].test(w)) return pl;
                pl.bars[pl.m++] = t;
                cur = t + 1;
            }
            delta_shift_left(st, a, 1, b, pl.dC, pl.dG, pl.dE);
            for (int j = 0; j < pl.m; ++j) {
                int t = pl.bars[j];
                int z = st.pi[t - 1], w = st.pi[t];
                int L_nb = (t == b + 1) ? u : st.pi[t - 2];
                int R_nb = (t == a - 1) ? st.pi[a + 1] : st.pi[t + 1];
                pl.dC += O[w] * pin[z] - O[z] * pin[w];
                pl.dG += (getS(L_nb, w) + getS(w, z) + getS(z, R_nb)) -
                         (getS(L_nb, z) + getS(z, w) + getS(w, R_nb));
                pl.dE += (getR(L_nb, w) + getR(w, z) + getR(z, R_nb)) -
                         (getR(L_nb, z) + getR(z, w) + getR(w, R_nb));
            }
            pl.ok = true;
            pl.right = false;
            pl.a = a;
            pl.b = b;
            return pl;
        }
    }

    FAST_TARGET inline void apply_reloc_plan(State& st, const RelocPlan& pl) {
        if (pl.m == 0) {
            if (pl.right) apply_right_shift(st, pl.a, 1, pl.b, pl.dC, pl.dG, pl.dE);
            else apply_left_shift(st, pl.a, 1, pl.b, pl.dC, pl.dG, pl.dE);
            return;
        }
        int64_t sC, sG, sE;
        if (pl.right) {
            delta_shift_right(st, pl.a, 1, pl.b, sC, sG, sE);
            apply_right_shift(st, pl.a, 1, pl.b, sC, sG, sE);
            for (int j = 0; j < pl.m; ++j) apply_adj_swap(st, pl.bars[j] - 1);
        } else {
            delta_shift_left(st, pl.a, 1, pl.b, sC, sG, sE);
            apply_left_shift(st, pl.a, 1, pl.b, sC, sG, sE);
            for (int j = 0; j < pl.m; ++j) apply_adj_swap(st, pl.bars[j]);
        }
    }

    // =========================================================================
    // O(1) Equal-Length Block Swap & O(1) 3-Slot Cycle Rotation (Bypass All Pinned Barriers!)
    // =========================================================================
    FAST_TARGET inline bool can_equal_block_swap(const State& st, int a, int b, int L) const {
        if (L < 1 || a < 1 || a + L > b || b + L - 1 > N) return false;
        int endB = b + L - 1;
        for (int t = 0; t < L; ++t) {
            int x = st.pi[a + t];
            int y = st.pi[b + t];
            if (b + t > r[x] || a + t < l[y]) return false;
            for (int e = red_out_beg[x], lim = red_out_beg[x + 1]; e < lim; ++e) {
                int pv = st.pos[red_out_csr[e]];
                if (pv >= a + L && pv <= endB) return false;
            }
            for (int e = red_in_beg[y], lim = red_in_beg[y + 1]; e < lim; ++e) {
                int pw = st.pos[red_in_csr[e]];
                if (pw >= a && pw <= b - 1) return false;
            }
        }
        return true;
    }

    FAST_TARGET inline void delta_equal_block_swap(const State& st, int a, int b, int L,
                                                   int64_t& dC, int64_t& dG, int64_t& dE) const {
        int64_t OA = range_O(st, a, a + L - 1), PA = range_P(st, a, a + L - 1);
        int64_t OM = range_O(st, a + L, b - 1), PM = range_P(st, a + L, b - 1);
        int64_t OB = range_O(st, b, b + L - 1), PB = range_P(st, b, b + L - 1);
        dC = (OB * PA - OA * PB) + (OB - OA) * PM + OM * (PA - PB);

        int pL = st.pi[a - 1], a1 = st.pi[a], aR = st.pi[a + L - 1];
        int b1 = st.pi[b], bR = st.pi[b + L - 1], nR = st.pi[b + L];
        if (b == a + L) {
            dG = (getS(pL, b1) + getS(bR, a1) + getS(aR, nR)) -
                 (getS(pL, a1) + getS(aR, b1) + getS(bR, nR));
            dE = (getR(pL, b1) + getR(bR, a1) + getR(aR, nR)) -
                 (getR(pL, a1) + getR(aR, b1) + getR(bR, nR));
        } else {
            int m1 = st.pi[a + L], mR = st.pi[b - 1];
            dG = (getS(pL, b1) + getS(bR, m1) + getS(mR, a1) + getS(aR, nR)) -
                 (getS(pL, a1) + getS(aR, m1) + getS(mR, b1) + getS(bR, nR));
            dE = (getR(pL, b1) + getR(bR, m1) + getR(mR, a1) + getR(aR, nR)) -
                 (getR(pL, a1) + getR(aR, m1) + getR(mR, b1) + getR(bR, nR));
        }
    }

    FAST_TARGET inline void apply_equal_block_swap(State& st, int a, int b, int L,
                                                   int64_t dCost, int64_t dG, int64_t dE) {
        int32_t dO32 = (st.prefO32[b + L - 1] - st.prefO32[b - 1]) -
                       (st.prefO32[a + L - 1] - st.prefO32[a - 1]);
        int32_t dP32 = (st.prefP32[b + L - 1] - st.prefP32[b - 1]) -
                       (st.prefP32[a + L - 1] - st.prefP32[a - 1]);
        for (int t = 0; t < L; ++t) std::swap(st.pi[a + t], st.pi[b + t]);
        sync_span(st, a, a + L - 1);
        for (int p = a + L; p < b; ++p) {
            st.prefO32[p] += dO32;
            st.prefP32[p] += dP32;
        }
        sync_span(st, b, b + L - 1);
        st.cost += dCost;
        st.G_m += dG;
        st.E_m += dE;
        st.valid = (st.cost <= B);
    }

    FAST_TARGET bool eval_3slot_perm(const State& st, int p1, int p2, int p3,
                                     int v1, int v2, int v3,
                                     int64_t& dC, int64_t& dG, int64_t& dE) const {
        if (p1 < l[v1] || p1 > r[v1] || p2 < l[v2] || p2 > r[v2] || p3 < l[v3] || p3 > r[v3]) return false;
        if (desc[v2].test(v1) || desc[v3].test(v1) || desc[v3].test(v2)) return false;

        const int vs[3] = {v1, v2, v3};
        const int ps[3] = {p1, p2, p3};
        for (int q = 0; q < 3; ++q) {
            int vq = vs[q], p_new = ps[q], p_old = st.pos[vq];
            if (p_new > p_old) {
                for (int e = red_out_beg[vq], lim = red_out_beg[vq + 1]; e < lim; ++e) {
                    int y = red_out_csr[e];
                    if (y != v1 && y != v2 && y != v3 && st.pos[y] <= p_new) return false;
                }
            } else if (p_new < p_old) {
                for (int e = red_in_beg[vq], lim = red_in_beg[vq + 1]; e < lim; ++e) {
                    int x = red_in_csr[e];
                    if (x != v1 && x != v2 && x != v3 && st.pos[x] >= p_new) return false;
                }
            }
        }

        int u1 = st.pi[p1], u2 = st.pi[p2], u3 = st.pi[p3];
        int64_t O12 = range_O(st, p1 + 1, p2 - 1), P12 = range_P(st, p1 + 1, p2 - 1);
        int64_t O23 = range_O(st, p2 + 1, p3 - 1), P23 = range_P(st, p2 + 1, p3 - 1);
        auto sub_c = [&](int x1, int x2, int x3) -> int64_t {
            return O[x1] * (P12 + pin[x2] + P23 + pin[x3]) +
                   O12 * (pin[x2] + pin[x3]) +
                   O[x2] * (P23 + pin[x3]) +
                   O23 * pin[x3];
        };
        dC = sub_c(v1, v2, v3) - sub_c(u1, u2, u3);

        int edges[6];
        int ec = 0;
        auto push_e = [&](int idx) {
            if (idx >= 1 && idx < N && (ec == 0 || edges[ec - 1] != idx)) edges[ec++] = idx;
        };
        push_e(p1 - 1); push_e(p1);
        push_e(p2 - 1); push_e(p2);
        push_e(p3 - 1); push_e(p3);

        auto new_at = [&](int idx) -> int {
            if (idx == p1) return v1;
            if (idx == p2) return v2;
            if (idx == p3) return v3;
            return st.pi[idx];
        };
        int64_t dg = 0, de = 0;
        for (int i = 0; i < ec; ++i) {
            int k = edges[i];
            int oa = st.pi[k], ob = st.pi[k + 1];
            int na = new_at(k), nb = new_at(k + 1);
            dg += getS(na, nb) - getS(oa, ob);
            de += getR(na, nb) - getR(oa, ob);
        }
        dG = dg;
        dE = de;
        return true;
    }

    FAST_TARGET inline void apply_3slot_perm(State& st, int p1, int p2, int p3,
                                             int v1, int v2, int v3,
                                             int64_t dCost, int64_t dG, int64_t dE) {
        int u1 = st.pi[p1], u2 = st.pi[p2];
        st.pi[p1] = static_cast<int16_t>(v1);
        st.pi[p2] = static_cast<int16_t>(v2);
        st.pi[p3] = static_cast<int16_t>(v3);
        st.pos[v1] = static_cast<int16_t>(p1);
        st.pos[v2] = static_cast<int16_t>(p2);
        st.pos[v3] = static_cast<int16_t>(p3);

        int32_t dO1 = O32[v1] - O32[u1];
        int32_t dP1 = pin32[v1] - pin32[u1];
        int32_t dO12 = dO1 + (O32[v2] - O32[u2]);
        int32_t dP12 = dP1 + (pin32[v2] - pin32[u2]);
        for (int p = p1; p < p2; ++p) {
            st.prefO32[p] += dO1;
            st.prefP32[p] += dP1;
        }
        for (int p = p2; p < p3; ++p) {
            st.prefO32[p] += dO12;
            st.prefP32[p] += dP12;
        }
        st.tight_L.assign_bit(p1, l[v1] == p1);
        st.tight_R.assign_bit(p1, r[v1] == p1);
        st.tight_L.assign_bit(p2, l[v2] == p2);
        st.tight_R.assign_bit(p2, r[v2] == p2);
        st.tight_L.assign_bit(p3, l[v3] == p3);
        st.tight_R.assign_bit(p3, r[v3] == p3);

        st.cost += dCost;
        st.G_m += dG;
        st.E_m += dE;
        st.valid = (st.cost <= B);
    }

    inline void sort_3slot(int (&ps)[3], int (&vs)[3]) const {
        if (ps[0] > ps[1]) { std::swap(ps[0], ps[1]); std::swap(vs[0], vs[1]); }
        if (ps[1] > ps[2]) { std::swap(ps[1], ps[2]); std::swap(vs[1], vs[2]); }
        if (ps[0] > ps[1]) { std::swap(ps[0], ps[1]); std::swap(vs[0], vs[1]); }
    }

    // Affine-covariant true synergy threshold (100% invariant to negative risk baselines & flat zero-S rows!)
    inline double edge_good_thr(int u, double eta = 0.24) const {
        return row_med_e[u] + eta * std::max(0.0, row_top_e[u] - row_med_e[u]) + 1e-9;
    }

    // =========================================================================
    // Dual-Granularity (Single-Node + Super-Node Intact-Chain) 30x Narrow-Band O(N^2) Two-Chain Exact DP
    // =========================================================================
    HOT_NOINL bool optimize_two_chain_dp(State& st, int color_mode, bool pure_min_cost) {
        if (N < 4 || timer.elapsed() >= HARD_DEADLINE_SEC) return false;

        double alpha = safe_inv_QG(st.G_m);
        uint8_t col[MAXN]{};

        if (color_mode == 0) {
            for (int k = 1; k <= N; ++k) col[k] = static_cast<uint8_t>(rng.next_u32() & 1);
        } else if (color_mode == 1) {
            for (int k = 1; k <= N; ++k) col[k] = static_cast<uint8_t>(k & 1);
        } else if (color_mode == 2) {
            // Natural good-chain preserving coloring: switch ONLY at weak edges (never chop long good chains!)
            double evals[MAXN], tmp_e[MAXN];
            for (int k = 1; k < N; ++k) {
                evals[k] = e_val(alpha, st.pi[k], st.pi[k + 1]);
                tmp_e[k - 1] = evals[k];
            }
            std::nth_element(tmp_e, tmp_e + (N - 1) / 3, tmp_e + (N - 1));
            double cut_thr = tmp_e[(N - 1) / 3];
            uint8_t cur_c = static_cast<uint8_t>(rng.next_u32() & 1);
            for (int k = 1; k <= N; ++k) {
                col[k] = cur_c;
                if (k < N && evals[k] <= cut_thr && (rng.next_u32() & 3) != 0) cur_c ^= 1;
            }
        } else if (color_mode == 3) {
            // Single-node candidate conflict-pair coloring (v8 fidelity: pulls blocked pairs together across any neighbor!)
            for (int tries = 0; tries < N / 3 + 4; ++tries) {
                int k = rng.randint(1, N - 1);
                int u = st.pi[k];
                if (cand_out_sz[u] == 0) continue;
                int v = cand_out[u][rng.randint(0, std::min(5, cand_out_sz[u]) - 1)];
                int pv = st.pos[v];
                if (pv == k + 1) continue;
                col[k] = 0;
                col[pv] = 1;
                int lo = std::min(k, pv) + 1, hi = std::max(k, pv) - 1;
                for (int p = lo; p <= hi; ++p) {
                    if (col[p] == 0 && (rng.next_u32() & 1)) col[p] = 1;
                }
            }
            for (int k = 1; k <= N; ++k) {
                if ((rng.next_u32() & 7) == 0) col[k] ^= 1;
            }
        } else if (color_mode == 4) {
            // Worst-edge node extraction (~25% worst nodes in B, ~75% intact backbone in A)
            std::pair<double, int> bad[MAXN];
            for (int k = 1; k <= N; ++k) {
                double lv = (k > 1) ? e_val(alpha, st.pi[k - 1], st.pi[k]) : 0.0;
                double rv = (k < N) ? e_val(alpha, st.pi[k], st.pi[k + 1]) : 0.0;
                bad[k - 1] = {lv + rv + 1e-4 * rng.next_double(), k};
            }
            int pick = std::clamp(N / 4, 2, N - 2);
            std::nth_element(bad, bad + pick, bad + N);
            for (int i = 0; i < pick; ++i) col[bad[i].second] = 1;
        } else if (color_mode == 5) {
            // Single-node WSPT median split with jitter (v8 fidelity: extracts individual high-O/pin cost outliers!)
            double ratios[MAXN];
            for (int k = 1; k <= N; ++k) ratios[k - 1] = wspt_ratio[st.pi[k]];
            std::nth_element(ratios, ratios + N / 2, ratios + N);
            double med_r = ratios[N / 2];
            for (int k = 1; k <= N; ++k) {
                uint8_t c = (wspt_ratio[st.pi[k]] > med_r) ? 1 : 0;
                if ((rng.next_u32() & 7) == 0) c ^= 1;
                col[k] = c;
            }
        } else if (color_mode == 6) {
            // Bidirectional Destination-Monotone Non-Crossing Candidate-Bridge Intact Micro-Chain Extraction!
            int bL[MAXN], bR[MAXN];
            int nb = 0;
            for (int k = 1; k <= N;) {
                if (l[st.pi[k]] == r[st.pi[k]]) { ++k; continue; }
                int q = k;
                while (q < N && (q - k + 1) < 5 && l[st.pi[q + 1]] < r[st.pi[q + 1]] &&
                       e_val(alpha, st.pi[q], st.pi[q + 1]) >= edge_good_thr(st.pi[q], 0.25)) {
                    ++q;
                }
                bL[nb] = k;
                bR[nb] = q;
                ++nb;
                k = q + 1;
            }
            bool use_in_dir = ((rng.next_u32() & 1) != 0);
            int picked = 0, last_pv = 0, last_r = -4;
            bool lockA[MAXN]{};
            int start_b = (nb > 4) ? rng.randint(0, std::min(4, nb - 1)) : 0;
            for (int b = start_b; b < nb; ++b) {
                if (bL[b] <= last_r + 3) continue;
                bool hitA = false;
                for (int p = bL[b]; p <= bR[b]; ++p) if (lockA[p]) { hitA = true; break; }
                if (hitA) continue;
                int best_pv = N + 5;
                if (!use_in_dir) {
                    int u = st.pi[bR[b]];
                    int lim = std::min(4, cand_out_sz[u]);
                    for (int ci = 0; ci < lim; ++ci) {
                        int pv = st.pos[cand_out[u][ci]];
                        if ((pv < bL[b] || pv > bR[b] + 1) && col[pv] == 0 && pv > last_pv + 2 && pv < best_pv) best_pv = pv;
                    }
                } else {
                    int w = st.pi[bL[b]];
                    int lim = std::min(4, cand_in_sz[w]);
                    for (int ci = 0; ci < lim; ++ci) {
                        int px = st.pos[cand_in[w][ci]];
                        if ((px < bL[b] - 1 || px > bR[b]) && col[px] == 0 && px > last_pv + 2 && px < best_pv) best_pv = px;
                    }
                }
                if (best_pv <= N) {
                    for (int p = bL[b]; p <= bR[b]; ++p) col[p] = 1;
                    lockA[best_pv] = true;
                    last_pv = best_pv;
                    last_r = bR[b];
                    ++picked;
                }
            }
            if (picked < 2 && nb >= 2) {
                std::pair<double, int> scs[MAXN];
                for (int b = 0; b < nb; ++b) {
                    int p1 = bL[b], p2 = bR[b];
                    double s1 = (p1 > 1) ? e_val(alpha, st.pi[p1 - 1], st.pi[p1]) : 0.0;
                    double s2 = (p2 < N) ? e_val(alpha, st.pi[p2], st.pi[p2 + 1]) : 0.0;
                    scs[b] = {s1 + s2 + 5e-4 * rng.next_double(), b};
                }
                std::sort(scs, scs + nb);
                int min_g = std::max(4, N / 18);
                int want = std::clamp(N / 22, 2, 18);
                for (int i = 0; i < nb && picked < want; ++i) {
                    int b = scs[i].second;
                    bool clash = false;
                    for (int p = std::max(1, bL[b] - min_g); p <= std::min(N, bR[b] + min_g); ++p) {
                        if (col[p] == 1) { clash = true; break; }
                    }
                    if (!clash) {
                        for (int p = bL[b]; p <= bR[b]; ++p) col[p] = 1;
                        ++picked;
                    }
                }
            }
        } else if (color_mode == 7) {
            // Super-Node Intact-Chain Smith-WSPT Split: affine-covariant pure synergy chains sorted by range_O / range_P!
            int bL[MAXN], bR[MAXN];
            double br[MAXN], tmp_r[MAXN];
            int nb = 0;
            double eta = 0.36 * rng.next_double();
            for (int k = 1; k <= N;) {
                int q = k;
                if (l[st.pi[k]] < r[st.pi[k]]) {
                    while (q < N && (q - k + 1) < 18 && l[st.pi[q + 1]] < r[st.pi[q + 1]] &&
                           e_val(alpha, st.pi[q], st.pi[q + 1]) >= edge_good_thr(st.pi[q], eta)) {
                        ++q;
                    }
                }
                bL[nb] = k;
                bR[nb] = q;
                br[nb] = static_cast<double>(range_O(st, k, q)) /
                         static_cast<double>(std::max<int64_t>(1, range_P(st, k, q)));
                tmp_r[nb] = br[nb];
                ++nb;
                k = q + 1;
            }
            std::nth_element(tmp_r, tmp_r + nb / 2, tmp_r + nb);
            double med_r = tmp_r[nb / 2];
            for (int b = 0; b < nb; ++b) {
                uint8_t c = (br[b] > med_r) ? 1 : 0;
                if ((rng.next_u32() & 7) == 0) c ^= 1;
                for (int p = bL[b]; p <= bR[b]; ++p) col[p] = c;
            }
        } else {
            // Mode 8: Intact-chain bidirectional candidate-conflict 2-coloring
            int cid[MAXN]{}, chead_u[MAXN]{}, ctail_u[MAXN]{};
            int nc = 0;
            for (int k = 1; k <= N;) {
                int q = k;
                while (q < N && (q - k + 1) < 7 && l[st.pi[q]] < r[st.pi[q]] && l[st.pi[q + 1]] < r[st.pi[q + 1]] &&
                       e_val(alpha, st.pi[q], st.pi[q + 1]) >= edge_good_thr(st.pi[q], 0.24)) {
                    ++q;
                }
                for (int p = k; p <= q; ++p) cid[p] = nc;
                chead_u[nc] = st.pi[k];
                ctail_u[nc] = st.pi[q];
                ++nc;
                k = q + 1;
            }
            int c_col[MAXN];
            std::fill_n(c_col, nc, -1);
            for (int tr = 0; tr < nc / 2 + 6; ++tr) {
                int b = rng.randint(0, nc - 1);
                int bv = b;
                if ((tr & 1) == 0) {
                    int u = ctail_u[b];
                    if (cand_out_sz[u] == 0) continue;
                    int v = cand_out[u][rng.randint(0, std::min(5, cand_out_sz[u]) - 1)];
                    bv = cid[st.pos[v]];
                } else {
                    int w = chead_u[b];
                    if (cand_in_sz[w] == 0) continue;
                    int x = cand_in[w][rng.randint(0, std::min(5, cand_in_sz[w]) - 1)];
                    bv = cid[st.pos[x]];
                }
                if (bv == b) continue;
                if (c_col[b] < 0 && c_col[bv] < 0) {
                    c_col[b] = static_cast<int>(rng.next_u32() & 1);
                    c_col[bv] = c_col[b] ^ 1;
                } else if (c_col[b] < 0) {
                    c_col[b] = c_col[bv] ^ 1;
                } else if (c_col[bv] < 0) {
                    c_col[bv] = c_col[b] ^ 1;
                }
            }
            for (int b = 0; b < nc; ++b) {
                if (c_col[b] < 0) {
                    c_col[b] = (b > 0 && (rng.next_u32() & 3) != 0) ? (c_col[b - 1] ^ 1) : static_cast<int>(rng.next_u32() & 1);
                }
            }
            for (int k = 1; k <= N; ++k) col[k] = static_cast<uint8_t>(c_col[cid[k]]);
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
                if (anc[u].test(B_ch[j])) { needB[i] = j; break; }
            }
        }
        for (int j = 1; j <= n; ++j) {
            int v = B_ch[j];
            for (int i = m; i >= 1; --i) {
                if (anc[v].test(A[i])) { needA[j] = i; break; }
            }
        }

        // Pre-clip monotone reachable band [j_lo_band[i], j_hi_band[i]] (DAG + [l, r] window pruning!)
        int pref_nb = 0;
        for (int i = 0; i <= m; ++i) {
            if (i > 0 && needB[i] > pref_nb) pref_nb = needB[i];
            int lo = pref_nb;
            if (i > 0 && l[A[i]] - i > lo) lo = l[A[i]] - i;
            if (i > 0 && j_lo_band[i - 1] > lo) lo = j_lo_band[i - 1];
            j_lo_band[i] = lo;
            j_hi_band[i] = (i < m) ? std::min(n, r[A[i + 1]] - i - 1) : n;
        }
        int pref_na = 0;
        for (int j = 1; j <= n; ++j) {
            if (needA[j] > pref_na) pref_na = needA[j];
            int req_i = std::max(pref_na, l[B_ch[j]] - j);
            for (int i = 0; i < req_i && i <= m; ++i) {
                if (j - 1 < j_hi_band[i]) j_hi_band[i] = j - 1;
            }
            if (j <= n) {
                int max_i = r[B_ch[j]] - j;
                for (int i = std::max(0, max_i + 1); i <= m; ++i) {
                    if (j > j_lo_band[i]) j_lo_band[i] = j;
                }
            }
        }
        for (int i = 1; i <= m; ++i) j_lo_band[i] = std::max(j_lo_band[i], j_lo_band[i - 1]);
        for (int i = m - 1; i >= 0; --i) j_hi_band[i] = std::min(j_hi_band[i], j_hi_band[i + 1]);

        const int stride = n + 1;
        static constexpr double NEG_INF = -1e30;

        if (!pure_min_cost && st.cost > B) pure_min_cost = true;
        const double base_mults[] = {1.0, 3.2, 14.0, 65.0, 320.0};

        double best_obj = exact_log_obj(st.G_m, st.E_m, st.cost);
        int64_t best_cost = st.cost;
        bool improved = false;
        State best_cand;

        auto solve_tc_gamma = [&](double gamma, State& tc_out) -> bool {
            double w_alpha = pure_min_cost ? 0.0 : alpha;
            double w_beta = pure_min_cost ? 0.0 : 0.000002;

            for (int i = 0; i <= m; ++i) {
                int lo = j_lo_band[i], hi = j_hi_band[i];
                if (lo <= hi) {
                    int base = i * stride + lo;
                    int len = hi - lo + 1;
                    std::fill_n(tc_sc[0] + base, len, NEG_INF);
                    std::fill_n(tc_sc[1] + base, len, NEG_INF);
                }
            }

            if (0 >= j_lo_band[1] && 0 <= j_hi_band[1] && needB[1] == 0 && l[A[1]] <= 1 && 1 <= r[A[1]]) {
                tc_sc[0][1 * stride + 0] = 0.0;
                tc_from[0][1 * stride + 0] = 0;
            }
            if (1 >= j_lo_band[0] && 1 <= j_hi_band[0] && needA[1] == 0 && l[B_ch[1]] <= 1 && 1 <= r[B_ch[1]]) {
                tc_sc[1][0 * stride + 1] = 0.0;
                tc_from[1][0 * stride + 1] = 1;
            }

            for (int i = 0; i <= m; ++i) {
                int jlo = j_lo_band[i], jhi = j_hi_band[i];
                if (jlo > jhi) continue;
                int row = i * stride;
                int next_row = (i + 1) * stride;
                int u_cur = (i > 0) ? A[i] : 0;
                int u_nxt = (i < m) ? A[i + 1] : 0;
                int nb = (i < m) ? needB[i + 1] : 0;
                int lu_nxt = (i < m) ? l[u_nxt] : 0;
                int ru_nxt = (i < m) ? r[u_nxt] : 0;
                int nj_lo = (i < m) ? j_lo_band[i + 1] : (n + 1);
                int nj_hi = (i < m) ? j_hi_band[i + 1] : -1;
                int64_t o_i = pOA[i];

                for (int j = jlo; j <= jhi; ++j) {
                    if (i == 0 && j == 0) continue;
                    int cell = row + j;
                    double sc0 = tc_sc[0][cell];
                    double sc1 = tc_sc[1][cell];
                    if (sc0 <= NEG_INF * 0.5 && sc1 <= NEG_INF * 0.5) continue;

                    int t = i + j + 1;
                    int64_t curO = o_i + pOB[j];
                    int v_cur = (j > 0) ? B_ch[j] : 0;

                    if (i < m && j >= nb && j >= nj_lo && j <= nj_hi && lu_nxt <= t && t <= ru_nxt) {
                        double c_pen = gamma * static_cast<double>(pin[u_nxt] * curO);
                        double best_t = NEG_INF;
                        uint8_t best_f = 0;
                        if (sc0 > NEG_INF * 0.5) {
                            best_t = sc0 + w_alpha * getS(u_cur, u_nxt) - w_beta * getR(u_cur, u_nxt) - c_pen;
                        }
                        if (sc1 > NEG_INF * 0.5) {
                            double c1 = sc1 + w_alpha * getS(v_cur, u_nxt) - w_beta * getR(v_cur, u_nxt) - c_pen;
                            if (c1 > best_t) { best_t = c1; best_f = 1; }
                        }
                        int dst = next_row + j;
                        if (best_t > tc_sc[0][dst]) {
                            tc_sc[0][dst] = best_t;
                            tc_from[0][dst] = best_f;
                        }
                    }

                    if (j < n && j + 1 <= jhi) {
                        int v_nxt = B_ch[j + 1];
                        if (i >= needA[j + 1] && l[v_nxt] <= t && t <= r[v_nxt]) {
                            double c_pen = gamma * static_cast<double>(pin[v_nxt] * curO);
                            double best_t = NEG_INF;
                            uint8_t best_f = 0;
                            if (sc0 > NEG_INF * 0.5) {
                                best_t = sc0 + w_alpha * getS(u_cur, v_nxt) - w_beta * getR(u_cur, v_nxt) - c_pen;
                            }
                            if (sc1 > NEG_INF * 0.5) {
                                double c1 = sc1 + w_alpha * getS(v_cur, v_nxt) - w_beta * getR(v_cur, v_nxt) - c_pen;
                                if (c1 > best_t) { best_t = c1; best_f = 1; }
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

            if (n < j_lo_band[m] || n > j_hi_band[m]) return false;
            int end_cell = m * stride + n;
            int end_s = (tc_sc[1][end_cell] > tc_sc[0][end_cell]) ? 1 : 0;
            if (tc_sc[end_s][end_cell] <= NEG_INF * 0.5) return false;

            int ci = m, cj = n, cs = end_s;
            for (int pos_k = N; pos_k >= 1; --pos_k) {
                int cell = ci * stride + cj;
                uint8_t prev_s = tc_from[cs][cell];
                if (cs == 0) tc_out.pi[pos_k] = static_cast<int16_t>(A[ci--]);
                else tc_out.pi[pos_k] = static_cast<int16_t>(B_ch[cj--]);
                cs = prev_s;
            }
            eval_full(tc_out);
            return true;
        };

        if (pure_min_cost) {
            State cand;
            if (solve_tc_gamma(1.0, cand) && check_dag_pos_only(cand) && cand.cost < best_cost) {
                best_cost = cand.cost;
                best_cand = cand;
                improved = true;
            }
        } else {
            double g_over = inv_B;
            for (int gi = 0; gi < 5; ++gi) {
                if (timer.elapsed() >= HARD_DEADLINE_SEC) break;
                double gamma = inv_B * base_mults[gi];
                State cand;
                if (!solve_tc_gamma(gamma, cand)) break;
                if (cand.valid) {
                    double obj = exact_log_obj(cand.G_m, cand.E_m, cand.cost);
                    if (obj > best_obj + 1e-13) {
                        best_obj = obj;
                        best_cand = cand;
                        improved = true;
                    }
                    if (gi > 0 && timer.elapsed() < HARD_DEADLINE_SEC) {
                        // 2-step KKT shadow-price geometric bisection right at Cost ~= B!
                        double glo = g_over, ghi = gamma;
                        for (int bi = 0; bi < 2 && timer.elapsed() < HARD_DEADLINE_SEC; ++bi) {
                            double g_mid = std::sqrt(glo * ghi);
                            State cmid;
                            if (!solve_tc_gamma(g_mid, cmid)) break;
                            if (cmid.valid) {
                                double omid = exact_log_obj(cmid.G_m, cmid.E_m, cmid.cost);
                                if (omid > best_obj + 1e-13) {
                                    best_obj = omid;
                                    best_cand = cmid;
                                    improved = true;
                                }
                                ghi = g_mid;
                            } else {
                                glo = g_mid;
                            }
                        }
                    }
                    break;
                }
                g_over = gamma;
            }
        }

        if (improved) {
            st = best_cand;
            if (st.valid) update_global_best(st);
        }
        return improved;
    }

    // =========================================================================
    // Bidirectional (Prefix Order-Ideal & Suffix Order-Filter) A*-Potential Parent-Merge Exact DP
    // =========================================================================
    NOINL bool optimize_parent_merge_dp(const State& pA, const State& pB, State& out_best, bool backward = false) {
        if (N < 4 || timer.elapsed() >= HARD_DEADLINE_SEC) return false;
        if (edge_overlap_count(pA, pB) >= N - 2) return false;

        int16_t seqA[MAXN], seqB[MAXN];
        int posA[MAXN], posB[MAXN];
        for (int k = 1; k <= N; ++k) {
            seqA[k] = backward ? pA.pi[N + 1 - k] : pA.pi[k];
            seqB[k] = backward ? pB.pi[N + 1 - k] : pB.pi[k];
            posA[seqA[k]] = k;
            posB[seqB[k]] = k;
        }

        double alpha = safe_inv_QG(std::max(pA.G_m, pB.G_m));
        const double pm_mults[] = {1.0, 4.0, 22.0, 140.0};
        static constexpr int PM_BEAM = 512;

        double ref_obj = std::max(exact_log_obj(pA.G_m, pA.E_m, pA.cost),
                                  exact_log_obj(pB.G_m, pB.E_m, pB.cost));
        bool improved = false;

        auto solve_pm_gamma = [&](double gamma, bool& out_best_feas) -> bool {
            out_best_feas = false;
            for (int t = 0; t <= N; ++t) pm_layers[t].clear();
            ++pm_ver;
            if (pm_ver == 0) {
                std::memset(pm_vis, 0, sizeof(pm_vis));
                pm_ver = 1;
            }

            pm_layers[0].push_back({0, 0, 0, -1, 0, 0.0});
            bool dead = false;

            for (int t = 0; t < N; ++t) {
                auto& curL = pm_layers[t];
                if (curL.empty()) { dead = true; break; }
                if (static_cast<int>(curL.size()) > PM_BEAM) {
                    std::nth_element(curL.begin(), curL.begin() + PM_BEAM, curL.end(),
                                     [](const PMNode& a, const PMNode& b) { return a.score > b.score; });
                    curL.resize(PM_BEAM);
                }
                auto& nxtL = pm_layers[t + 1];
                int slot = backward ? (N - t) : (t + 1);

                auto push_trans = [&](int ni, int nj, int br, int u, int32_t pidx, int64_t nW, double nsc) {
                    int cell = ni * MAX_TC_STRIDE + nj;
                    if (pm_vis[cell] != pm_ver) {
                        pm_vis[cell] = pm_ver;
                        pm_idx[0][cell] = -1;
                        pm_idx[1][cell] = -1;
                    }
                    int32_t& slot_idx = pm_idx[br][cell];
                    if (slot_idx == -1) {
                        slot_idx = static_cast<int32_t>(nxtL.size());
                        nxtL.push_back({static_cast<int16_t>(ni), static_cast<int16_t>(nj),
                                        static_cast<int16_t>(u), pidx, nW, nsc});
                    } else if (nsc > nxtL[slot_idx].score) {
                        nxtL[slot_idx] = {static_cast<int16_t>(ni), static_cast<int16_t>(nj),
                                          static_cast<int16_t>(u), pidx, nW, nsc};
                    }
                };

                for (int pidx = 0; pidx < static_cast<int>(curL.size()); ++pidx) {
                    const PMNode nd = curL[pidx];
                    int i = nd.i, j = nd.j;

                    int ia = i + 1;
                    while (ia <= N && posB[seqA[ia]] <= j) ++ia;
                    if (ia <= N) {
                        int u = seqA[ia];
                        if (l[u] <= slot && slot <= r[u]) {
                            int jb = j;
                            while (jb > 0 && posA[seqB[jb]] <= ia) --jb;
                            int64_t step_c = (backward ? O[u] : pin[u]) * nd.curW;
                            int64_t nW = nd.curW + (backward ? pin[u] : O[u]);
                            double sc = nd.score - gamma * static_cast<double>(step_c);
                            if (nd.last_u > 0) sc += backward ? e_val(alpha, u, nd.last_u) : e_val(alpha, nd.last_u, u);
                            push_trans(ia, jb, 0, u, pidx, nW, sc);
                        }
                    }

                    int jb = j + 1;
                    while (jb <= N && posA[seqB[jb]] <= i) ++jb;
                    if (jb <= N) {
                        int v = seqB[jb];
                        if (v != (ia <= N ? seqA[ia] : -1) && l[v] <= slot && slot <= r[v]) {
                            int ia2 = i;
                            while (ia2 > 0 && posB[seqA[ia2]] <= jb) --ia2;
                            int64_t step_c = (backward ? O[v] : pin[v]) * nd.curW;
                            int64_t nW = nd.curW + (backward ? pin[v] : O[v]);
                            double sc = nd.score - gamma * static_cast<double>(step_c);
                            if (nd.last_u > 0) sc += backward ? e_val(alpha, v, nd.last_u) : e_val(alpha, nd.last_u, v);
                            push_trans(ia2, jb, 1, v, pidx, nW, sc);
                        }
                    }
                }
            }

            if (dead || pm_layers[N].empty()) return false;
            const auto& endL = pm_layers[N];
            int best_fidx = 0;
            for (int fidx = 1; fidx < static_cast<int>(endL.size()); ++fidx) {
                if (endL[fidx].score > endL[best_fidx].score) best_fidx = fidx;
            }
            for (int fidx = 0; fidx < static_cast<int>(endL.size()); ++fidx) {
                State cand;
                int cur = fidx;
                for (int s = N; s >= 1; --s) {
                    int dst_s = backward ? (N + 1 - s) : s;
                    cand.pi[dst_s] = pm_layers[s][cur].last_u;
                    cur = pm_layers[s][cur].prev_idx;
                }
                eval_full(cand);
                if (cand.valid) {
                    if (fidx == best_fidx) out_best_feas = true;
                    double obj = exact_log_obj(cand.G_m, cand.E_m, cand.cost);
                    if (obj > ref_obj + 1e-13) {
                        ref_obj = obj;
                        out_best = cand;
                        improved = true;
                    }
                }
            }
            return true;
        };

        double g_over = inv_B;
        for (int gi = 0; gi < 4 && timer.elapsed() < HARD_DEADLINE_SEC; ++gi) {
            double gamma = inv_B * pm_mults[gi];
            bool bfeas = false;
            if (!solve_pm_gamma(gamma, bfeas)) break;
            if (bfeas) {
                if (gi > 0 && timer.elapsed() < HARD_DEADLINE_SEC) {
                    bool d2 = false;
                    solve_pm_gamma(std::sqrt(g_over * gamma), d2);
                }
                break;
            }
            g_over = gamma;
        }
        if (improved) archive_elite(out_best);
        return improved;
    }

    // =========================================================================
    // Static Flat Exact Held-Karp Subset DP (K <= 12: Contiguous & Scattered!)
    // =========================================================================
    inline void ext_bounds_mask(const State& st, const Bit512& mask, int u, int lb, int rb, int& lo, int& hi) const {
        lo = std::max(lb, l[u]);
        hi = std::min(rb, r[u]);
        for (int w = 0; w < 8; ++w) {
            uint64_t m = anc[u].w[w] & ~mask.w[w];
            while (m) {
                int x = (w << 6) + __builtin_ctzll(m);
                if (x >= 1 && x <= N && st.pos[x] + 1 > lo) lo = st.pos[x] + 1;
                m &= m - 1;
            }
            uint64_t dm = desc[u].w[w] & ~mask.w[w];
            while (dm) {
                int y = (w << 6) + __builtin_ctzll(dm);
                if (y >= 1 && y <= N && st.pos[y] - 1 < hi) hi = st.pos[y] - 1;
                dm &= dm - 1;
            }
        }
    }

    NOINL bool optimize_slots_exact_dp(State& st, const int* slots, int K, bool pure_min_cost) {
        if (K <= 1 || K > HK_MAXK) return false;

        int nodes[HK_MAXK];
        Bit512 S_mask;
        bool is_active[MAXN]{};
        for (int i = 0; i < K; ++i) {
            int p = slots[i];
            nodes[i] = st.pi[p];
            S_mask.set(nodes[i]);
            is_active[p] = true;
        }

        int fix_lo[HK_MAXK], fix_hi[HK_MAXK];
        uint32_t local_pred[HK_MAXK]{};
        for (int i = 0; i < K; ++i) {
            int u = nodes[i];
            ext_bounds_mask(st, S_mask, u, 1, N, fix_lo[i], fix_hi[i]);
            for (int j = 0; j < K; ++j) {
                if (i != j && anc[u].test(nodes[j])) local_pred[i] |= (1U << j);
            }
        }

        int64_t fix_prefO[MAXN]{}, fix_sufP[MAXN]{};
        for (int p = 1; p <= N; ++p) fix_prefO[p] = fix_prefO[p - 1] + (is_active[p] ? 0 : O[st.pi[p]]);
        for (int p = N; p >= 1; --p) fix_sufP[p] = fix_sufP[p + 1] + (is_active[p] ? 0 : pin[st.pi[p]]);

        int64_t c_fix[HK_MAXK][HK_MAXK]{};
        uint32_t valid_slot_mask[HK_MAXK]{};
        for (int step = 0; step < K; ++step) {
            int p = slots[step];
            int64_t fO = fix_prefO[p - 1], fP = fix_sufP[p + 1];
            for (int i = 0; i < K; ++i) {
                int u = nodes[i];
                c_fix[i][step] = pin[u] * fO + O[u] * fP;
                if (fix_lo[i] <= p && p <= fix_hi[i]) valid_slot_mask[step] |= (1U << i);
            }
        }

        int64_t old_sub_cost = 0, run_O = 0, old_sub_G = 0, old_sub_E = 0;
        for (int step = 0; step < K; ++step) {
            int u = nodes[step], p = slots[step];
            old_sub_cost += c_fix[step][step] + pin[u] * run_O;
            run_O += O[u];
            int fl = (step == 0 || slots[step] > slots[step - 1] + 1) ? st.pi[p - 1] : nodes[step - 1];
            old_sub_G += getS(fl, u);
            old_sub_E += getR(fl, u);
            if (step == K - 1 || slots[step + 1] > p + 1) {
                int fr = st.pi[p + 1];
                old_sub_G += getS(u, fr);
                old_sub_E += getR(u, fr);
            }
        }

        const uint32_t FULL = (1U << K);
        hk_maskO[0] = 0;
        for (uint32_t m = 1; m < FULL; ++m) {
            int b = __builtin_ctz(m);
            hk_maskO[m] = hk_maskO[m ^ (1U << b)] + O[nodes[b]];
        }

        if (!pure_min_cost && st.cost > B) pure_min_cost = true;
        double alpha = safe_inv_QG(st.G_m);
        const double gammas[] = {inv_B, inv_B * 3.2, inv_B * 14.0, inv_B * 65.0, inv_B * 300.0};
        static constexpr double NEG_INF = -1e30;

        bool improved = false;
        int best_order[HK_MAXK]{};
        double best_exact_obj = exact_log_obj(st.G_m, st.E_m, st.cost);
        int64_t best_new_cost = st.cost;

        auto solve_hk_gamma = [&](double gamma, bool& out_unc_feas) -> bool {
            out_unc_feas = false;
            double w_alpha = pure_min_cost ? 0.0 : alpha;
            double w_beta = pure_min_cost ? 0.0 : 0.000002;

            for (uint32_t m = 0; m < FULL; ++m) {
                for (int i = 0; i < K; ++i) hk_dp[m][i] = NEG_INF;
            }

            int p0 = slots[0];
            int fl0 = st.pi[p0 - 1];
            bool gap_r0 = (K == 1 || slots[1] > p0 + 1);
            int fr0 = gap_r0 ? st.pi[p0 + 1] : 0;

            for (int i = 0; i < K; ++i) {
                if (local_pred[i] != 0 || !(valid_slot_mask[0] & (1U << i))) continue;
                int u = nodes[i];
                int64_t scost = c_fix[i][0];
                double sc = -gamma * static_cast<double>(scost) + w_alpha * getS(fl0, u) - w_beta * getR(fl0, u);
                if (gap_r0) sc += w_alpha * getS(u, fr0) - w_beta * getR(u, fr0);
                hk_dp[1U << i][i] = sc;
                hk_cost[1U << i][i] = scost;
                hk_par[1U << i][i] = 255;
            }

            for (uint32_t mask = 1; mask < FULL - 1; ++mask) {
                int step = __builtin_popcount(mask);
                int p = slots[step];
                bool gap_l = (p > slots[step - 1] + 1);
                bool gap_r = (step == K - 1 || slots[step + 1] > p + 1);
                int fl = gap_l ? st.pi[p - 1] : 0;
                int fr = gap_r ? st.pi[p + 1] : 0;
                uint32_t cand_base = ((FULL - 1U) ^ mask) & valid_slot_mask[step];
                if (!cand_base) continue;
                int64_t sumO_prev = hk_maskO[mask];

                if (gap_l) {
                    int best_l = -1;
                    double best_sc = NEG_INF;
                    uint32_t m_in = mask;
                    while (m_in) {
                        int last = __builtin_ctz(m_in);
                        m_in &= m_in - 1;
                        if (hk_dp[mask][last] > best_sc) {
                            best_sc = hk_dp[mask][last];
                            best_l = last;
                        }
                    }
                    if (best_l < 0) continue;
                    int64_t base_c = hk_cost[mask][best_l];
                    uint32_t cand = cand_base;
                    while (cand) {
                        int nxt = __builtin_ctz(cand);
                        cand &= cand - 1;
                        if ((local_pred[nxt] & mask) != local_pred[nxt]) continue;
                        int u_nxt = nodes[nxt];
                        int64_t step_c = c_fix[nxt][step] + pin[u_nxt] * sumO_prev;
                        double sc = best_sc - gamma * static_cast<double>(step_c) +
                                    w_alpha * getS(fl, u_nxt) - w_beta * getR(fl, u_nxt);
                        if (gap_r) sc += w_alpha * getS(u_nxt, fr) - w_beta * getR(u_nxt, fr);
                        uint32_t nmask = mask | (1U << nxt);
                        if (sc > hk_dp[nmask][nxt]) {
                            hk_dp[nmask][nxt] = sc;
                            hk_cost[nmask][nxt] = base_c + step_c;
                            hk_par[nmask][nxt] = static_cast<uint8_t>(best_l);
                        }
                    }
                } else {
                    uint32_t m_in = mask;
                    while (m_in) {
                        int last = __builtin_ctz(m_in);
                        m_in &= m_in - 1;
                        double prev_sc = hk_dp[mask][last];
                        if (prev_sc <= NEG_INF * 0.5) continue;
                        int64_t base_c = hk_cost[mask][last];
                        int u_prev = nodes[last];
                        uint32_t cand = cand_base;
                        while (cand) {
                            int nxt = __builtin_ctz(cand);
                            cand &= cand - 1;
                            if ((local_pred[nxt] & mask) != local_pred[nxt]) continue;
                            int u_nxt = nodes[nxt];
                            int64_t step_c = c_fix[nxt][step] + pin[u_nxt] * sumO_prev;
                            double sc = prev_sc - gamma * static_cast<double>(step_c) +
                                        w_alpha * getS(u_prev, u_nxt) - w_beta * getR(u_prev, u_nxt);
                            if (gap_r) sc += w_alpha * getS(u_nxt, fr) - w_beta * getR(u_nxt, fr);
                            uint32_t nmask = mask | (1U << nxt);
                            if (sc > hk_dp[nmask][nxt]) {
                                hk_dp[nmask][nxt] = sc;
                                hk_cost[nmask][nxt] = base_c + step_c;
                                hk_par[nmask][nxt] = static_cast<uint8_t>(last);
                            }
                        }
                    }
                }
            }

            uint32_t fmask = FULL - 1U;
            int best_unc_last = -1;
            double best_unc_sc = NEG_INF;
            for (int last = 0; last < K; ++last) {
                if (hk_dp[fmask][last] > best_unc_sc) {
                    best_unc_sc = hk_dp[fmask][last];
                    best_unc_last = last;
                }
            }
            if (best_unc_last == -1) return false;
            out_unc_feas = (st.cost - old_sub_cost + hk_cost[fmask][best_unc_last]) <= B;

            for (int last = 0; last < K; ++last) {
                if (hk_dp[fmask][last] <= NEG_INF * 0.5) continue;
                int64_t total_cost = st.cost - old_sub_cost + hk_cost[fmask][last];
                if (!pure_min_cost && total_cost > B) continue;

                int ord[HK_MAXK];
                uint32_t cm = fmask;
                int cl = last;
                for (int s = K - 1; s >= 0; --s) {
                    ord[s] = nodes[cl];
                    uint8_t pl = hk_par[cm][cl];
                    cm ^= (1U << cl);
                    cl = pl;
                }

                int64_t n_sub_G = 0, n_sub_E = 0;
                for (int s = 0; s < K; ++s) {
                    int u = ord[s], p = slots[s];
                    int fl = (s == 0 || slots[s] > slots[s - 1] + 1) ? st.pi[p - 1] : ord[s - 1];
                    n_sub_G += getS(fl, u);
                    n_sub_E += getR(fl, u);
                    if (s == K - 1 || slots[s + 1] > p + 1) {
                        int fr = st.pi[p + 1];
                        n_sub_G += getS(u, fr);
                        n_sub_E += getR(u, fr);
                    }
                }

                if (pure_min_cost) {
                    if (total_cost < best_new_cost) {
                        best_new_cost = total_cost;
                        std::memcpy(best_order, ord, K * sizeof(int));
                        improved = true;
                    }
                } else {
                    double obj = exact_log_obj(st.G_m - old_sub_G + n_sub_G, st.E_m - old_sub_E + n_sub_E, total_cost);
                    if (obj > best_exact_obj + 1e-13) {
                        best_exact_obj = obj;
                        best_new_cost = total_cost;
                        std::memcpy(best_order, ord, K * sizeof(int));
                        improved = true;
                    }
                }
            }
            return true;
        };

        if (pure_min_cost) {
            bool d0 = false;
            solve_hk_gamma(1.0, d0);
        } else {
            double g_over = inv_B;
            for (int gi = 0; gi < 5 && timer.elapsed() < HARD_DEADLINE_SEC; ++gi) {
                double gamma = gammas[gi];
                bool unc_feas = false;
                if (!solve_hk_gamma(gamma, unc_feas)) break;
                if (unc_feas) {
                    if (gi > 0 && timer.elapsed() < HARD_DEADLINE_SEC) {
                        bool d2 = false;
                        solve_hk_gamma(std::sqrt(g_over * gamma), d2);
                    }
                    break;
                }
                g_over = gamma;
            }
        }

        if (improved) {
            for (int i = 0; i < K; ++i) {
                st.pi[slots[i]] = static_cast<int16_t>(best_order[i]);
                st.pos[best_order[i]] = static_cast<int16_t>(slots[i]);
            }
            eval_full(st);
            if (st.valid) update_global_best(st);
        }
        return improved;
    }

    // =========================================================================
    // Global & Windowed Macro-Chain Exact Held-Karp DP (K <= 13 Super-Nodes!)
    // Reorders up to 13 intact good chains across [L_span, R_span] (up to ALL 500 nodes!)
    // =========================================================================
    NOINL bool optimize_macro_chains_dp(State& st, int L_span, int R_span, int targetK, int cut_mode, bool pure_min_cost) {
        if (timer.elapsed() >= HARD_DEADLINE_SEC) return false;
        L_span = std::max(1, L_span);
        R_span = std::min(N, R_span);
        int span_len = R_span - L_span + 1;
        targetK = std::min({targetK, HK_MAXK, span_len});
        if (targetK < 3) return false;

        double alpha = safe_inv_QG(st.G_m);
        int need_cuts = targetK - 1;
        if (R_span - L_span < need_cuts) return false;

        int cuts[32];
        int n_cuts = 0;
        bool has_cut[MAXN]{};
        auto add_cut = [&](int p) -> bool {
            if (p >= L_span && p < R_span && !has_cut[p] && n_cuts < need_cuts) {
                has_cut[p] = true;
                cuts[n_cuts++] = p;
                return true;
            }
            return false;
        };

        if (!pure_min_cost && (cut_mode == 3 || cut_mode == 4)) {
            // LKH Alternating Candidate-Ejection Cut Graph solved to exact optimality by Held-Karp!
            for (int starts = 0; starts < 3 && n_cuts < need_cuts - 1; ++starts) {
                int p0 = rng.randint(L_span, R_span - 1);
                double w0 = e_val(alpha, st.pi[p0], st.pi[p0 + 1]);
                for (int tr = 0; tr < 3; ++tr) {
                    int cp = rng.randint(L_span, R_span - 1);
                    double wc = e_val(alpha, st.pi[cp], st.pi[cp + 1]);
                    if (wc < w0) { w0 = wc; p0 = cp; }
                }
                add_cut(p0);
                if (cut_mode == 3) {
                    int cur_tail = st.pi[p0];
                    for (int step = 0; step < 6 && n_cuts < need_cuts; ++step) {
                        int csz = cand_out_sz[cur_tail];
                        if (csz == 0) break;
                        int off = rng.randint(0, std::min(3, csz - 1));
                        bool stepped = false;
                        for (int t = 0; t < std::min(6, csz); ++t) {
                            int v = cand_out[cur_tail][(off + t) % csz];
                            int pv = st.pos[v];
                            if (pv > L_span && pv <= R_span && add_cut(pv - 1)) {
                                cur_tail = st.pi[pv - 1];
                                stepped = true;
                                break;
                            }
                        }
                        if (!stepped) break;
                    }
                } else {
                    int cur_head = st.pi[p0 + 1];
                    for (int step = 0; step < 6 && n_cuts < need_cuts; ++step) {
                        int csz = cand_in_sz[cur_head];
                        if (csz == 0) break;
                        int off = rng.randint(0, std::min(3, csz - 1));
                        bool stepped = false;
                        for (int t = 0; t < std::min(6, csz); ++t) {
                            int x = cand_in[cur_head][(off + t) % csz];
                            int px = st.pos[x];
                            if (px >= L_span && px < R_span && add_cut(px)) {
                                cur_head = st.pi[px + 1];
                                stepped = true;
                                break;
                            }
                        }
                        if (!stepped) break;
                    }
                }
            }
        }

        if (n_cuts < need_cuts) {
            std::pair<double, int> cut_cands[MAXN];
            int n_cands = 0;
            int h_rad = std::clamp(span_len / 14, 2, 18);
            for (int p = L_span; p < R_span; ++p) {
                if (has_cut[p]) continue;
                int u = st.pi[p], v = st.pi[p + 1];
                double ev = e_val(alpha, u, v);
                double sc = ev;
                if (cut_mode == 1) {
                    int l1 = std::max(L_span, p - h_rad + 1), r2 = std::min(R_span, p + h_rad);
                    int64_t OL = range_O(st, l1, p), PL = range_P(st, l1, p);
                    int64_t OR = range_O(st, p + 1, r2), PR = range_P(st, p + 1, r2);
                    double macro_inv = static_cast<double>(std::max<int64_t>(0, OL * PR - OR * PL)) * inv_B;
                    double pair_inv = static_cast<double>(std::max<int64_t>(0, O[u] * pin[v] - O[v] * pin[u])) * inv_B;
                    sc = ev - 1.35 * macro_inv - 2.0 * pair_inv + 0.0004 * rng.next_double();
                } else if (cut_mode == 2) {
                    bool near_pin = (l[u] == r[u]) || (l[v] == r[v]);
                    sc = ev - (near_pin ? 0.05 : 0.0) + 0.0025 * rng.next_double();
                } else {
                    sc = ev + 0.0004 * rng.next_double();
                }
                cut_cands[n_cands++] = {sc, p};
            }
            int rem_need = need_cuts - n_cuts;
            if (n_cands < rem_need) return false;
            if (cut_mode == 1 && span_len >= 40) {
                std::sort(cut_cands, cut_cands + n_cands);
                int min_gap = std::max(3, span_len / (targetK * 2));
                for (int i = 0; i < n_cands && n_cuts < need_cuts; ++i) {
                    int p = cut_cands[i].second;
                    bool clash = false;
                    for (int j = 0; j < n_cuts; ++j) {
                        if (std::abs(cuts[j] - p) < min_gap) { clash = true; break; }
                    }
                    if (!clash) { has_cut[p] = true; cuts[n_cuts++] = p; }
                }
                for (int i = 0; i < n_cands && n_cuts < need_cuts; ++i) {
                    int p = cut_cands[i].second;
                    if (!has_cut[p]) { has_cut[p] = true; cuts[n_cuts++] = p; }
                }
            } else {
                std::nth_element(cut_cands, cut_cands + rem_need, cut_cands + n_cands);
                for (int i = 0; i < rem_need; ++i) cuts[n_cuts++] = cut_cands[i].second;
            }
        }
        std::sort(cuts, cuts + need_cuts);

        int segL[HK_MAXK], segR[HK_MAXK], clen[HK_MAXK], chead[HK_MAXK], ctail[HK_MAXK];
        int blk_lo[HK_MAXK], blk_hi[HK_MAXK];
        int64_t cO[HK_MAXK], cP[HK_MAXK];
        Bit512 blk_nodes[HK_MAXK], blk_desc[HK_MAXK];

        int K = targetK;
        int curL = L_span;
        for (int i = 0; i < K; ++i) {
            int curR = (i < need_cuts) ? cuts[i] : R_span;
            segL[i] = curL;
            segR[i] = curR;
            clen[i] = curR - curL + 1;
            chead[i] = st.pi[curL];
            ctail[i] = st.pi[curR];
            cO[i] = range_O(st, curL, curR);
            cP[i] = range_P(st, curL, curR);

            int lo = L_span, hi = R_span - clen[i] + 1;
            for (int t = 0; t < clen[i]; ++t) {
                int u = st.pi[curL + t];
                if (l[u] - t > lo) lo = l[u] - t;
                if (r[u] - t < hi) hi = r[u] - t;
                blk_nodes[i].set(u);
                blk_desc[i] |= desc[u];
            }
            if (lo > hi) return false;
            blk_lo[i] = lo;
            blk_hi[i] = hi;
            curL = curR + 1;
        }

        uint32_t pred_blk[HK_MAXK]{};
        for (int i = 0; i < K; ++i) {
            for (int j = 0; j < K; ++j) {
                if (i != j && blk_desc[j].intersects(blk_nodes[i])) {
                    pred_blk[i] |= (1U << j);
                }
            }
        }

        const int64_t base_O = L0 + range_O(st, 1, L_span - 1);
        const int fl = st.pi[L_span - 1];
        const int fr = st.pi[R_span + 1];

        int64_t old_cross_cost = 0, run_O = base_O;
        int64_t old_bnd_G = getS(fl, chead[0]) + getS(ctail[K - 1], fr);
        int64_t old_bnd_E = getR(fl, chead[0]) + getR(ctail[K - 1], fr);
        for (int i = 0; i < K; ++i) {
            old_cross_cost += cP[i] * run_O;
            run_O += cO[i];
            if (i + 1 < K) {
                old_bnd_G += getS(ctail[i], chead[i + 1]);
                old_bnd_E += getR(ctail[i], chead[i + 1]);
            }
        }

        const uint32_t FULL = (1U << K);
        hk_maskO[0] = 0;
        hk_maskLen[0] = 0;
        for (uint32_t m = 1; m < FULL; ++m) {
            int b = __builtin_ctz(m);
            uint32_t prev = m ^ (1U << b);
            hk_maskO[m] = hk_maskO[prev] + cO[b];
            hk_maskLen[m] = hk_maskLen[prev] + clen[b];
        }

        if (!pure_min_cost && st.cost > B) pure_min_cost = true;
        const double mults[] = {1.0, 3.2, 14.0, 65.0, 300.0};
        static constexpr double NEG_INF = -1e30;

        bool improved = false;
        int best_ord[HK_MAXK]{};
        double best_exact_obj = exact_log_obj(st.G_m, st.E_m, st.cost);
        int64_t best_new_cost = st.cost;

        auto solve_mc_gamma = [&](double gamma, bool& out_unc_feas) -> bool {
            double w_alpha = pure_min_cost ? 0.0 : alpha;
            double w_beta = pure_min_cost ? 0.0 : 0.000002;

            for (uint32_t m = 0; m < FULL; ++m) {
                for (int i = 0; i < K; ++i) hk_dp[m][i] = NEG_INF;
            }

            for (int i = 0; i < K; ++i) {
                if (pred_blk[i] != 0 || L_span < blk_lo[i] || L_span > blk_hi[i]) continue;
                int64_t scost = cP[i] * base_O;
                double sc = -gamma * static_cast<double>(scost) +
                            w_alpha * getS(fl, chead[i]) - w_beta * getR(fl, chead[i]);
                hk_dp[1U << i][i] = sc;
                hk_cost[1U << i][i] = scost;
                hk_par[1U << i][i] = 255;
            }

            for (uint32_t mask = 1; mask < FULL - 1U; ++mask) {
                int p_start = L_span + hk_maskLen[mask];
                int64_t curO = base_O + hk_maskO[mask];

                uint32_t cand_base = 0;
                uint32_t rem = (FULL - 1U) ^ mask;
                while (rem) {
                    int nxt = __builtin_ctz(rem);
                    rem &= rem - 1;
                    if ((pred_blk[nxt] & mask) == pred_blk[nxt] &&
                        blk_lo[nxt] <= p_start && p_start <= blk_hi[nxt]) {
                        cand_base |= (1U << nxt);
                    }
                }
                if (!cand_base) continue;

                bool is_final_step = ((mask | (cand_base & -cand_base)) == FULL - 1U) &&
                                     (__builtin_popcount(mask) == K - 1);

                uint32_t m_in = mask;
                while (m_in) {
                    int last = __builtin_ctz(m_in);
                    m_in &= m_in - 1;
                    double prev_sc = hk_dp[mask][last];
                    if (prev_sc <= NEG_INF * 0.5) continue;
                    int64_t base_c = hk_cost[mask][last];
                    int t_prev = ctail[last];

                    uint32_t cand = cand_base;
                    while (cand) {
                        int nxt = __builtin_ctz(cand);
                        cand &= cand - 1;
                        int64_t step_c = cP[nxt] * curO;
                        double sc = prev_sc - gamma * static_cast<double>(step_c) +
                                    w_alpha * getS(t_prev, chead[nxt]) - w_beta * getR(t_prev, chead[nxt]);
                        if (is_final_step) {
                            sc += w_alpha * getS(ctail[nxt], fr) - w_beta * getR(ctail[nxt], fr);
                        }
                        uint32_t nmask = mask | (1U << nxt);
                        if (sc > hk_dp[nmask][nxt]) {
                            hk_dp[nmask][nxt] = sc;
                            hk_cost[nmask][nxt] = base_c + step_c;
                            hk_par[nmask][nxt] = static_cast<uint8_t>(last);
                        }
                    }
                }
            }

            uint32_t fmask = FULL - 1U;
            int best_unc_last = -1;
            double best_unc_sc = NEG_INF;
            for (int last = 0; last < K; ++last) {
                if (hk_dp[fmask][last] > best_unc_sc) {
                    best_unc_sc = hk_dp[fmask][last];
                    best_unc_last = last;
                }
            }
            if (best_unc_last == -1) return false;
            out_unc_feas = (st.cost - old_cross_cost + hk_cost[fmask][best_unc_last]) <= B;

            for (int last = 0; last < K; ++last) {
                if (hk_dp[fmask][last] <= NEG_INF * 0.5) continue;
                int64_t total_cost = st.cost - old_cross_cost + hk_cost[fmask][last];
                if (!pure_min_cost && total_cost > B) continue;

                int ord[HK_MAXK];
                uint32_t cm = fmask;
                int cl = last;
                for (int s = K - 1; s >= 0; --s) {
                    ord[s] = cl;
                    uint8_t pl = hk_par[cm][cl];
                    cm ^= (1U << cl);
                    cl = pl;
                }

                int64_t new_bnd_G = getS(fl, chead[ord[0]]) + getS(ctail[ord[K - 1]], fr);
                int64_t new_bnd_E = getR(fl, chead[ord[0]]) + getR(ctail[ord[K - 1]], fr);
                for (int s = 0; s + 1 < K; ++s) {
                    new_bnd_G += getS(ctail[ord[s]], chead[ord[s + 1]]);
                    new_bnd_E += getR(ctail[ord[s]], chead[ord[s + 1]]);
                }

                if (pure_min_cost) {
                    if (total_cost < best_new_cost) {
                        best_new_cost = total_cost;
                        std::memcpy(best_ord, ord, K * sizeof(int));
                        improved = true;
                    }
                } else {
                    double obj = exact_log_obj(st.G_m - old_bnd_G + new_bnd_G,
                                               st.E_m - old_bnd_E + new_bnd_E, total_cost);
                    if (obj > best_exact_obj + 1e-13) {
                        best_exact_obj = obj;
                        best_new_cost = total_cost;
                        std::memcpy(best_ord, ord, K * sizeof(int));
                        improved = true;
                    }
                }
            }
            return true;
        };

        if (pure_min_cost) {
            bool dummy = false;
            solve_mc_gamma(1.0, dummy);
        } else {
            double g_over = inv_B;
            for (int gi = 0; gi < 5 && timer.elapsed() < HARD_DEADLINE_SEC; ++gi) {
                double gamma = inv_B * mults[gi];
                bool unc_feas = false;
                if (!solve_mc_gamma(gamma, unc_feas)) break;
                if (unc_feas) {
                    if (gi > 0 && timer.elapsed() < HARD_DEADLINE_SEC) {
                        bool d2 = false;
                        solve_mc_gamma(std::sqrt(g_over * gamma), d2);
                    }
                    break;
                }
                g_over = gamma;
            }
        }

        if (improved) {
            int16_t old_pi[MAXN];
            std::memcpy(old_pi + L_span, st.pi + L_span, span_len * sizeof(int16_t));
            int wp = L_span;
            for (int s = 0; s < K; ++s) {
                int cid = best_ord[s];
                for (int p = segL[cid]; p <= segR[cid]; ++p) {
                    st.pi[wp++] = old_pi[p];
                }
            }
            eval_full(st);
            if (st.valid) update_global_best(st);
        }
        return improved;
    }

    // =========================================================================
    // j-Collapsed Compressed-Skeleton Multi-Chain Ruin-and-Recreate Exact DP (CS-MCRR)
    // Unifies global [1, N] unequal-length cross-pin intact good-chain swaps (max_c_len = 8)
    // AND local window [L_win, R_win] single-node ruin-and-reinsert (max_c_len = 1) in 0.35ms!
    // =========================================================================
    NOINL bool optimize_csmcrr_dp(State& st, int L_win, int R_win, int max_c_len, int rel_mode) {
        if (N < 8 || timer.elapsed() >= HARD_DEADLINE_SEC) return false;
        L_win = std::clamp(L_win, 1, N);
        R_win = std::clamp(R_win, L_win, N);
        int W = R_win - L_win + 1;
        if (W < 6) return false;
        max_c_len = std::clamp(max_c_len, 1, 10);

        double alpha = safe_inv_QG(st.G_m);
        double e_util[MAXN]{};
        double util_buf[MAXN];
        int n_eu = 0;
        for (int p = L_win; p < R_win; ++p) {
            e_util[p] = e_val(alpha, st.pi[p], st.pi[p + 1]);
            util_buf[n_eu++] = e_util[p];
        }
        double cut_thr = 1e30;
        if (max_c_len > 1 && n_eu > 0) {
            int q_idx = std::clamp((n_eu * 2) / 5, 0, n_eu - 1);
            std::nth_element(util_buf, util_buf + q_idx, util_buf + n_eu);
            cut_thr = util_buf[q_idx];
        }

        int blkL[MAXN], blkR[MAXN], blk_of_pos[MAXN]{};
        bool blk_pin[MAXN]{};
        int nb = 0;
        for (int p = L_win; p <= R_win;) {
            if (l[st.pi[p]] == r[st.pi[p]]) {
                blkL[nb] = p;
                blkR[nb] = p;
                blk_pin[nb] = true;
                blk_of_pos[p] = nb;
                ++nb;
                ++p;
            } else {
                int q = p;
                while (q < R_win && (q - p + 1) < max_c_len && l[st.pi[q + 1]] < r[st.pi[q + 1]] && e_util[q] > cut_thr) {
                    ++q;
                }
                blkL[nb] = p;
                blkR[nb] = q;
                blk_pin[nb] = false;
                for (int t = p; t <= q; ++t) blk_of_pos[t] = nb;
                ++nb;
                p = q + 1;
            }
        }
        if (nb < 3) return false;

        int mov_cnt = 0;
        for (int b = 0; b < nb; ++b) if (!blk_pin[b]) ++mov_cnt;
        int targetK = std::min({MC_MAXK, mov_cnt, nb - 1});
        if (targetK < 2) return false;

        bool is_rel_blk[MAXN]{};
        int K = 0;
        auto mark_blk = [&](int b) {
            if (b >= 0 && b < nb && !blk_pin[b] && !is_rel_blk[b] && K < targetK) {
                is_rel_blk[b] = true;
                ++K;
            }
        };

        if (rel_mode == 0) {
            std::pair<double, int> scs[MAXN];
            int cnt = 0;
            for (int b = 0; b < nb; ++b) {
                if (blk_pin[b]) continue;
                int pL = blkL[b], pR = blkR[b];
                double lv = (pL > 1) ? (e_val(alpha, st.pi[pL - 1], st.pi[pL])) : 0.0;
                double rv = (pR < N) ? (e_val(alpha, st.pi[pR], st.pi[pR + 1])) : 0.0;
                scs[cnt++] = {lv + rv + 2e-4 * rng.next_double(), b};
            }
            std::sort(scs, scs + cnt);
            for (int i = 0; i < cnt && K < targetK; ++i) mark_blk(scs[i].second);
        } else if (rel_mode == 1) {
            for (int tries = 0; tries < 16 && K < targetK; ++tries) {
                int b = rng.randint(0, nb - 1);
                for (int tr = 0; tr < 2; ++tr) {
                    int cb = rng.randint(0, nb - 1);
                    if (blk_pin[cb]) continue;
                    double sc_c = ((blkL[cb] > 1) ? e_util[blkL[cb] - 1] : 0.0) + ((blkR[cb] < R_win) ? e_util[blkR[cb]] : 0.0);
                    double sc_b = blk_pin[b] ? 1e9 : (((blkL[b] > 1) ? e_util[blkL[b] - 1] : 0.0) + ((blkR[b] < R_win) ? e_util[blkR[b]] : 0.0));
                    if (sc_c < sc_b) b = cb;
                }
                if (blk_pin[b]) continue;
                mark_blk(b);
                int tail_u = st.pi[blkR[b]], head_u = st.pi[blkL[b]];
                if ((tries & 1) == 0 && cand_out_sz[tail_u] > 0) {
                    for (int i = 0; i < std::min(4, cand_out_sz[tail_u]) && K < targetK; ++i) {
                        int pv = st.pos[cand_out[tail_u][i]];
                        if (pv >= L_win && pv <= R_win) {
                            int bv = blk_of_pos[pv];
                            mark_blk(bv);
                            mark_blk(bv - 1);
                            break;
                        }
                    }
                } else if (cand_in_sz[head_u] > 0) {
                    for (int i = 0; i < std::min(4, cand_in_sz[head_u]) && K < targetK; ++i) {
                        int px = st.pos[cand_in[head_u][i]];
                        if (px >= L_win && px <= R_win) {
                            int bx = blk_of_pos[px];
                            mark_blk(bx);
                            mark_blk(bx + 1);
                            break;
                        }
                    }
                }
            }
            for (int tries = 0; tries < 30 && K < targetK; ++tries) mark_blk(rng.randint(0, nb - 1));
        } else {
            // WSPT inversion + pinned-barrier neighbor micro-chains!
            std::pair<double, int> scs[MAXN];
            int cnt = 0;
            double med_wspt = 0.0;
            for (int b = 0; b < nb; ++b) med_wspt += static_cast<double>(range_O(st, blkL[b], blkR[b])) /
                                                     static_cast<double>(std::max<int64_t>(1, range_P(st, blkL[b], blkR[b])));
            med_wspt /= std::max(1, nb);
            for (int b = 0; b < nb; ++b) {
                if (blk_pin[b]) continue;
                int pL = blkL[b], pR = blkR[b];
                bool near_pin = (b > 0 && blk_pin[b - 1]) || (b + 1 < nb && blk_pin[b + 1]);
                double br = static_cast<double>(range_O(st, pL, pR)) / static_cast<double>(std::max<int64_t>(1, range_P(st, pL, pR)));
                double pos_norm = static_cast<double>(b) / std::max(1, nb - 1) - 0.5;
                double wspt_mis = (br > med_wspt) ? (-pos_norm) : pos_norm; // high O/P early or low O/P late is mismatched!
                double seam = ((pL > 1) ? e_util[pL - 1] : 0.0) + ((pR < R_win) ? e_util[pR] : 0.0);
                double prio = seam - (near_pin ? 0.04 : 0.0) - 0.03 * wspt_mis + 0.0015 * rng.next_double();
                scs[cnt++] = {prio, b};
            }
            std::sort(scs, scs + cnt);
            for (int i = 0; i < cnt && K < targetK; ++i) mark_blk(scs[i].second);
        }
        if (K < 2) return false;

        int relL[MC_MAXK], relR[MC_MAXK];
        int r_cnt = 0;
        int unrel_cnt = nb - K;
        int grp_cap = std::max(1, (unrel_cnt + MC_MAXSK - 12) / std::max(1, MC_MAXSK - 12));

        int skL[MC_MAXSK + 2], skR[MC_MAXSK + 2];
        int m = 0;
        for (int b = 0; b < nb;) {
            if (is_rel_blk[b]) {
                relL[r_cnt] = blkL[b];
                relR[r_cnt] = blkR[b];
                ++r_cnt;
                ++b;
            } else {
                int sL = blkL[b], sR = blkR[b];
                bool cur_pin = blk_pin[b];
                int merged = 1;
                ++b;
                while (b < nb && !is_rel_blk[b]) {
                    int rem_unrel = 0;
                    for (int q = b; q < nb; ++q) if (!is_rel_blk[q]) ++rem_unrel;
                    bool must_merge = (m + 1 + rem_unrel > MC_MAXSK);
                    if (!must_merge && (cur_pin || blk_pin[b] || merged >= grp_cap)) break;
                    sR = blkR[b];
                    cur_pin = cur_pin || blk_pin[b];
                    ++merged;
                    ++b;
                }
                ++m;
                skL[m] = sL;
                skR[m] = sR;
            }
        }
        if (m <= 0 || m > MC_MAXSK || r_cnt != K) return false;

        Bit512 win_mask;
        for (int p = L_win; p <= R_win; ++p) win_mask.set(st.pi[p]);

        auto prep_block = [&](int bL, int bR, int& out_lo, int& out_hi, Bit512& b_nodes, Bit512& b_anc) {
            int blen = bR - bL + 1;
            int lo = L_win, hi = R_win - blen + 1;
            b_nodes.clear();
            b_anc.clear();
            for (int t = 0; t < blen; ++t) {
                int u = st.pi[bL + t], ulo, uhi;
                ext_bounds_mask(st, win_mask, u, L_win, R_win, ulo, uhi);
                if (ulo - t > lo) lo = ulo - t;
                if (uhi - t < hi) hi = uhi - t;
                b_nodes.set(u);
                b_anc |= anc[u];
            }
            out_lo = lo;
            out_hi = hi;
        };

        int sk_lo[MC_MAXSK + 2], sk_hi[MC_MAXSK + 2], sk_head[MC_MAXSK + 2], sk_tail[MC_MAXSK + 2], sk_prefLen[MC_MAXSK + 2]{};
        int64_t sk_O[MC_MAXSK + 2], sk_P[MC_MAXSK + 2], sk_prefO[MC_MAXSK + 2]{};
        Bit512 sk_nodes[MC_MAXSK + 2], sk_anc[MC_MAXSK + 2];
        for (int j = 1; j <= m; ++j) {
            prep_block(skL[j], skR[j], sk_lo[j], sk_hi[j], sk_nodes[j], sk_anc[j]);
            if (sk_lo[j] > sk_hi[j]) return false;
            sk_head[j] = st.pi[skL[j]];
            sk_tail[j] = st.pi[skR[j]];
            sk_O[j] = range_O(st, skL[j], skR[j]);
            sk_P[j] = range_P(st, skL[j], skR[j]);
            sk_prefO[j] = sk_prefO[j - 1] + sk_O[j];
            sk_prefLen[j] = sk_prefLen[j - 1] + (skR[j] - skL[j] + 1);
        }

        int rel_lo[MC_MAXK], rel_hi[MC_MAXK], rel_head[MC_MAXK], rel_tail[MC_MAXK], rel_len[MC_MAXK];
        int64_t rel_O[MC_MAXK], rel_P[MC_MAXK];
        Bit512 rel_nodes[MC_MAXK], rel_anc[MC_MAXK];
        for (int r_i = 0; r_i < K; ++r_i) {
            prep_block(relL[r_i], relR[r_i], rel_lo[r_i], rel_hi[r_i], rel_nodes[r_i], rel_anc[r_i]);
            if (rel_lo[r_i] > rel_hi[r_i]) return false;
            rel_head[r_i] = st.pi[relL[r_i]];
            rel_tail[r_i] = st.pi[relR[r_i]];
            rel_len[r_i] = relR[r_i] - relL[r_i] + 1;
            rel_O[r_i] = range_O(st, relL[r_i], relR[r_i]);
            rel_P[r_i] = range_P(st, relL[r_i], relR[r_i]);
        }

        uint32_t sk_needR[MC_MAXSK + 2]{};
        for (int j = 1; j <= m; ++j) {
            for (int r_i = 0; r_i < K; ++r_i) {
                if (sk_anc[j].intersects(rel_nodes[r_i])) sk_needR[j] |= (1U << r_i);
            }
        }
        int r_needSk[MC_MAXK]{}, r_maxSk[MC_MAXK];
        uint32_t r_needR[MC_MAXK]{};
        for (int r_i = 0; r_i < K; ++r_i) {
            r_maxSk[r_i] = m;
            for (int j = m; j >= 1; --j) {
                if (rel_anc[r_i].intersects(sk_nodes[j])) { r_needSk[r_i] = j; break; }
            }
            for (int j = 1; j <= m; ++j) {
                if (sk_needR[j] & (1U << r_i)) { r_maxSk[r_i] = j - 1; break; }
            }
            for (int r2 = 0; r2 < K; ++r2) {
                if (r_i != r2 && rel_anc[r_i].intersects(rel_nodes[r2])) r_needR[r_i] |= (1U << r2);
            }
        }

        const int64_t base_O = L0 + range_O(st, 1, L_win - 1);
        const int left_anchor = st.pi[L_win - 1];
        const int right_anchor = st.pi[R_win + 1];

        int64_t old_cross_cost = 0, run_O = base_O, old_bnd_G = 0, old_bnd_E = 0;
        {
            int sj = 1, rr = 0, prev_t = left_anchor;
            while (sj <= m || rr < K) {
                bool take_sk = (rr >= K) || (sj <= m && skL[sj] < relL[rr]);
                int h_u = take_sk ? sk_head[sj] : rel_head[rr];
                int t_u = take_sk ? sk_tail[sj] : rel_tail[rr];
                int64_t bO = take_sk ? sk_O[sj] : rel_O[rr];
                int64_t bP = take_sk ? sk_P[sj] : rel_P[rr];
                if (take_sk) ++sj; else ++rr;
                old_cross_cost += bP * run_O;
                run_O += bO;
                old_bnd_G += getS(prev_t, h_u);
                old_bnd_E += getR(prev_t, h_u);
                prev_t = t_u;
            }
            old_bnd_G += getS(prev_t, right_anchor);
            old_bnd_E += getR(prev_t, right_anchor);
        }

        const uint32_t FULL = (1U << K);
        mc_maskO[0] = 0;
        mc_maskLen[0] = 0;
        for (uint32_t msk = 1; msk < FULL; ++msk) {
            int b = __builtin_ctz(msk);
            uint32_t pm = msk ^ (1U << b);
            mc_maskO[msk] = mc_maskO[pm] + rel_O[b];
            mc_maskLen[msk] = mc_maskLen[pm] + rel_len[b];
        }

        const double mc_mults[] = {1.0, 3.6, 16.0, 85.0};
        static constexpr double NEG_INF = -1e30;
        const uint32_t fmsk = FULL - 1U;

        double best_exact_obj = exact_log_obj(st.G_m, st.E_m, st.cost);
        bool improved = false;
        int best_seq[MC_MAXSK + MC_MAXK + 2];
        int best_seq_len = 0;
        int64_t best_dC = 0, best_dG = 0, best_dE = 0;

        auto solve_csmcrr_gamma = [&](double gamma, bool& out_unc_feas) -> bool {
            std::memset(mc_after_ok, 0, FULL * sizeof(uint8_t));
            mc_after_ok[0] = 1;
            mc_after[0] = 0.0;
            mc_after_c[0] = 0;

            for (int j = 0; j <= m; ++j) {
                std::memset(mc_gap_act, 0, FULL * sizeof(uint32_t));
                int base_len_j = L_win + sk_prefLen[j];
                int64_t base_O_j = base_O + sk_prefO[j];
                int sk_u = (j == 0) ? left_anchor : sk_tail[j];

                for (uint32_t msk = 0; msk < fmsk; ++msk) {
                    bool has_enter = (mc_after_ok[msk] != 0);
                    uint32_t ar = mc_gap_act[msk];
                    if (!has_enter && !ar) continue;

                    int p_start = base_len_j + mc_maskLen[msk];
                    int64_t curO = base_O_j + mc_maskO[msk];

                    uint32_t cand_r = 0;
                    uint32_t rem = fmsk ^ msk;
                    while (rem) {
                        int r_i = __builtin_ctz(rem);
                        rem &= rem - 1;
                        if (j >= r_needSk[r_i] && j <= r_maxSk[r_i] &&
                            (r_needR[r_i] & msk) == r_needR[r_i] &&
                            rel_lo[r_i] <= p_start && p_start <= rel_hi[r_i]) {
                            cand_r |= (1U << r_i);
                        }
                    }
                    if (!cand_r) continue;

                    auto relax_gap = [&](double psc, int64_t pc, int u_prev, uint8_t pcode) {
                        uint32_t cr = cand_r;
                        while (cr) {
                            int r_i = __builtin_ctz(cr);
                            cr &= cr - 1;
                            int64_t step_c = rel_P[r_i] * curO;
                            double sc = psc - gamma * static_cast<double>(step_c) + e_val(alpha, u_prev, rel_head[r_i]);
                            uint32_t nmsk = msk | (1U << r_i), rbit = (1U << r_i);
                            if (!(mc_gap_act[nmsk] & rbit) || sc > mc_gap[nmsk][r_i]) {
                                mc_gap_act[nmsk] |= rbit;
                                mc_gap[nmsk][r_i] = sc;
                                mc_gap_c[nmsk][r_i] = pc + step_c;
                                mc_par_gap[j][nmsk][r_i] = pcode;
                            }
                        }
                    };
                    if (has_enter) relax_gap(mc_after[msk], mc_after_c[msk], sk_u, 0);
                    while (ar) {
                        int lr = __builtin_ctz(ar);
                        ar &= ar - 1;
                        relax_gap(mc_gap[msk][lr], mc_gap_c[msk][lr], rel_tail[lr], static_cast<uint8_t>(lr + 1));
                    }
                }

                if (j < m) {
                    std::memset(mc_nxt_ok, 0, FULL * sizeof(uint8_t));
                    int vh = sk_head[j + 1], slo = sk_lo[j + 1], shi = sk_hi[j + 1];
                    int64_t vP = sk_P[j + 1];
                    uint32_t req = sk_needR[j + 1];

                    for (uint32_t msk = 0; msk < FULL; ++msk) {
                        if ((msk & req) != req) continue;
                        bool has_enter = (mc_after_ok[msk] != 0);
                        uint32_t ar = mc_gap_act[msk];
                        if (!has_enter && !ar) continue;
                        int p_start = base_len_j + mc_maskLen[msk];
                        if (p_start < slo || p_start > shi) continue;

                        int64_t step_c = vP * (base_O_j + mc_maskO[msk]);
                        double c_pen = gamma * static_cast<double>(step_c);
                        double best_sc = NEG_INF;
                        int64_t best_c = 0;
                        uint8_t best_src = 0;
                        bool got = false;

                        if (has_enter) {
                            best_sc = mc_after[msk] - c_pen + e_val(alpha, sk_u, vh);
                            best_c = mc_after_c[msk] + step_c;
                            best_src = 0;
                            got = true;
                        }
                        while (ar) {
                            int lr = __builtin_ctz(ar);
                            ar &= ar - 1;
                            int ut = rel_tail[lr];
                            double sc = mc_gap[msk][lr] - c_pen + e_val(alpha, ut, vh);
                            if (!got || sc > best_sc) {
                                best_sc = sc;
                                best_c = mc_gap_c[msk][lr] + step_c;
                                best_src = static_cast<uint8_t>(lr + 1);
                                got = true;
                            }
                        }
                        mc_nxt_ok[msk] = 1;
                        mc_nxt[msk] = best_sc;
                        mc_nxt_c[msk] = best_c;
                        mc_par_close[j + 1][msk] = best_src;
                    }
                    std::memcpy(mc_after_ok, mc_nxt_ok, FULL * sizeof(uint8_t));
                    std::memcpy(mc_after, mc_nxt, FULL * sizeof(double));
                    std::memcpy(mc_after_c, mc_nxt_c, FULL * sizeof(int64_t));
                }
            }

            int best_unc_src = -1;
            double best_unc_sc = NEG_INF;
            int64_t best_unc_c = 0;
            if (mc_after_ok[fmsk]) {
                int ut = sk_tail[m];
                best_unc_sc = mc_after[fmsk] + e_val(alpha, ut, right_anchor);
                best_unc_c = mc_after_c[fmsk];
                best_unc_src = 0;
            }
            uint32_t ear = mc_gap_act[fmsk];
            while (ear) {
                int lr = __builtin_ctz(ear);
                ear &= ear - 1;
                int ut = rel_tail[lr];
                double sc = mc_gap[fmsk][lr] + e_val(alpha, ut, right_anchor);
                if (best_unc_src == -1 || sc > best_unc_sc) {
                    best_unc_sc = sc;
                    best_unc_c = mc_gap_c[fmsk][lr];
                    best_unc_src = lr + 1;
                }
            }
            if (best_unc_src == -1) return false;
            out_unc_feas = (st.cost - old_cross_cost + best_unc_c) <= B;

            for (int end_src = 0; end_src <= K; ++end_src) {
                int64_t end_c = 0;
                if (end_src == 0) {
                    if (!mc_after_ok[fmsk]) continue;
                    end_c = mc_after_c[fmsk];
                } else {
                    if (!(mc_gap_act[fmsk] & (1U << (end_src - 1)))) continue;
                    end_c = mc_gap_c[fmsk][end_src - 1];
                }
                int64_t dC = end_c - old_cross_cost;
                int64_t total_cost = st.cost + dC;
                if (total_cost > B) continue;

                uint32_t cm = fmsk;
                uint8_t src = static_cast<uint8_t>(end_src);
                int rev_seq[MC_MAXSK + MC_MAXK + 2];
                int slen = 0;
                for (int j = m; j >= 0; --j) {
                    while (src != 0) {
                        int r_i = src - 1;
                        rev_seq[slen++] = 1000 + r_i;
                        uint8_t psrc = mc_par_gap[j][cm][r_i];
                        cm ^= (1U << r_i);
                        src = psrc;
                    }
                    if (j >= 1) {
                        rev_seq[slen++] = j;
                        src = mc_par_close[j][cm];
                    }
                }
                if (cm != 0 || slen != m + K) continue;

                int64_t new_G = 0, new_E = 0;
                int prev_t = left_anchor;
                for (int idx = slen - 1; idx >= 0; --idx) {
                    int code = rev_seq[idx];
                    int hu = (code >= 1000) ? rel_head[code - 1000] : sk_head[code];
                    int tu = (code >= 1000) ? rel_tail[code - 1000] : sk_tail[code];
                    new_G += getS(prev_t, hu);
                    new_E += getR(prev_t, hu);
                    prev_t = tu;
                }
                new_G += getS(prev_t, right_anchor);
                new_E += getR(prev_t, right_anchor);

                int64_t dG = new_G - old_bnd_G;
                int64_t dE = new_E - old_bnd_E;
                double obj = exact_log_obj(st.G_m + dG, st.E_m + dE, total_cost);
                if (obj > best_exact_obj + 1e-13) {
                    best_exact_obj = obj;
                    improved = true;
                    best_seq_len = slen;
                    std::memcpy(best_seq, rev_seq, slen * sizeof(int));
                    best_dC = dC;
                    best_dG = dG;
                    best_dE = dE;
                }
            }
            return true;
        };

        double g_over = inv_B;
        for (int gi = 0; gi < 4 && timer.elapsed() < HARD_DEADLINE_SEC; ++gi) {
            double gamma = inv_B * mc_mults[gi];
            bool unc_feas = false;
            if (!solve_csmcrr_gamma(gamma, unc_feas)) break;
            if (unc_feas) {
                if (gi > 0 && timer.elapsed() < HARD_DEADLINE_SEC) {
                    bool d2 = false;
                    solve_csmcrr_gamma(std::sqrt(g_over * gamma), d2);
                }
                break;
            }
            g_over = gamma;
        }

        if (improved) {
            int16_t old_pi[MAXN];
            std::memcpy(old_pi + L_win, st.pi + L_win, W * sizeof(int16_t));
            int wp = L_win;
            for (int idx = best_seq_len - 1; idx >= 0; --idx) {
                int code = best_seq[idx];
                int bL = (code >= 1000) ? relL[code - 1000] : skL[code];
                int bR = (code >= 1000) ? relR[code - 1000] : skR[code];
                for (int p = bL; p <= bR; ++p) st.pi[wp++] = old_pi[p];
            }
            sync_span(st, L_win, R_win);
            st.cost += best_dC;
            st.G_m += best_dG;
            st.E_m += best_dE;
            st.valid = (st.cost <= B);
            if (st.valid) update_global_best(st);
        }
        return improved;
    }

    void run_csmcrr_burst(State& st, int global_calls, int win_calls, int round_id) {
        if (N < 8) return;
        for (int g = 0; g < global_calls && timer.elapsed() < HARD_DEADLINE_SEC; ++g) {
            int max_cl = (g == 0) ? 8 : ((g & 1) ? 6 : 10);
            optimize_csmcrr_dp(st, 1, N, max_cl, (g + round_id) % 3);
        }
        if (win_calls > 0 && N >= 10 && timer.elapsed() < HARD_DEADLINE_SEC) {
            int W = std::min(N, (round_id & 1) ? 48 : 38);
            int maxL = std::max(1, N - W + 1);
            int span_step = (win_calls > 1) ? std::max(6, (maxL - 1 + win_calls - 1) / win_calls) : maxL;
            int offset = (round_id * 13) % std::max(1, span_step);
            for (int c = 0; c < win_calls && timer.elapsed() < HARD_DEADLINE_SEC; ++c) {
                int L = 1 + ((offset + c * span_step) % maxL);
                int R = std::min(N, L + W - 1);
                int cl = ((c + round_id) % 3 == 2) ? 2 : 1;
                optimize_csmcrr_dp(st, L, R, cl, (c + round_id) % 3);
            }
        }
    }

    // =========================================================================
    // Phase 1 Cost Repair (when tight budget has no Cost <= B initial seed)
    // =========================================================================
    NOINL void repair_cost_to_budget(State& st, double cutoff_sec) {
        if (st.cost <= B) return;
        for (int round = 0; round < 16 && st.cost > B && timer.elapsed() < cutoff_sec; ++round) {
            optimize_macro_chains_dp(st, 1, N, HK_MAXK, round % 3, true);
            if (st.cost <= B) break;
            optimize_two_chain_dp(st, round % 6, true);
        }
        if (st.cost <= B) return;

        double scale = std::max(1.0, static_cast<double>(st.cost - C0) / std::max(1, N));
        double temp = scale * 0.22;
        int iter = 0;

        while (st.cost > B) {
            if ((++iter & 1023) == 0) {
                if (timer.elapsed() >= cutoff_sec) break;
                if ((iter & 8191) == 0) {
                    optimize_two_chain_dp(st, (iter >> 13) % 6, true);
                    if (st.cost <= B) break;
                    if (N >= 4) {
                        int K = std::min(N, HK_MAXK);
                        int L = rng.randint(1, N - K + 1);
                        int slots[HK_MAXK];
                        for (int i = 0; i < K; ++i) slots[i] = L + i;
                        optimize_slots_exact_dp(st, slots, K, true);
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
                    apply_adj_swap(st, k);
                }
            } else if (op == 1 && N >= 2) {
                int a = rng.randint(1, N);
                int u = st.pi[a];
                int best_b = a;
                int64_t best_dC = 0;
                for (int b = a + 1; b <= r[u]; ++b) {
                    if (!can_move_right_to(st, u, b) || st.tight_L.test(b)) break;
                    int64_t dC = pin[u] * range_O(st, a + 1, b) - O[u] * range_P(st, a + 1, b);
                    if (dC < best_dC) { best_dC = dC; best_b = b; }
                }
                for (int b = a - 1; b >= l[u]; --b) {
                    if (!can_move_left_to(st, u, b) || st.tight_R.test(b)) break;
                    int64_t dC = O[u] * range_P(st, b, a - 1) - pin[u] * range_O(st, b, a - 1);
                    if (dC < best_dC) { best_dC = dC; best_b = b; }
                }
                if (best_b > a) {
                    int64_t dC, dG, dE;
                    delta_shift_right(st, a, 1, best_b, dC, dG, dE);
                    apply_right_shift(st, a, 1, best_b, dC, dG, dE);
                } else if (best_b < a) {
                    int64_t dC, dG, dE;
                    delta_shift_left(st, a, 1, best_b, dC, dG, dE);
                    apply_left_shift(st, a, 1, best_b, dC, dG, dE);
                }
            } else if (N >= 3) {
                int a = rng.randint(1, N - 2);
                int b = rng.randint(a + 2, N);
                if (!can_swap_slots(st, a, b)) continue;
                int64_t dC, dG, dE;
                delta_pair_swap(st, a, b, dC, dG, dE);
                if (dC <= 0 || rng.next_double() < std::exp(-static_cast<double>(dC) / temp)) {
                    apply_pair_swap(st, a, b, dC, dG, dE);
                }
            }
            temp = std::max(1.0, temp * 0.99985);
        }
        eval_full(st);
    }

    // =========================================================================
    // Initial Pool Construction (Sidney + Fixed Regret + Global Hungarian + LAP-b_crit)
    // =========================================================================
    NOINL std::vector<State> build_initial_pool() {
        std::vector<State> pool;
        pool.reserve(28);

        struct Cfg { int mode; bool bwd; double beta; double noise; };
        const Cfg base_cfgs[] = {
            {0, false, 0.0, 0.0},  {0, true,  0.0, 0.0},
            {4, false, 0.0, 0.0},  {4, true,  0.0, 0.0},
            {2, false, 0.0, 0.0},  {1, false, 0.0, 0.0},
            {3, false, 0.15, 0.0}, {3, true,  0.15, 0.0},
            {3, false, 0.80, 0.0}, {3, true,  0.80, 0.0},
            {3, false, 2.50, 0.0}, {3, false, 0.03, 0.0},
        };

        int64_t min_cost_seen = std::numeric_limits<int64_t>::max();
        int64_t max_cost_seen = 0;
        int64_t best_G_est = static_cast<int64_t>(65000) * std::max(1, N - 1);
        State min_cost_st;
        bool has_min_st = false;

        double start_pool_t = timer.elapsed();
        for (const auto& c : base_cfgs) {
            if (timer.elapsed() - start_pool_t > 0.14 && !pool.empty()) break;
            State st;
            if (construct_bcrit(c.mode, c.bwd, c.beta, c.noise, st)) {
                if (st.cost < min_cost_seen) {
                    min_cost_seen = st.cost;
                    min_cost_st = st;
                    has_min_st = true;
                    for (int u = 1; u <= N; ++u) ref_cost_pos[u] = st.pos[u];
                    has_ref_pos = true;
                }
                max_cost_seen = std::max(max_cost_seen, st.cost);
                if (st.valid) best_G_est = std::max(best_G_est, st.G_m);
                pool.push_back(st);
                if (st.valid) archive_elite(st);
            }
        }

        if (!pool.empty()) {
            min_cost_pool = min_cost_seen;
            double var_min = static_cast<double>(std::max<int64_t>(0, min_cost_seen - C0));
            double var_B = static_cast<double>(std::max<int64_t>(1, B_var));
            tight_budget_regime = (min_cost_seen > B || var_min / var_B > 0.82 ||
                                   static_cast<double>(B - min_cost_seen) <
                                       0.04 * static_cast<double>(std::max<int64_t>(1, max_cost_seen - min_cost_seen)));
        }

        // Global WSPT-Fusion-Aware Seed FIRST, then Pure-Dual Hungarian Round SECOND (keeps lap_u/lap_v 100% pure!)
        if (N <= 500 && timer.elapsed() < 0.85) {
            auto ingest_lap_seed = [&](State& s) {
                if (!s.valid && s.cost > B) {
                    for (int r_i = 0; r_i < 6 && s.cost > B; ++r_i) {
                        optimize_macro_chains_dp(s, 1, N, HK_MAXK, r_i % 3, true);
                        if (s.cost <= B) break;
                        optimize_two_chain_dp(s, r_i % 6, true);
                    }
                }
                pool.push_back(s);
                if (s.valid) {
                    archive_elite(s);
                    best_G_est = std::max(best_G_est, s.G_m);
                    State s_tc = s;
                    run_macro_chain_burst(s_tc, 4, 5);
                    run_two_chain_burst(s_tc, 10);
                    pool.push_back(s_tc);
                    archive_elite(s_tc);
                    best_G_est = std::max(best_G_est, s_tc.G_m);
                }
            };

            // Round A: Heavy WSPT-rank-gap + live-span aligned Hungarian seed (pure wspt_fgap when ultra-loose)
            int64_t ref0_c = best_feas.valid ? best_feas.cost : min_cost_seen;
            bool ultra_loose0 = (!tight_budget_regime && static_cast<double>(ref0_c) * inv_B < 0.45);
            if (timer.elapsed() < 0.55) {
                const State* refA = (!ultra_loose0 && has_min_st) ? &min_cost_st : nullptr;
                double lam_regA  = tight_budget_regime ? 1.25 : (ultra_loose0 ? 0.38 : 0.42);
                double lam_fuseA = tight_budget_regime ? 0.52 : (ultra_loose0 ? 0.18 : 0.22);
                double lam_spanA = tight_budget_regime ? 0.28 : (ultra_loose0 ? 0.0 : 0.09);
                double beta_prA  = tight_budget_regime ? 1.10 : 0.18;
                State patchedA, altA;
                bool hasAltA = false;
                if (run_global_lap_and_patch(best_feas.valid ? best_feas.G_m : best_G_est,
                                             lam_regA, lam_fuseA, lam_spanA, beta_prA, refA,
                                             patchedA, &altA, &hasAltA)) {
                    ingest_lap_seed(patchedA);
                    if (hasAltA) {
                        pool.push_back(altA);
                        if (altA.valid) archive_elite(altA);
                    }
                }
            }

            // Round B: Orthogonal WSPT-rank-gap + live-span Hungarian duals (stays pure 0.0 on ultra-loose ATSP Cost/B < 0.45!)
            const State* refB = best_feas.valid ? &best_feas : (has_min_st ? &min_cost_st : nullptr);
            int64_t refB_c = (refB != nullptr) ? refB->cost : min_cost_seen;
            bool ultra_looseB = (!tight_budget_regime && static_cast<double>(refB_c) * inv_B < 0.45);
            double lam_regB  = tight_budget_regime ? 0.85 : (ultra_looseB ? 0.18 : 0.22);
            double lam_fuseB = tight_budget_regime ? 0.26 : (ultra_looseB ? 0.0 : 0.09);
            double lam_spanB = tight_budget_regime ? 0.16 : (ultra_looseB ? 0.0 : 0.05);
            double beta_prB  = tight_budget_regime ? 0.90 : 0.12;
            State patchedB, altB;
            bool hasAltB = false;
            if (run_global_lap_and_patch(best_feas.valid ? best_feas.G_m : best_G_est,
                                         lam_regB, lam_fuseB, lam_spanB, beta_prB,
                                         ultra_looseB ? nullptr : refB,
                                         patchedB, &altB, &hasAltB)) {
                ingest_lap_seed(patchedB);
                if (hasAltB) {
                    pool.push_back(altB);
                    if (altB.valid) archive_elite(altB);
                }
            }

            // Build LAP-guided b_crit seeds using exact pure Hungarian duals & optimal successors!
            const Cfg lap_cfgs[] = {
                {5, false, 0.15, 0.0},    {5, true,  0.15, 0.0},
                {5, false, 0.75, 0.0},    {5, true,  0.75, 0.0},
                {5, false, 2.20, 0.0},    {5, false, 0.25, 0.0005},
                {5, true,  0.25, 0.0005}, {3, false, 0.40, 0.0006},
            };
            for (const auto& c : lap_cfgs) {
                if (timer.elapsed() > 0.68 && !pool.empty()) break;
                State st;
                if (construct_bcrit(c.mode, c.bwd, c.beta, c.noise, st)) {
                    min_cost_seen = std::min(min_cost_seen, st.cost);
                    min_cost_pool = min_cost_seen;
                    pool.push_back(st);
                    if (st.valid) archive_elite(st);
                }
            }
        }

        if (!best_feas.valid && !pool.empty()) {
            std::sort(pool.begin(), pool.end(), [](const State& a, const State& b) { return a.cost < b.cost; });
            for (size_t i = 0; i < std::min<size_t>(3, pool.size()) && !best_feas.valid; ++i) {
                repair_cost_to_budget(pool[i], 1.50);
                if (pool[i].valid) archive_elite(pool[i]);
            }
        }
        return pool;
    }

    // =========================================================================
    // Configurational-Entropy Phase-Transition Temperature Calibration (T_melt)
    // =========================================================================
    NOINL double calibrate_melt_temperature(const State& st) {
        double alpha = safe_inv_QG(st.G_m);
        double lam_wspt = tight_budget_regime ? 0.65 : 0.15;

        // 1. Structural edge utility gap / configurational entropy ln(d_eff / n_good)
        std::vector<double> gaps;
        gaps.reserve(N);
        for (int u = 1; u <= N; ++u) {
            if (cand_out_sz[u] == 0) continue;
            int v0 = cand_out[u][0];
            double best_u = e_val(alpha, u, v0) -
                            lam_wspt * static_cast<double>(pair_regret(u, v0)) * inv_B;
            double gap = best_u - row_med_util[u];
            if (gap > 1e-7) gaps.push_back(gap);
        }
        double t_edge = 0.00035;
        if (!gaps.empty()) {
            std::nth_element(gaps.begin(), gaps.begin() + gaps.size() / 2, gaps.end());
            double med_gap = gaps[gaps.size() / 2];
            double ent = std::log(std::max(3.5, avg_adj_deg / 2.8));
            t_edge = med_gap / ent;
        }

        // 2. Empirical uphill deltas on actual guided candidate moves (NOT full-span random jumps!)
        double base_obj = exact_log_obj(st.G_m, st.E_m, st.cost);
        std::vector<double> neg_d;
        neg_d.reserve(512);
        for (int tries = 0; tries < 1400 && neg_d.size() < 400; ++tries) {
            int k = rng.randint(1, N - 1);
            int u = st.pi[k];
            if ((tries & 1) == 0 || cand_out_sz[u] == 0) {
                int v = st.pi[k + 1];
                if (desc[u].test(v) || k + 1 > r[u] || k < l[v]) continue;
                int64_t dC = O[v] * pin[u] - O[u] * pin[v];
                if (st.cost + dC > B) continue;
                int prev = st.pi[k - 1], nxt = st.pi[k + 2];
                int64_t dG = (getS(prev, v) + getS(v, u) + getS(u, nxt)) -
                             (getS(prev, u) + getS(u, v) + getS(v, nxt));
                int64_t dE = (getR(prev, v) + getR(v, u) + getR(u, nxt)) -
                             (getR(prev, u) + getR(u, v) + getR(v, nxt));
                double dF = exact_log_obj(st.G_m + dG, st.E_m + dE, st.cost + dC) - base_obj;
                if (dF < -1e-9) neg_d.push_back(-dF);
            } else {
                int v = cand_out[u][rng.randint(0, std::min(6, cand_out_sz[u]) - 1)];
                int pv = st.pos[v];
                if (pv == k + 1) continue;
                int target = (pv < k) ? k : (k + 1);
                RelocPlan pl = eval_relocate_one(st, pv, target);
                if (pl.ok && st.cost + pl.dC <= B) {
                    double dF = exact_log_obj(st.G_m + pl.dG, st.E_m + pl.dE, st.cost + pl.dC) - base_obj;
                    if (dF < -1e-9) neg_d.push_back(-dF);
                } else if (k + 1 <= N && std::abs(pv - (k + 1)) >= 2) {
                    int a = std::min(pv, k + 1), b = std::max(pv, k + 1);
                    if (can_swap_slots(st, a, b)) {
                        int64_t dC, dG, dE;
                        delta_pair_swap(st, a, b, dC, dG, dE);
                        if (st.cost + dC <= B) {
                            double dF = exact_log_obj(st.G_m + dG, st.E_m + dE, st.cost + dC) - base_obj;
                            if (dF < -1e-9) neg_d.push_back(-dF);
                        }
                    }
                }
            }
        }

        last_t_edge = std::clamp(t_edge * 1.15, 0.00008, 0.00085);
        double t_emp = t_edge;
        if (neg_d.size() >= 16) {
            size_t idx = neg_d.size() / 5;
            std::nth_element(neg_d.begin(), neg_d.begin() + idx, neg_d.end());
            t_emp = neg_d[idx] / (-std::log(0.32));
        }
        return std::clamp(0.55 * t_edge + 0.45 * t_emp, 0.00006, 0.0042);
    }

    inline bool is_condensed_atsp_seed(const State& s) const {
        return has_global_lap && lap_G_upper > 0 && s.valid && comparable_ratio < 0.24 &&
               static_cast<double>(s.G_m) >= 0.90 * static_cast<double>(lap_G_upper) &&
               static_cast<double>(std::max<int64_t>(0, s.cost - min_cost_pool)) * inv_B <= 0.016;
    }

    // =========================================================================
    // High-Hit Guided Edge-Forming SA (Best-of-K + Barrier-Skip + Natural Chain + LKH 2-Step)
    // =========================================================================
    HOT_NOINL void run_sa(State& st, double end_sec, double t_start, double t_end, bool allow_oscillation) {
        if (N <= 1) return;

        double inv_QG = safe_inv_QG(st.G_m);
        double lam_pen = tight_budget_regime ? 3.5 : 12.0;
        int64_t max_over_B = std::max<int64_t>(1, B / 125);  // Max 0.8% controlled ridge excursion

        auto calc_pen = [&](int64_t c) -> double {
            return (c <= B) ? 0.0 : (lam_pen * static_cast<double>(c - B) * inv_B);
        };

        double t0 = timer.elapsed();
        double span = std::max(1e-4, end_sec - t0);
        double temp = t_start;
        double ratio_t = t_end / std::max(1e-12, t_start);

        int feas_evals = 0, tot_evals = 0;
        int64_t last_cand_G = st.G_m;
        double last_refresh_t = t0;
        uint64_t iter = 0;

        auto fast_delta_obj = [&](int64_t dG, int64_t dE, int64_t dC) -> double {
            double d_ln = 0.0;
            if (U_real > 0.0 && dG != 0) {
                double x = static_cast<double>(dG) * inv_QG;
                if (x > -0.02 && x < 0.02) d_ln = x * (1.0 - 0.5 * x);
                else if (1.0 + x > 1e-12) d_ln = std::log(1.0 + x);
                else return -1e30;
            }
            return d_ln - static_cast<double>(dC) * inv_B - 0.000002 * static_cast<double>(dE);
        };

        auto eval_net_dF = [&](int64_t dG, int64_t dE, int64_t dC) -> double {
            int64_t nc = st.cost + dC;
            if (!allow_oscillation && nc > B) return -1e30;
            if (allow_oscillation && nc > B + max_over_B) return -1e30;
            return fast_delta_obj(dG, dE, dC) - (calc_pen(nc) - calc_pen(st.cost));
        };

        auto metro_accept = [&](double dF, int64_t new_cost) -> bool {
            if (dF <= -1e20) return false;
            ++tot_evals;
            if (new_cost <= B) ++feas_evals;
            return (dF >= 0.0) || (dF > temp * log_u_tbl[(log_u_idx++) & 65535]);
        };

        auto pick_weak_cut = [&]() -> int {
            int c1 = rng.randint(1, N - 1);
            if ((rng.next_u32() & 7) == 0) return c1;
            double we = e_val(inv_QG, st.pi[c1], st.pi[c1 + 1]);
            for (int tr = 0; tr < 2; ++tr) {
                int ck = rng.randint(1, N - 1);
                double ek = e_val(inv_QG, st.pi[ck], st.pi[ck + 1]);
                if (ek < we) { we = ek; c1 = ck; }
            }
            return c1;
        };

        while (true) {
            if (tot_evals >= 1024) {
                if (allow_oscillation) {
                    double rf = static_cast<double>(feas_evals) / static_cast<double>(tot_evals);
                    if (rf < 0.40) lam_pen = std::min(300.0, lam_pen * 1.35);
                    else if (rf > 0.85) lam_pen = std::max(1.2, lam_pen * 0.85);
                    if (feas_evals == 0 && best_feas.valid) {
                        st = best_feas;
                        inv_QG = safe_inv_QG(st.G_m);
                    }
                }
                tot_evals = 0;
                feas_evals = 0;
            }
            if ((++iter & 511) == 0) {
                double now = timer.elapsed();
                if (now >= end_sec || now >= HARD_DEADLINE_SEC) break;
                double prog = (now - t0) / span;
                temp = t_start * std::pow(ratio_t, prog);
                if (prog > 0.85) allow_oscillation = false;

                if (!allow_oscillation && st.cost > B && best_feas.valid) {
                    st = best_feas;
                    inv_QG = safe_inv_QG(st.G_m);
                }
                // Fast O(1)-table live-position & G_m candidate refresh (~3ms each; skip pos-refresh on ultra-loose!)
                bool need_pos_ref = (tight_budget_regime || static_cast<double>(st.cost) * inv_B >= 0.45) &&
                                    (now - last_refresh_t >= 0.65);
                bool need_g_ref = (now - last_refresh_t >= 0.42) &&
                                  (std::abs(st.G_m - last_cand_G) > std::max<int64_t>(50000, (Q_milli_sum + st.G_m) / 10));
                if (need_pos_ref || need_g_ref) {
                    const State* ref_p = (!st.valid && best_feas.valid) ? &best_feas : &st;
                    refresh_candidates(ref_p->G_m, ref_p);
                    last_cand_G = ref_p->G_m;
                    last_refresh_t = now;
                }
            }

            uint32_t rdraw = rng.next_u32() & 127;
            if (rdraw < 10) {
                // Op 0 (~8%): Fast Adjacent Swap
                int k = rng.randint(1, N - 1);
                int u = st.pi[k], v = st.pi[k + 1];
                if (desc[u].test(v) || k + 1 > r[u] || k < l[v]) continue;
                int64_t dC = O[v] * pin[u] - O[u] * pin[v];
                int prev = st.pi[k - 1], nxt = st.pi[k + 2];
                int64_t dG = (getS(prev, v) + getS(v, u) + getS(u, nxt)) -
                             (getS(prev, u) + getS(u, v) + getS(v, nxt));
                int64_t dE = (getR(prev, v) + getR(v, u) + getR(u, nxt)) -
                             (getR(prev, u) + getR(u, v) + getR(v, nxt));
                double dF = eval_net_dF(dG, dE, dC);
                if (metro_accept(dF, st.cost + dC)) {
                    apply_adj_swap(st, k);
                    inv_QG = safe_inv_QG(st.G_m);
                    if (st.valid) update_global_best(st);
                }
            } else if (rdraw < 68) {
                // Op 1 (~45%): Bidirectional Best-of-K Candidate Edge Builder
                // (Dual-endpoint barrier-skipping relocate + direct neighbor swaps, ZERO blind barrier drops!)
                int c = pick_weak_cut();
                int u_left = st.pi[c], w_right = st.pi[c + 1];
                bool use_out = (cand_out_sz[u_left] > 0) && (cand_in_sz[w_right] == 0 || (rng.next_u32() & 1));
                if (!use_out && cand_in_sz[w_right] == 0) continue;

                int best_kind = 0; // 1 = reloc plan, 2 = pair swap
                double best_dF = -1e30;
                RelocPlan best_pl;
                int best_sa = 0, best_sb = 0;
                int64_t best_dC = 0, best_dG = 0, best_dE = 0;

                int csz = use_out ? cand_out_sz[u_left] : cand_in_sz[w_right];
                int trials = std::min(csz, 5);
                uint32_t tried_mask = 0;

                for (int t = 0; t < trials; ++t) {
                    int idx;
                    if (t < 2 && t < csz && (rng.next_u32() & 3) != 0) {
                        idx = t;
                    } else {
                        double rd = rng.next_double();
                        idx = std::min(csz - 1, static_cast<int>(rd * rd * csz));
                    }
                    if (tried_mask & (1U << idx)) {
                        idx = t % csz;
                        if (tried_mask & (1U << idx)) continue;
                    }
                    tried_mask |= (1U << idx);

                    int x, y;
                    if (use_out) { x = u_left; y = cand_out[u_left][idx]; }
                    else { x = cand_in[w_right][idx]; y = w_right; }

                    int px = st.pos[x], py = st.pos[y];
                    if (py == px + 1) continue;

                    auto try_reloc = [&](int fp, int tp) {
                        RelocPlan pl = eval_relocate_one(st, fp, tp);
                        if (pl.ok) {
                            double dF = eval_net_dF(pl.dG, pl.dE, pl.dC);
                            if (dF > best_dF) { best_dF = dF; best_kind = 1; best_pl = pl; best_dC = pl.dC; }
                        }
                    };
                    auto try_pswap = [&](int pa, int pb) {
                        if (pb >= 1 && pb <= N && std::abs(pa - pb) >= 2) {
                            int sa = std::min(pa, pb), sb = std::max(pa, pb);
                            if (can_swap_slots(st, sa, sb)) {
                                int64_t dC, dG, dE;
                                delta_pair_swap(st, sa, sb, dC, dG, dE);
                                double dF = eval_net_dF(dG, dE, dC);
                                if (dF > best_dF) {
                                    best_dF = dF; best_kind = 2; best_sa = sa; best_sb = sb;
                                    best_dC = dC; best_dG = dG; best_dE = dE;
                                }
                            }
                        }
                    };
                    try_reloc(py, (py < px) ? px : (px + 1));
                    try_reloc(px, (px < py) ? (py - 1) : py);
                    try_pswap(py, px + 1);
                    try_pswap(px, py - 1);
                }

                if (best_kind != 0 && metro_accept(best_dF, st.cost + best_dC)) {
                    if (best_kind == 1) apply_reloc_plan(st, best_pl);
                    else apply_pair_swap(st, best_sa, best_sb, best_dC, best_dG, best_dE);
                    inv_QG = safe_inv_QG(st.G_m);
                    if (st.valid) update_global_best(st);
                }
            } else if (rdraw < 98) {
                // Op 2 (~23.4%): O(1)-Amortized Best-of-2 Bidirectional Natural-Chain Splice (Left & Right, Out & In!)
                int c = pick_weak_cut();
                int u_left = st.pi[c], w_right = st.pi[c + 1];
                bool use_out = (cand_out_sz[u_left] > 0) && (cand_in_sz[w_right] == 0 || (rng.next_u32() & 1));
                if (!use_out && cand_in_sz[w_right] == 0) continue;

                int csz2 = use_out ? cand_out_sz[u_left] : cand_in_sz[w_right];
                int n_tr2 = std::min(csz2, 2);
                int first_idx = -1;

                int best_mode = 0; // 1 = right shift, 2 = left shift
                int best_a = 0, best_L = 0, best_b = 0;
                double best_dF = -1e30;
                int64_t best_dC = 0, best_dG = 0, best_dE = 0;

                for (int tr2 = 0; tr2 < n_tr2 && best_mode == 0; ++tr2) {
                    double rd = rng.next_double();
                    int idx2 = std::min(csz2 - 1, static_cast<int>(rd * rd * csz2));
                    if (idx2 == first_idx) idx2 = (idx2 + 1) % csz2;
                    if (idx2 == first_idx) break;
                    first_idx = idx2;

                    int cu = use_out ? c : st.pos[cand_in[w_right][idx2]];
                    int pv = use_out ? st.pos[cand_out[u_left][idx2]] : (c + 1);
                    if (pv == cu + 1) continue;

                if (pv > cu + 1) {
                    // C_U=[..cu] is LEFT of C_V=[pv..], separated by middle M=[cu+1 .. pv-1] of length LB
                    int LB = pv - 1 - cu;
                    int max_LC = N - (pv - 1);
                    int max_LU = cu;
                    for (int p = cu + 1; p <= pv - 1; ++p) {
                        int x = st.pi[p];
                        max_LC = std::min(max_LC, r[x] - p);
                        max_LU = std::min(max_LU, p - l[x]);
                        for (int e = red_out_beg[x]; e < red_out_beg[x + 1]; ++e) {
                            int py = st.pos[red_out_csr[e]];
                            if (py >= pv) max_LC = std::min(max_LC, py - pv);
                        }
                    }

                    if (max_LC > 0) {
                        int lim_c3 = std::min({N, pv + 40, pv - 1 + max_LC});
                        for (int c3 = pv; c3 <= lim_c3; ++c3) {
                            if (l[st.pi[c3]] > c3 - LB) break;
                            int64_t dC, dG, dE;
                            delta_shift_right(st, cu + 1, LB, c3, dC, dG, dE);
                            double dF = eval_net_dF(dG, dE, dC);
                            if (dF > best_dF) {
                                best_dF = dF; best_mode = 1;
                                best_a = cu + 1; best_L = LB; best_b = c3;
                                best_dC = dC; best_dG = dG; best_dE = dE;
                            }
                        }
                    }

                    // Shift C_U = [aL .. cu] right to pv - 1 (O(1) incremental check per aL!)
                    if (max_LU > 0) {
                        int lim_aL = std::max(1, cu - std::min(34, max_LU) + 1);
                        for (int aL = cu; aL >= lim_aL; --aL) {
                            int x = st.pi[aL];
                            int dest_x = (pv - 1) - (cu - aL);
                            if (dest_x > r[x]) break;
                            bool dag_bad = false;
                            for (int e = red_out_beg[x], lim = red_out_beg[x + 1]; e < lim; ++e) {
                                int py = st.pos[red_out_csr[e]];
                                if (py >= cu + 1 && py <= pv - 1) { dag_bad = true; break; }
                            }
                            if (dag_bad) break;
                            int LU = cu - aL + 1;
                            int64_t dC, dG, dE;
                            delta_shift_right(st, aL, LU, pv - 1, dC, dG, dE);
                            double dF = eval_net_dF(dG, dE, dC);
                            if (dF > best_dF) {
                                best_dF = dF; best_mode = 1;
                                best_a = aL; best_L = LU; best_b = pv - 1;
                                best_dC = dC; best_dG = dG; best_dE = dE;
                            }
                        }
                    }
                } else {
                    // pv <= cu: C_V=[pv..bR] is LEFT of C_U=[aL..cu]!
                    // Direction A: shift C_V=[pv..bR] RIGHT to cu (O(1) amortized check per bR!)
                    int suf_l_slack[MAXN];
                    suf_l_slack[cu + 1] = N;
                    for (int p = cu; p >= pv + 1; --p) {
                        suf_l_slack[p] = std::min(suf_l_slack[p + 1], p - l[st.pi[p]]);
                    }
                    int req_min_bR = pv;
                    int lim_bR = std::min(cu - 1, pv + 40);
                    for (int bR = pv; bR <= lim_bR; ++bR) {
                        int x = st.pi[bR];
                        req_min_bR = std::max(req_min_bR, bR + cu - r[x]);
                        for (int e = red_out_beg[x], lim = red_out_beg[x + 1]; e < lim; ++e) {
                            int py = st.pos[red_out_csr[e]];
                            if (py <= cu && py > req_min_bR) req_min_bR = py;
                        }
                        if (req_min_bR >= cu) break;
                        int LV = bR - pv + 1;
                        if (LV > suf_l_slack[bR + 1]) continue;
                        if (bR >= req_min_bR) {
                            int64_t dC, dG, dE;
                            delta_shift_right(st, pv, LV, cu, dC, dG, dE);
                            double dF = eval_net_dF(dG, dE, dC);
                            if (dF > best_dF) {
                                best_dF = dF; best_mode = 1;
                                best_a = pv; best_L = LV; best_b = cu;
                                best_dC = dC; best_dG = dG; best_dE = dE;
                            }
                        }
                    }

                    // Direction B (previously missing!): shift C_U=[aL..cu] LEFT to pv (forming u -> v!)
                    if (pv < cu) {
                        int pref_r_slack[MAXN];
                        pref_r_slack[pv - 1] = N;
                        for (int p = pv; p < cu; ++p) {
                            pref_r_slack[p] = std::min(pref_r_slack[p - 1], r[st.pi[p]] - p);
                        }
                        int req_max_aL = cu;
                        int lim_aL = std::max(pv + 1, cu - 36);
                        for (int aL = cu; aL >= lim_aL; --aL) {
                            int x = st.pi[aL];
                            req_max_aL = std::min(req_max_aL, aL + pv - l[x]);
                            for (int e = red_in_beg[x], lim = red_in_beg[x + 1]; e < lim; ++e) {
                                int pw = st.pos[red_in_csr[e]];
                                if (pw >= pv && pw < req_max_aL) req_max_aL = pw;
                            }
                            if (req_max_aL <= pv) break;
                            int LU = cu - aL + 1;
                            if (LU > pref_r_slack[aL - 1]) continue;
                            if (aL <= req_max_aL) {
                                int64_t dC, dG, dE;
                                delta_shift_left(st, aL, LU, pv, dC, dG, dE);
                                double dF = eval_net_dF(dG, dE, dC);
                                if (dF > best_dF) {
                                    best_dF = dF; best_mode = 2;
                                    best_a = aL; best_L = LU; best_b = pv;
                                    best_dC = dC; best_dG = dG; best_dE = dE;
                                }
                            }
                        }
                    }
                }
                }

                if (best_mode != 0 && metro_accept(best_dF, st.cost + best_dC)) {
                    if (best_mode == 1) apply_right_shift(st, best_a, best_L, best_b, best_dC, best_dG, best_dE);
                    else apply_left_shift(st, best_a, best_L, best_b, best_dC, best_dG, best_dE);
                    inv_QG = safe_inv_QG(st.G_m);
                    if (st.valid) update_global_best(st);
                }
            } else if (rdraw < 109 && N >= 4) {
                // Op 3A (~8.6%): O(1) Zero-Copy Candidate-Guided 3-Slot Cycle Rotation (bypasses all pinned barriers!)
                int c1 = pick_weak_cut();
                int u = st.pi[c1], w = st.pi[c1 + 1];
                if (cand_out_sz[u] == 0) continue;
                int v = cand_out[u][rng.randint(0, std::min(5, cand_out_sz[u]) - 1)];
                int pw = c1 + 1, pv = st.pos[v];
                if (pv == pw) continue;

                // Cycle: v (at pv) -> pw (forming u->v!), w (at pw) -> p3, z (at p3) -> pv
                int p3_cands[6];
                int nc = 0;
                auto add_p3 = [&](int p) {
                    if (p >= l[w] && p <= r[w] && p != pw && p != pv) {
                        for (int i = 0; i < nc; ++i) if (p3_cands[i] == p) return;
                        p3_cands[nc++] = p;
                    }
                };
                for (int i = 0; i < std::min(2, cand_out_sz[w]); ++i) add_p3(st.pos[cand_out[w][i]] - 1);
                for (int i = 0; i < std::min(2, cand_in_sz[w]); ++i) add_p3(st.pos[cand_in[w][i]] + 1);
                if (pv > 1 && cand_out_sz[st.pi[pv - 1]] > 0) add_p3(st.pos[cand_out[st.pi[pv - 1]][0]]);
                if (l[w] <= r[w]) add_p3(rng.randint(l[w], r[w]));

                int best_p1 = 0, best_p2 = 0, best_p3 = 0;
                int best_v1 = 0, best_v2 = 0, best_v3 = 0;
                int64_t best_dC = 0, best_dG = 0, best_dE = 0;
                double best_dF = -1e30;

                for (int i = 0; i < nc; ++i) {
                    int p3 = p3_cands[i];
                    int z = st.pi[p3];
                    int ps[3] = {pw, pv, p3}, vs[3] = {v, z, w};
                    sort_3slot(ps, vs);
                    int64_t dC, dG, dE;
                    if (eval_3slot_perm(st, ps[0], ps[1], ps[2], vs[0], vs[1], vs[2], dC, dG, dE)) {
                        double dF = eval_net_dF(dG, dE, dC);
                        if (dF > best_dF) {
                            best_dF = dF;
                            best_p1 = ps[0]; best_p2 = ps[1]; best_p3 = ps[2];
                            best_v1 = vs[0]; best_v2 = vs[1]; best_v3 = vs[2];
                            best_dC = dC; best_dG = dG; best_dE = dE;
                        }
                    }
                }
                if (best_p1 != 0 && metro_accept(best_dF, st.cost + best_dC)) {
                    apply_3slot_perm(st, best_p1, best_p2, best_p3, best_v1, best_v2, best_v3, best_dC, best_dG, best_dE);
                    inv_QG = safe_inv_QG(st.G_m);
                    if (st.valid) update_global_best(st);
                }
            } else if (rdraw < 114 && N >= 6) {
                // Op 3B (~4%): O(1) Candidate-Guided Equal-Length Block Swap (L=2..4, leaves all middle pins untouched!)
                int c1 = pick_weak_cut();
                int u = st.pi[c1], w = st.pi[c1 + 1];
                int best_a = 0, best_b = 0, best_L = 0;
                int64_t best_dC = 0, best_dG = 0, best_dE = 0;
                double best_dF = -1e30;

                if (cand_out_sz[u] > 0) {
                    int v = cand_out[u][rng.randint(0, std::min(5, cand_out_sz[u]) - 1)];
                    int pv = st.pos[v];
                    for (int L = 2; L <= 4; ++L) {
                        if (pv >= c1 + 1 + L && pv + L - 1 <= N && can_equal_block_swap(st, c1 + 1, pv, L)) {
                            int64_t dC, dG, dE;
                            delta_equal_block_swap(st, c1 + 1, pv, L, dC, dG, dE);
                            double dF = eval_net_dF(dG, dE, dC);
                            if (dF > best_dF) {
                                best_dF = dF; best_a = c1 + 1; best_b = pv; best_L = L;
                                best_dC = dC; best_dG = dG; best_dE = dE;
                            }
                        }
                    }
                }
                if (cand_in_sz[w] > 0) {
                    int x = cand_in[w][rng.randint(0, std::min(5, cand_in_sz[w]) - 1)];
                    int px = st.pos[x];
                    for (int L = 2; L <= 4; ++L) {
                        int a = px - L + 1, b = c1 - L + 1;
                        if (a >= 1 && a + L <= b && can_equal_block_swap(st, a, b, L)) {
                            int64_t dC, dG, dE;
                            delta_equal_block_swap(st, a, b, L, dC, dG, dE);
                            double dF = eval_net_dF(dG, dE, dC);
                            if (dF > best_dF) {
                                best_dF = dF; best_a = a; best_b = b; best_L = L;
                                best_dC = dC; best_dG = dG; best_dE = dE;
                            }
                        }
                    }
                }

                if (best_L != 0 && metro_accept(best_dF, st.cost + best_dC)) {
                    apply_equal_block_swap(st, best_a, best_b, best_L, best_dC, best_dG, best_dE);
                    inv_QG = safe_inv_QG(st.G_m);
                    if (st.valid) update_global_best(st);
                }
            } else if (rdraw < 122 && N >= 5) {
                // Op 5 (~6.3%): Candidate-Free Intact Good-Chain WSPT Or-Opt (affine-covariant chain threshold + adaptive span!)
                int c1 = pick_weak_cut();
                bool wide5 = ((rng.next_u32() & 1) == 0);
                int capL5 = wide5 ? 36 : 16;
                int span5 = wide5 ? 160 : 64;
                int a = 0, L = 0;
                if ((rng.next_u32() & 1) == 0 && c1 + 2 <= N) {
                    a = c1 + 1;
                    int maxL = std::min(capL5, N - a + 1);
                    L = 1;
                    while (L < maxL) {
                        int u1 = st.pi[a + L - 1], u2 = st.pi[a + L];
                        if (l[u2] == r[u2]) break;
                        if (e_val(inv_QG, u1, u2) < edge_good_thr(u1, 0.22)) break;
                        ++L;
                    }
                } else if (c1 >= 2) {
                    int b_end = c1;
                    int minA = std::max(1, b_end - (capL5 - 1));
                    a = b_end;
                    while (a > minA) {
                        int u1 = st.pi[a - 1], u2 = st.pi[a];
                        if (l[u1] == r[u1]) break;
                        if (e_val(inv_QG, u1, u2) < edge_good_thr(u1, 0.22)) break;
                        --a;
                    }
                    L = b_end - a + 1;
                }
                if (L < 2 || a < 1 || a + L - 1 > N) continue;

                int max_sR = N - (a + L - 1), max_sL = a - 1;
                for (int t = 0; t < L; ++t) {
                    int x = st.pi[a + t];
                    max_sR = std::min(max_sR, r[x] - (a + t));
                    max_sL = std::min(max_sL, (a + t) - l[x]);
                    for (int e = red_out_beg[x], lim = red_out_beg[x + 1]; e < lim; ++e) {
                        int py = st.pos[red_out_csr[e]];
                        if (py >= a + L) max_sR = std::min(max_sR, py - 1 - (a + L - 1));
                    }
                    for (int e = red_in_beg[x], lim = red_in_beg[x + 1]; e < lim; ++e) {
                        int pw = st.pos[red_in_csr[e]];
                        if (pw <= a - 1) max_sL = std::min(max_sL, a - (pw + 1));
                    }
                }
                if (max_sR <= 0 && max_sL <= 0) continue;

                int best_dir = 0, best_b = 0;
                int64_t best_dC = 0, best_dG = 0, best_dE = 0;
                double best_dF = -1e30;
                int limR = std::min(a + L - 1 + max_sR, a + L - 1 + span5);
                for (int b = a + L; b <= limR; ++b) {
                    if (l[st.pi[b]] > b - L) break;
                    int64_t dC, dG, dE;
                    delta_shift_right(st, a, L, b, dC, dG, dE);
                    double dF = eval_net_dF(dG, dE, dC);
                    if (dF > best_dF) {
                        best_dF = dF; best_dir = 1; best_b = b;
                        best_dC = dC; best_dG = dG; best_dE = dE;
                    }
                }
                int limL = std::max(a - max_sL, a - span5);
                for (int b = a - 1; b >= limL; --b) {
                    if (r[st.pi[b]] < b + L) break;
                    int64_t dC, dG, dE;
                    delta_shift_left(st, a, L, b, dC, dG, dE);
                    double dF = eval_net_dF(dG, dE, dC);
                    if (dF > best_dF) {
                        best_dF = dF; best_dir = -1; best_b = b;
                        best_dC = dC; best_dG = dG; best_dE = dE;
                    }
                }
                if (best_dir != 0 && metro_accept(best_dF, st.cost + best_dC)) {
                    if (best_dir == 1) apply_right_shift(st, a, L, best_b, best_dC, best_dG, best_dE);
                    else apply_left_shift(st, a, L, best_b, best_dC, best_dG, best_dE);
                    inv_QG = safe_inv_QG(st.G_m);
                    if (st.valid) update_global_best(st);
                }
            } else if (N >= 3) {
                // Op 4 (~11%): Valid-Range Guided & Budget-Compensating Pair Swap
                int c = pick_weak_cut();
                int a = ((rng.next_u32() & 1) == 0) ? c : (c + 1);
                int u = st.pi[a];
                int lo = std::max(1, l[u]), hi = std::min(N, r[u]);
                for (int e = red_in_beg[u]; e < red_in_beg[u + 1]; ++e) lo = std::max(lo, st.pos[red_in_csr[e]] + 1);
                for (int e = red_out_beg[u]; e < red_out_beg[u + 1]; ++e) hi = std::min(hi, st.pos[red_out_csr[e]] - 1);
                if (hi - lo < 2) continue;

                int best_b = -1;
                double best_dF = -1e30;
                int64_t best_dC = 0, best_dG = 0, best_dE = 0;

                for (int tr = 0; tr < 4; ++tr) {
                    int b = rng.randint(lo, hi);
                    if (std::abs(a - b) < 2) continue;
                    int sa = std::min(a, b), sb = std::max(a, b);
                    if (!can_swap_slots(st, sa, sb)) continue;
                    int64_t dC, dG, dE;
                    delta_pair_swap(st, sa, sb, dC, dG, dE);
                    double dF = eval_net_dF(dG, dE, dC);
                    if (dF > best_dF) {
                        best_dF = dF;
                        best_b = b;
                        best_dC = dC; best_dG = dG; best_dE = dE;
                    }
                }
                if (best_b != -1 && metro_accept(best_dF, st.cost + best_dC)) {
                    int sa = std::min(a, best_b), sb = std::max(a, best_b);
                    apply_pair_swap(st, sa, sb, best_dC, best_dG, best_dE);
                    inv_QG = safe_inv_QG(st.G_m);
                    if (st.valid) update_global_best(st);
                }
            }
        }
    }

    // =========================================================================
    // Bug-Free Live-CSR Deterministic VND Polish (Zero Stale Bounds Cache!)
    // =========================================================================
    HOT_NOINL bool run_vnd_polish(State& st) {
        if (N <= 1) return false;
        bool any_imp = false;
        for (int pass = 0; pass < 3; ++pass) {
            if (timer.elapsed() >= HARD_DEADLINE_SEC) break;
            bool imp = false;
            double base_obj = exact_log_obj(st.G_m, st.E_m, st.cost);

            auto try_shift_seg = [&](int a, int L) -> bool {
                int mr = N - (a + L - 1), ml = a - 1;
                for (int t = 0; t < L; ++t) {
                    int x = st.pi[a + t];
                    mr = std::min(mr, r[x] - (a + t));
                    ml = std::min(ml, (a + t) - l[x]);
                    for (int e = red_out_beg[x]; e < red_out_beg[x + 1]; ++e) {
                        int pv = st.pos[red_out_csr[e]];
                        if (pv >= a + L) mr = std::min(mr, pv - 1 - (a + L - 1));
                    }
                    for (int e = red_in_beg[x]; e < red_in_beg[x + 1]; ++e) {
                        int pw = st.pos[red_in_csr[e]];
                        if (pw <= a - 1) ml = std::min(ml, a - (pw + 1));
                    }
                }
                int best_b = -1;
                bool best_r = true;
                int64_t b_dC = 0, b_dG = 0, b_dE = 0;
                double best_o = base_obj;
                for (int b = a + L; b <= a + L - 1 + mr; ++b) {
                    if (l[st.pi[b]] > b - L) break;
                    int64_t dC, dG, dE;
                    delta_shift_right(st, a, L, b, dC, dG, dE);
                    if (st.cost + dC > B) continue;
                    double o = exact_log_obj(st.G_m + dG, st.E_m + dE, st.cost + dC);
                    if (o > best_o + 1e-13) {
                        best_o = o; best_b = b; best_r = true;
                        b_dC = dC; b_dG = dG; b_dE = dE;
                    }
                }
                for (int b = a - 1; b >= a - ml; --b) {
                    if (r[st.pi[b]] < b + L) break;
                    int64_t dC, dG, dE;
                    delta_shift_left(st, a, L, b, dC, dG, dE);
                    if (st.cost + dC > B) continue;
                    double o = exact_log_obj(st.G_m + dG, st.E_m + dE, st.cost + dC);
                    if (o > best_o + 1e-13) {
                        best_o = o; best_b = b; best_r = false;
                        b_dC = dC; b_dG = dG; b_dE = dE;
                    }
                }
                if (best_b != -1) {
                    if (best_r) apply_right_shift(st, a, L, best_b, b_dC, b_dG, b_dE);
                    else apply_left_shift(st, a, L, best_b, b_dC, b_dG, b_dE);
                    base_obj = best_o;
                    update_global_best(st);
                    imp = any_imp = true;
                    return true;
                }
                return false;
            };

            // Multi-Scale Uncapped Full-Tour Intact Good-Chain Teleportation (L = 6..64 across all N slots!)
            if (N >= 8 && timer.elapsed() < HARD_DEADLINE_SEC) {
                const double etas[2] = {0.32, 0.02};
                for (int tm_i = 0; tm_i < 2 && timer.elapsed() < HARD_DEADLINE_SEC; ++tm_i) {
                    double eta = etas[tm_i];
                    for (int rep = 0; rep < 8 && timer.elapsed() < HARD_DEADLINE_SEC; ++rep) {
                        double alpha = safe_inv_QG(st.G_m);
                        int segA[MAXN], segL[MAXN];
                        int nseg = 0;
                        for (int k = 1; k <= N;) {
                            if (l[st.pi[k]] == r[st.pi[k]]) { ++k; continue; }
                            int q = k;
                            while (q < N && (q - k + 1) < 64 && l[st.pi[q + 1]] < r[st.pi[q + 1]] &&
                                   e_val(alpha, st.pi[q], st.pi[q + 1]) >= edge_good_thr(st.pi[q], eta)) {
                                ++q;
                            }
                            if (q - k + 1 >= 6) {
                                segA[nseg] = k;
                                segL[nseg] = q - k + 1;
                                ++nseg;
                            }
                            k = q + 1;
                        }
                        bool moved = false;
                        for (int si = 0; si < nseg; ++si) {
                            if (try_shift_seg(segA[si], segL[si])) { moved = true; break; }
                        }
                        if (!moved) break;
                    }
                }
            }

            for (int L = 1; L <= std::min(5, N - 1); ++L) {
                if (timer.elapsed() >= HARD_DEADLINE_SEC) break;
                for (int a = 1; a <= N - L + 1; ++a) {
                    if ((a & 15) == 0 && timer.elapsed() >= HARD_DEADLINE_SEC) break;
                    try_shift_seg(a, L);
                }
            }

            // Live CSR precedence check on every pair swap (100% eliminates stale lo_arr/hi_arr bug!)
            if (timer.elapsed() < HARD_DEADLINE_SEC) {
                for (int a = 1; a <= N - 2; ++a) {
                    if ((a & 31) == 0 && timer.elapsed() >= HARD_DEADLINE_SEC) break;
                    int u = st.pi[a];
                    int hi_u = std::min(N, r[u]);
                    for (int e = red_out_beg[u]; e < red_out_beg[u + 1]; ++e) {
                        hi_u = std::min(hi_u, static_cast<int>(st.pos[red_out_csr[e]]) - 1);
                    }
                    for (int b = std::max(a + 2, l[u]); b <= hi_u; ++b) {
                        if (!can_move_left_to(st, st.pi[b], a)) continue;
                        int64_t dC, dG, dE;
                        delta_pair_swap(st, a, b, dC, dG, dE);
                        if (st.cost + dC > B) continue;
                        double obj = exact_log_obj(st.G_m + dG, st.E_m + dE, st.cost + dC);
                        if (obj > base_obj + 1e-13) {
                            apply_pair_swap(st, a, b, dC, dG, dE);
                            base_obj = obj;
                            update_global_best(st);
                            imp = true;
                            any_imp = true;
                            break;
                        }
                    }
                }
            }

            // Fast O(6N) Candidate-Guided Pin-Bypassing Block-Swap (L=2..4) & 3-Cycle Rotation Polish
            if (N >= 5 && timer.elapsed() < HARD_DEADLINE_SEC) {
                for (int c = 1; c < N; ++c) {
                    if ((c & 31) == 0 && timer.elapsed() >= HARD_DEADLINE_SEC) break;
                    int u = st.pi[c], w = st.pi[c + 1];
                    int lim_c = std::min(6, cand_out_sz[u]);
                    bool step_ok = false;
                    for (int ci = 0; ci < lim_c && !step_ok; ++ci) {
                        int v = cand_out[u][ci];
                        int pv = st.pos[v];
                        if (pv == c + 1) continue;
                        for (int L = 2; L <= 4; ++L) {
                            if (pv >= c + 1 + L && pv + L - 1 <= N && can_equal_block_swap(st, c + 1, pv, L)) {
                                int64_t dC, dG, dE;
                                delta_equal_block_swap(st, c + 1, pv, L, dC, dG, dE);
                                if (st.cost + dC <= B) {
                                    double obj = exact_log_obj(st.G_m + dG, st.E_m + dE, st.cost + dC);
                                    if (obj > base_obj + 1e-13) {
                                        apply_equal_block_swap(st, c + 1, pv, L, dC, dG, dE);
                                        base_obj = obj;
                                        update_global_best(st);
                                        imp = any_imp = step_ok = true;
                                        break;
                                    }
                                }
                            }
                        }
                        if (step_ok || l[w] == r[w]) continue;
                        int p3s[2] = {
                            (cand_out_sz[w] > 0) ? (st.pos[cand_out[w][0]] - 1) : 0,
                            (cand_in_sz[w] > 0) ? (st.pos[cand_in[w][0]] + 1) : 0
                        };
                        for (int pi = 0; pi < 2; ++pi) {
                            int p3 = p3s[pi];
                            if (p3 < l[w] || p3 > r[w] || p3 == c + 1 || p3 == pv) continue;
                            int ps[3] = {c + 1, pv, p3}, vs[3] = {v, st.pi[p3], w};
                            sort_3slot(ps, vs);
                            int64_t dC, dG, dE;
                            if (eval_3slot_perm(st, ps[0], ps[1], ps[2], vs[0], vs[1], vs[2], dC, dG, dE) &&
                                st.cost + dC <= B) {
                                double obj = exact_log_obj(st.G_m + dG, st.E_m + dE, st.cost + dC);
                                if (obj > base_obj + 1e-13) {
                                    apply_3slot_perm(st, ps[0], ps[1], ps[2], vs[0], vs[1], vs[2], dC, dG, dE);
                                    base_obj = obj;
                                    update_global_best(st);
                                    imp = any_imp = step_ok = true;
                                    break;
                                }
                            }
                        }
                    }
                }
            }

            if (!imp) break;
        }
        return any_imp;
    }

    void run_two_chain_burst(State& st, int num_calls) {
        const int modes[] = {2, 7, 3, 5, 6, 2, 7, 8, 4, 5, 0, 1};
        bool ultra_l = (!tight_budget_regime && static_cast<double>(st.cost) * inv_B < 0.40);
        for (int c = 0; c < num_calls && timer.elapsed() < HARD_DEADLINE_SEC; ++c) {
            int md = modes[(tc_cursor++) % 12];
            if (ultra_l && md == 5) md = 7;
            optimize_two_chain_dp(st, md, false);
        }
    }

    void run_macro_chain_burst(State& st, int full_calls, int win_calls) {
        if (N < 4) return;
        const int cmodes[] = {3, 4, 0, 1, 3, 2, 4, 0};
        for (int c = 0; c < full_calls && timer.elapsed() < HARD_DEADLINE_SEC; ++c) {
            int cm = (cand_out_sz[1] > 0 || cand_out_sz[N] > 0) ? cmodes[c & 7] : (c % 3);
            optimize_macro_chains_dp(st, 1, N, HK_MAXK, cm, false);
        }
        if (N > 28) {
            const int ws[] = {46, 78, 128, 56};
            for (int w = 0; w < win_calls && timer.elapsed() < HARD_DEADLINE_SEC; ++w) {
                int W = std::min(N, ws[w & 3]);
                int L = rng.randint(1, N - W + 1);
                int cm = (cand_out_sz[1] > 0 || cand_out_sz[N] > 0) ? cmodes[(w + 1) & 7] : (w % 3);
                optimize_macro_chains_dp(st, L, L + W - 1, HK_MAXK, cm, false);
            }
        }
    }

    // Balanced Basin-Escaping Weak-Cut Block Kick + Target-Guarded Intact-Chain Bridge Kick
    NOINL void perturb_elite_chains(State& st, int strength) {
        if (N <= 5) return;
        double alpha = safe_inv_QG(st.G_m);
        int64_t cap_B = B + std::max<int64_t>(1, B / 200);
        int max_span = std::max(8, N / 4);
        int done = 0;
        for (int tries = 0; tries < strength * 30 && done < strength; ++tries) {
            int a = rng.randint(2, N - 2);
            for (int tr = 0; tr < 2; ++tr) {
                int ca = rng.randint(2, N - 2);
                if (e_val(alpha, st.pi[ca - 1], st.pi[ca]) < e_val(alpha, st.pi[a - 1], st.pi[a])) a = ca;
            }
            int maxL = std::min(6, N - a);
            int mk = tries & 3;
            if (mk == 0) {
                int L = 1;
                while (L < maxL && l[st.pi[a + L]] < r[st.pi[a + L]] &&
                       e_val(alpha, st.pi[a + L - 1], st.pi[a + L]) >= edge_good_thr(st.pi[a + L - 1], 0.25)) {
                    ++L;
                }
                int u_prev = st.pi[a - 1];
                if (cand_out_sz[u_prev] > 0) {
                    int v = cand_out[u_prev][rng.randint(0, std::min(6, cand_out_sz[u_prev]) - 1)];
                    int pv = st.pos[v];
                    if (pv >= a + L && pv <= a + max_span && pv + L - 1 <= N &&
                        e_val(alpha, st.pi[pv - 1], v) < edge_good_thr(st.pi[pv - 1], 0.45) &&
                        can_equal_block_swap(st, a, pv, L)) {
                        int64_t dC, dG, dE;
                        delta_equal_block_swap(st, a, pv, L, dC, dG, dE);
                        if (st.cost + dC <= cap_B && dE <= 25000) {
                            apply_equal_block_swap(st, a, pv, L, dC, dG, dE);
                            ++done;
                            continue;
                        }
                    }
                }
            }
            if (mk <= 2) {
                int L = rng.randint(1, maxL);
                if (a + 2 * L <= N) {
                    int b = rng.randint(a + L, std::min(N - L + 1, a + max_span));
                    if (can_equal_block_swap(st, a, b, L)) {
                        int64_t dC, dG, dE;
                        delta_equal_block_swap(st, a, b, L, dC, dG, dE);
                        if (st.cost + dC <= cap_B) {
                            apply_equal_block_swap(st, a, b, L, dC, dG, dE);
                            ++done;
                            continue;
                        }
                    }
                }
            }
            int b = rng.randint(std::max(1, a - max_span), std::min(N, a + max_span));
            if (std::abs(a - b) >= 2) {
                int sa = std::min(a, b), sb = std::max(a, b);
                if (can_swap_slots(st, sa, sb)) {
                    int64_t dC, dG, dE;
                    delta_pair_swap(st, sa, sb, dC, dG, dE);
                    if (st.cost + dC <= cap_B) {
                        apply_pair_swap(st, sa, sb, dC, dG, dE);
                        ++done;
                    }
                }
            }
        }
    }

    // =========================================================================
    // Pruned Bitmask-DFS Variable-Depth Directed Ejection Chain (d = 3..7)
    // 100x faster than next_permutation, 100% safe when weak cut touches l==r pins!
    // =========================================================================
    NOINL bool eject_chain_once(State& st, double accept_floor = 0.0) {
        if (N < 8 || st.cost > B) return false;
        double alpha = safe_inv_QG(st.G_m);

        int c = rng.randint(1, N - 1);
        double we = e_val(alpha, st.pi[c], st.pi[c + 1]);
        for (int tr = 0; tr < 3; ++tr) {
            int ck = rng.randint(1, N - 1);
            double ek = e_val(alpha, st.pi[ck], st.pi[ck + 1]);
            if (ek < we) { we = ek; c = ck; }
        }

        int d_target = 3 + static_cast<int>(rng.next_u32() % 5); // 3..7
        int slots[16];
        int d = 0;
        bool in_slot[MAXN]{};
        auto add_slot = [&](int pos) -> bool {
            if (pos >= 1 && pos <= N && d < d_target && !in_slot[pos] && l[st.pi[pos]] < r[st.pi[pos]]) {
                in_slot[pos] = true;
                slots[d++] = pos;
                return true;
            }
            return false;
        };
        auto sample_cand = [&](int u, bool out_dir) -> int {
            int csz = out_dir ? cand_out_sz[u] : cand_in_sz[u];
            if (csz <= 0) return 0;
            double rd = rng.next_double();
            int idx = std::min(csz - 1, static_cast<int>(rd * rd * csz));
            return out_dir ? cand_out[u][idx] : cand_in[u][idx];
        };

        if ((rng.next_u32() & 3) != 0) {
            // True LKH anchor start: keep st.pi[c] fixed and eject st.pi[c+1] (or vice versa) to close pure gain cycles!
            if ((rng.next_u32() & 1) == 0) {
                add_slot(c + 1);
                int v1 = sample_cand(st.pi[c], true);
                if (v1 > 0) add_slot(st.pos[v1]);
            } else {
                add_slot(c);
                int x1 = sample_cand(st.pi[c + 1], false);
                if (x1 > 0) add_slot(st.pos[x1]);
            }
        }
        if (d < 2) {
            add_slot(c);
            add_slot(c + 1);
        }
        if (d == 0) {
            for (int rad = 1; rad <= 8 && d < 2; ++rad) {
                add_slot(c - rad);
                add_slot(c + 1 + rad);
            }
        }
        if (d == 0) {
            for (int tr = 0; tr < 10 && d == 0; ++tr) add_slot(rng.randint(1, N));
        }
        if (d == 0) return false;

        int guard = 0;
        while (d < d_target && guard++ < 40) {
            int base_pos = slots[rng.randint(0, d - 1)];
            if ((rng.next_u32() & 1) != 0) {
                // Ejected occupant w at base_pos seeks a slot ADJACENT to its own top partner (pos[y]-1 or pos[x]+1)!
                int w = st.pi[base_pos];
                bool use_out = ((rng.next_u32() & 1) != 0) && cand_out_sz[w] > 0;
                if (!use_out && cand_in_sz[w] == 0) use_out = (cand_out_sz[w] > 0);
                int partner = sample_cand(w, use_out);
                if (partner > 0) {
                    int pp = st.pos[partner];
                    int adj_slot = use_out ? (pp - 1) : (pp + 1);
                    if (!add_slot(adj_slot)) add_slot(pp);
                } else {
                    add_slot(base_pos + rng.randint(-2, 2));
                }
            } else {
                // Vacated slot base_pos invites a top partner for its fixed neighbor pi[base_pos-1] or pi[base_pos+1]!
                bool added = false;
                if (base_pos > 1 && !in_slot[base_pos - 1] && cand_out_sz[st.pi[base_pos - 1]] > 0) {
                    int v = sample_cand(st.pi[base_pos - 1], true);
                    if (v > 0) added = add_slot(st.pos[v]);
                }
                if (!added && base_pos < N && !in_slot[base_pos + 1] && cand_in_sz[st.pi[base_pos + 1]] > 0) {
                    int x = sample_cand(st.pi[base_pos + 1], false);
                    if (x > 0) added = add_slot(st.pos[x]);
                }
                if (!added) {
                    int u = st.pi[base_pos];
                    int v = sample_cand(u, cand_out_sz[u] > 0);
                    if (v > 0) add_slot(st.pos[v]);
                    else add_slot(base_pos + rng.randint(-2, 2));
                }
            }
        }
        if (d < 3) return false;
        if (d > 7) d = 7;

        std::sort(slots, slots + d);
        int nodes[7];
        for (int i = 0; i < d; ++i) nodes[i] = st.pi[slots[i]];

        uint32_t feas_mask[7]{}, req_mask[7]{};
        for (int i = 0; i < d; ++i) {
            int v = nodes[i];
            int lo_b = l[v], hi_b = r[v];
            for (int e = red_in_beg[v]; e < red_in_beg[v + 1]; ++e) {
                int w = red_in_csr[e];
                if (!in_slot[st.pos[w]]) lo_b = std::max(lo_b, static_cast<int>(st.pos[w]) + 1);
            }
            for (int e = red_out_beg[v]; e < red_out_beg[v + 1]; ++e) {
                int w = red_out_csr[e];
                if (!in_slot[st.pos[w]]) hi_b = std::min(hi_b, static_cast<int>(st.pos[w]) - 1);
            }
            for (int j = 0; j < d; ++j) {
                if (slots[j] >= lo_b && slots[j] <= hi_b) feas_mask[j] |= (1U << i);
            }
            for (int k = 0; k < d; ++k) {
                if (k != i && anc[v].test(nodes[k])) req_mask[i] |= (1U << k);
            }
        }

        int64_t A[7], Bp[7];
        bool gapL[7], gapR[7];
        int fl[7], fr[7];
        for (int j = 0; j < d; ++j) {
            int64_t movedO_before = 0, movedP_after = 0;
            for (int i = 0; i < d; ++i) {
                if (slots[i] < slots[j]) movedO_before += O[nodes[i]];
                if (slots[i] > slots[j]) movedP_after += pin[nodes[i]];
            }
            A[j] = range_O(st, 1, slots[j] - 1) - movedO_before;
            Bp[j] = range_P(st, slots[j] + 1, N) - movedP_after;
            gapL[j] = (j == 0 || slots[j] > slots[j - 1] + 1);
            gapR[j] = (j == d - 1 || slots[j + 1] > slots[j] + 1);
            fl[j] = gapL[j] ? st.pi[slots[j] - 1] : 0;
            fr[j] = gapR[j] ? st.pi[slots[j] + 1] : 0;
        }

        int64_t old_ac = 0, old_g = 0, old_e = 0, run_o = 0;
        for (int j = 0; j < d; ++j) {
            int v = nodes[j];
            old_ac += pin[v] * (A[j] + run_o) + O[v] * Bp[j];
            run_o += O[v];
            int up = gapL[j] ? fl[j] : nodes[j - 1];
            old_g += getS(up, v) + (gapR[j] ? getS(v, fr[j]) : 0);
            old_e += getR(up, v) + (gapR[j] ? getR(v, fr[j]) : 0);
        }

        double base_obj = exact_log_obj(st.G_m, st.E_m, st.cost);
        double best_obj = base_obj + accept_floor;
        bool have_best = false;
        int cur_perm[7], best_perm[7];
        int64_t best_dC = 0, best_dG = 0, best_dE = 0;

        auto dfs = [&](auto& self, int j, uint32_t used, int prev_v,
                       int64_t cur_o, int64_t cur_ac, int64_t cur_g, int64_t cur_e, bool is_id) -> void {
            if (j == d) {
                if (is_id) return;
                int64_t dC = cur_ac - old_ac;
                int64_t nc = st.cost + dC;
                if (nc > B) return;
                int64_t dG = cur_g - old_g, dE = cur_e - old_e;
                double obj = exact_log_obj(st.G_m + dG, st.E_m + dE, nc);
                if (obj > best_obj + 1e-13) {
                    best_obj = obj;
                    have_best = true;
                    best_dC = dC;
                    best_dG = dG;
                    best_dE = dE;
                    for (int t = 0; t < d; ++t) best_perm[t] = cur_perm[t];
                }
                return;
            }
            uint32_t cand = feas_mask[j] & ~used;
            bool gl = gapL[j], gr = gapR[j];
            int flj = fl[j], frj = fr[j];
            int64_t Aj_o = A[j] + cur_o, Bpj = Bp[j];
            while (cand) {
                int i = __builtin_ctz(cand);
                cand &= cand - 1;
                if ((req_mask[i] & used) != req_mask[i]) continue;
                int v = nodes[i];
                cur_perm[j] = i;
                int up = gl ? flj : prev_v;
                int64_t dg = getS(up, v) + (gr ? getS(v, frj) : 0);
                int64_t de = getR(up, v) + (gr ? getR(v, frj) : 0);
                self(self, j + 1, used | (1U << i), v, cur_o + O[v],
                     cur_ac + pin[v] * Aj_o + O[v] * Bpj, cur_g + dg, cur_e + de, is_id && (i == j));
            }
        };
        dfs(dfs, 0, 0U, 0, 0, 0, 0, 0, true);

        if (!have_best) return false;
        for (int j = 0; j < d; ++j) st.pi[slots[j]] = static_cast<int16_t>(nodes[best_perm[j]]);
        sync_span(st, slots[0], slots[d - 1]);
        st.cost += best_dC;
        st.G_m += best_dG;
        st.E_m += best_dE;
        st.valid = (st.cost <= B);
        if (st.valid) archive_elite(st);
        return true;
    }

    int run_eject_burst(State& st, int max_attempts, double time_cap_sec, double accept_floor = 0.0) {
        if (N < 8 || st.cost > B) return 0;
        double t_start = timer.elapsed();
        int applied = 0;
        for (int i = 0; i < max_attempts; ++i) {
            if ((i & 31) == 0) {
                double now = timer.elapsed();
                if (now >= HARD_DEADLINE_SEC || now - t_start >= time_cap_sec) break;
            }
            if (eject_chain_once(st, accept_floor)) {
                ++applied;
                if (accept_floor < 0.0 && applied >= 2) break;
            }
        }
        return applied;
    }

    NOINL void run_endgame_pass(State& fin, int round_id, bool full_contiguous_hk) {
        if (timer.elapsed() >= HARD_DEADLINE_SEC) return;

        // 1. Multi-Scale LKH-Cut & Weak-Cut Macro-Chain Exact Held-Karp DP (W=46..128 + Global [1,N])
        run_macro_chain_burst(fin, N >= 300 ? 3 : 5, N >= 300 ? 8 : 16);

        // 2. Fast Narrow-Band KKT-Adaptive Dual-Granularity Two-Chain DP burst
        run_two_chain_burst(fin, N >= 300 ? 28 : 16);

        // 3. j-Collapsed Global Cross-Pin Multi-Chain + Full-Span Windowed CS-MCRR Exact DP
        if (timer.elapsed() < HARD_DEADLINE_SEC) {
            run_csmcrr_burst(fin, 4, N >= 300 ? 12 : 16, round_id);
        }

        // 4. Pruned-DFS Variable-Depth Directed Ejection Chain strict-improvement burst (d=3..7)
        if (timer.elapsed() < HARD_DEADLINE_SEC) {
            run_eject_burst(fin, N >= 300 ? 280 : 360, 0.020, 0.0);
        }

        // 5. Contiguous & Pin-Skipping Movable Exact Held-Karp Subset DP (K=12 fast sweep for N < 300)
        if (full_contiguous_hk && N < 300 && timer.elapsed() < HARD_DEADLINE_SEC) {
            int winK = std::min(N, 12);
            int stride = std::max(1, winK / 2);
            int offset = (round_id & 1) * std::max(1, stride / 2);
            for (int L = 1 + offset; L + winK - 1 <= N && timer.elapsed() < HARD_DEADLINE_SEC; L += stride) {
                int slots[16];
                for (int i = 0; i < winK; ++i) slots[i] = L + i;
                optimize_slots_exact_dp(fin, slots, winK, false);
            }
            if (lock_ratio > 0.0) {
                for (int L = 1 + offset; L <= N && timer.elapsed() < HARD_DEADLINE_SEC; L += std::max(4, winK / 2)) {
                    int slots[16];
                    int K = 0;
                    for (int p = L; p <= N && K < winK; ++p) {
                        if (l[fin.pi[p]] < r[fin.pi[p]]) slots[K++] = p;
                    }
                    if (K >= 2) optimize_slots_exact_dp(fin, slots, K, false);
                }
            }
        }

        // 6. Deterministic Live-CSR VND + Macro-Chain, Two-Chain & Global CS-MCRR polish
        if (timer.elapsed() < HARD_DEADLINE_SEC) run_vnd_polish(fin);
        if (timer.elapsed() < HARD_DEADLINE_SEC) run_macro_chain_burst(fin, N >= 300 ? 2 : 4, 2);
        if (timer.elapsed() < HARD_DEADLINE_SEC) run_two_chain_burst(fin, N >= 300 ? 12 : 8);
        if (timer.elapsed() < HARD_DEADLINE_SEC) run_csmcrr_burst(fin, 2, 0, round_id + 1);
        if (fin.valid) archive_elite(fin);

        // 7. A*-Potential Two-Parent Merge DP (Forward on elites + Backward Order-Filter on best_feas!)
        if (best_feas.valid && fin.valid && timer.elapsed() < HARD_DEADLINE_SEC) {
            State child;
            if (optimize_parent_merge_dp(best_feas, fin, child, false)) fin = child;
            if (optimize_parent_merge_dp(best_feas, fin, child, true)) fin = child;
        }
        if (elites.size() >= 2 && fin.valid && timer.elapsed() < HARD_DEADLINE_SEC) {
            for (size_t ei = 0; ei < elites.size() && timer.elapsed() < HARD_DEADLINE_SEC; ++ei) {
                State child;
                if (optimize_parent_merge_dp(fin, elites[ei], child, (ei & 1) != 0)) fin = child;
            }
        }
        if (fin.valid) archive_elite(fin);
    }

    inline int st_pi_safe(const State& s, int p) const { return s.pi[p]; }

    NOINL void solve() {
        init_tables();
        read_input();

        if (N == 1) {
            std::printf("1\n");
            return;
        }

        tighten_constraints();

        // Instant exit if all positions are uniquely fixed!
        if (locked_cnt == N) {
            State fixed_st;
            for (int i = 1; i <= N; ++i) fixed_st.pi[l[i]] = static_cast<int16_t>(i);
            for (int k = 1; k <= N; ++k) {
                if (k > 1) std::putchar(' ');
                std::printf("%d", fixed_st.pi[k]);
            }
            std::putchar('\n');
            return;
        }

        compute_sidney_ranks();
        auto pool = build_initial_pool();

        // Fallback topological + bubble construction if pool is somehow empty
        if (pool.empty()) {
            State st;
            for (int k = 1; k <= N; ++k) st.pi[k] = static_cast<int16_t>(topo_order[k - 1]);
            eval_full(st);
            pool.push_back(st);
            if (st.valid) archive_elite(st);
        }

        // Dedicated budget-feasibility rescue if still no Cost <= B state
        if (!best_feas.valid) {
            std::sort(pool.begin(), pool.end(), [](const State& a, const State& b) { return a.cost < b.cost; });
            for (size_t i = 0; i < std::min<size_t>(3, pool.size()) && !best_feas.valid; ++i) {
                double cut = std::min(HARD_DEADLINE_SEC - 0.15, timer.elapsed() + 1.80);
                repair_cost_to_budget(pool[i], cut);
                if (pool[i].valid) archive_elite(pool[i]);
            }
        }

        const State& ref_init = best_feas.valid ? best_feas : pool[0];
        refresh_candidates(ref_init.G_m, &ref_init);

        // Small-N Exact Held-Karp + Guided SA Polish
        if (N <= HK_MAXK && best_feas.valid) {
            State dp_st = best_feas;
            int slots[HK_MAXK];
            for (int i = 0; i < N; ++i) slots[i] = i + 1;
            optimize_slots_exact_dp(dp_st, slots, N, false);
            optimize_slots_exact_dp(dp_st, slots, N, false);
            double tm = calibrate_melt_temperature(best_feas);
            run_sa(dp_st, std::min(1.80, HARD_DEADLINE_SEC), tm * 1.4, tm * 0.02, true);
            if (best_feas.valid) {
                State fin = best_feas;
                optimize_slots_exact_dp(fin, slots, N, false);
                run_vnd_polish(fin);
            }
        } else {
            // Sort pool & pick up to 4 genuinely diverse seeds (no 3x identical Sidney clones!)
            std::sort(pool.begin(), pool.end(), [&](const State& a, const State& b) {
                if (a.valid != b.valid) return a.valid > b.valid;
                if (!a.valid) return a.cost < b.cost;
                return exact_log_obj(a.G_m, a.E_m, a.cost) > exact_log_obj(b.G_m, b.E_m, b.cost);
            });

            bool big_open_cost = (N >= 300 && lock_ratio < 0.02 &&
                                  (tight_budget_regime ||
                                   static_cast<double>(best_feas.valid ? best_feas.cost : min_cost_pool) * inv_B >= 0.45));
            std::vector<State> seeds;
            size_t max_seeds = big_open_cost ? 2 : 3;
            int sim_cap = std::max(1, static_cast<int>((N - 1) * 0.86));
            for (const auto& cand : pool) {
                bool dup = false;
                for (const auto& s : seeds) {
                    if (edge_overlap_count(cand, s) >= sim_cap) { dup = true; break; }
                }
                if (!dup) seeds.push_back(cand);
                if (seeds.size() >= max_seeds) break;
            }
            if (seeds.empty()) seeds.push_back(pool[0]);

            for (auto& s : seeds) {
                if (s.valid) {
                    run_macro_chain_burst(s, 4, 2);
                    run_two_chain_burst(s, 8);
                    run_csmcrr_burst(s, 2, 0, 0);
                    archive_elite(s);
                }
            }

            double t_melt = calibrate_melt_temperature(best_feas.valid ? best_feas : seeds[0]);

            // Stage 1 (up to 0.88s): Seed-Quality-Adaptive Multi-Seed Exploration
            double explore_end = 0.88;
            double now = timer.elapsed();
            if (now < explore_end && seeds.size() > 1) {
                double per_seed = (explore_end - now) / static_cast<double>(seeds.size());
                for (size_t si = 0; si < seeds.size(); ++si) {
                    auto& s = seeds[si];
                    bool condensed = (si == 0 && is_condensed_atsp_seed(s));
                    double ts_beg = condensed ? std::min(t_melt * 0.88, last_t_edge * 0.95)
                                              : (t_melt * (big_open_cost ? 1.50 : 1.35));
                    double ts_end = condensed ? std::min(t_melt * 0.28, last_t_edge * 0.30)
                                              : (t_melt * (big_open_cost ? 0.42 : 0.40));
                    run_sa(s, timer.elapsed() + per_seed, ts_beg, ts_end, true);
                    if (!s.valid && s.cost > B) {
                        optimize_macro_chains_dp(s, 1, N, HK_MAXK, 1, true);
                        optimize_two_chain_dp(s, 2, true);
                    }
                    if (s.valid) {
                        run_macro_chain_burst(s, 3, 6);
                        run_two_chain_burst(s, 8);
                        run_csmcrr_burst(s, 2, 0, static_cast<int>(si));
                        archive_elite(s);
                    }
                }
                if (elites.size() >= 2 && best_feas.valid) {
                    State cur = best_feas;
                    for (size_t ei = 0; ei < elites.size(); ++ei) {
                        State merged;
                        if (optimize_parent_merge_dp(cur, elites[ei], merged, (ei & 1) != 0)) cur = merged;
                    }
                }
            }

            // Stage 2 (0.88s -> 3.16s / 3.44s): Anti-Over-Condensation Deep Relay SA + Mid-Run Live Hungarian & Exact DP
            State work = best_feas.valid ? best_feas : seeds[0];
            refresh_candidates(work.G_m, &work);
            double t_base2 = is_condensed_atsp_seed(work) ? std::min(t_melt, last_t_edge * 1.15) : t_melt;

            double mid_sa_t = (N >= 300 ? 2.82 : 2.52);
            double stage2_end = (N >= 300 ? 3.44 : 3.16);
            if (timer.elapsed() < mid_sa_t) {
                run_sa(work, mid_sa_t, t_base2 * 0.58, t_base2 * 0.16, true);
                if (best_feas.valid) work = best_feas;
                run_macro_chain_burst(work, 4, 12);
                run_two_chain_burst(work, 12);
                run_csmcrr_burst(work, 4, 5, 1);
                run_eject_burst(work, 180, 0.015, 0.0);
                if (work.valid) archive_elite(work);

                if (N <= 500 && work.valid &&
                    (tight_budget_regime || static_cast<double>(work.cost) * inv_B >= 0.45) &&
                    timer.elapsed() + 0.10 < stage2_end) {
                    bool near_B = tight_budget_regime ||
                                  (static_cast<double>(B - work.cost) * inv_B < 0.020);
                    State lap_mid, alt_mid;
                    bool has_alt_mid = false;
                    if (run_global_lap_and_patch(work.G_m,
                                                 near_B ? 0.65 : 0.22,
                                                 near_B ? 0.24 : 0.09,
                                                 near_B ? 0.18 : 0.0,
                                                 near_B ? 0.75 : 0.15,
                                                 near_B ? &work : nullptr,
                                                 lap_mid, &alt_mid, &has_alt_mid)) {
                        auto harvest_mid = [&](State& sm) {
                            if (!sm.valid && sm.cost > B) {
                                optimize_macro_chains_dp(sm, 1, N, HK_MAXK, 0, true);
                                if (sm.cost > B) optimize_two_chain_dp(sm, 0, true);
                            }
                            if (sm.valid) {
                                archive_elite(sm);
                                State merged;
                                if (optimize_parent_merge_dp(work, sm, merged, false)) work = merged;
                                if (optimize_parent_merge_dp(work, sm, merged, true)) work = merged;
                            }
                        };
                        harvest_mid(lap_mid);
                        if (has_alt_mid) harvest_mid(alt_mid);
                        if (best_feas.valid &&
                            exact_log_obj(best_feas.G_m, best_feas.E_m, best_feas.cost) >
                                exact_log_obj(work.G_m, work.E_m, work.cost) + 1e-13) {
                            work = best_feas;
                        }
                    }
                }
                refresh_candidates(work.G_m, &work);
            }

            if (timer.elapsed() < stage2_end) {
                if (best_feas.valid && exact_log_obj(best_feas.G_m, best_feas.E_m, best_feas.cost) >
                                           exact_log_obj(work.G_m, work.E_m, work.cost) + 1e-13) {
                    work = best_feas;
                }
                double t_base2b = is_condensed_atsp_seed(work) ? std::min(t_melt, last_t_edge * 1.15) : t_melt;
                run_sa(work, stage2_end, t_base2b * 0.16, t_base2b * 0.030, true);
                if (!work.valid && best_feas.valid) work = best_feas;
                if (work.valid) archive_elite(work);
            }

            // Stage 3 (3.16s/3.44s -> 4.68s): Full Endgame Polish + Directed-Ejection / Bounded-Chain ILS
            if (best_feas.valid && timer.elapsed() < HARD_DEADLINE_SEC) {
                State fin0 = best_feas;
                run_endgame_pass(fin0, 0, true);
                if (best_feas.valid) refresh_candidates(best_feas.G_m, &best_feas);
            }

            int round_id = 1;
            int stag_cnt = 0;
            int min_kick = std::max(3, N / 55);
            int max_kick_base = std::max(7, N / 22);
            int max_kick_deep = std::max(8, N / 14 + 3);
            int kick_scale = min_kick;
            while (best_feas.valid && timer.elapsed() < HARD_DEADLINE_SEC - 0.08) {
                double prev_best = best_feas_obj;

                State kicked = (round_id % 3 == 0 && elites.size() >= 2)
                                   ? elites[rng.randint(0, static_cast<int>(elites.size()) - 1)]
                                   : best_feas;
                if (round_id & 1) {
                    int na = run_eject_burst(kicked, 110, 0.014, -0.0015);
                    if (na == 0) perturb_elite_chains(kicked, kick_scale);
                } else {
                    perturb_elite_chains(kicked, kick_scale);
                }

                double burst_end = std::min(HARD_DEADLINE_SEC, timer.elapsed() + (N >= 300 ? 0.22 : 0.15));
                run_sa(kicked, burst_end, t_melt * (N >= 300 ? 0.42 : 0.28), t_melt * 0.015, true);
                if (!kicked.valid && kicked.cost > B && timer.elapsed() < HARD_DEADLINE_SEC) {
                    const int rep_m[] = {5, 7, 2, 0, 7, 5};
                    optimize_macro_chains_dp(kicked, 1, N, HK_MAXK, round_id % 3, true);
                    if (kicked.cost > B) optimize_two_chain_dp(kicked, rep_m[round_id % 6], true);
                }
                if (timer.elapsed() >= HARD_DEADLINE_SEC) break;

                if (check_dag_pos_only(kicked)) {
                    run_endgame_pass(kicked, round_id, (round_id & 1) == 1);
                }
                ++round_id;

                if (best_feas_obj > prev_best + 1e-13) {
                    kick_scale = min_kick;
                    stag_cnt = 0;
                    State repolish = best_feas;
                    run_endgame_pass(repolish, round_id++, false);
                } else {
                    ++stag_cnt;
                    bool deep_esc = (N >= 300 && stag_cnt >= 2 && !is_condensed_atsp_seed(best_feas) &&
                                     static_cast<double>(best_feas.cost) * inv_B >= 0.48);
                    kick_scale = std::min(deep_esc ? max_kick_deep : max_kick_base,
                                          kick_scale + (deep_esc ? 2 : 1));
                }
            }
        }

        State out_st = best_feas.valid ? best_feas : last_verified_best;
        eval_full(out_st);
        if (!out_st.valid && last_verified_best.valid) {
            out_st = last_verified_best;
            eval_full(out_st);
        }
        if (!out_st.valid && !pool.empty()) out_st = pool[0];

        {
            bool seen[MAXN]{};
            int missing[MAXN];
            int nm = 0;
            for (int k = 1; k <= N; ++k) {
                int v = out_st.pi[k];
                if (v >= 1 && v <= N && !seen[v]) seen[v] = true;
                else out_st.pi[k] = 0;
            }
            for (int v = 1; v <= N; ++v) if (!seen[v]) missing[nm++] = v;
            for (int k = 1, mi = 0; k <= N; ++k) {
                if (out_st.pi[k] == 0) out_st.pi[k] = static_cast<int16_t>(missing[mi++]);
            }
        }

        for (int k = 1; k <= N; ++k) {
            if (k > 1) std::putchar(' ');
            std::printf("%d", out_st.pi[k]);
        }
        std::putchar('\n');
        std::fflush(stdout);
    }
};

}  // namespace

int main() {
    static Solver solver;
    solver.solve();
    return 0;
}
