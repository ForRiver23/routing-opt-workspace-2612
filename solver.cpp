// CF 2291A | Multi-Agent Collaboration Routing | v16-AB ab_fast_exact
// Search heuristic for directed, precedence-constrained paths.
// The global incumbent always uses the exact token cost and log objective.
// Prices, annealing penalties and cached repair values are proposal
// heuristics. All final windows, original DAG arcs and the budget are mandatory.
#if defined(__GNUC__) && !defined(__clang__)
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
// Charge process CPU at full rate. Keep a separate wall-time backstop against
// descheduling. Poll inside long passes and leave room for the last scan and output.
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
        return std::max(cpu, wall * 0.60);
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
        return (hi <= lo)
                   ? lo
                   : (lo + static_cast<int>((uint64_t(next_u32()) * static_cast<uint32_t>(hi - lo + 1)) >> 32));
    }
    inline double next_double() { return static_cast<double>(next_u64() >> 11) * (1.0 / 9007199254740992.0); }
};

struct alignas(64) Bit512 {
    uint64_t w[8]{};

    FAST_TARGET inline void clear() { std::memset(w, 0, sizeof(w)); }
    // Clear the half-open interval [lo,hi). The highest possible hi is 501.
    inline void clear_interval(int lo, int hi) {
        int a = lo >> 6, b = hi >> 6;
        uint64_t before = (1ULL << (lo & 63)) - 1, after = (~0ULL) << (hi & 63);
        if (a == b) w[a] &= before | after;
        else {
            w[a] &= before;
            for (int i = a + 1; i < b; ++i) w[i] = 0;
            w[b] &= after;
        }
    }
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
    // Each original pair cost is at most 50000 * 10000. Both arguments
    // are bounded by CAP, including the sentinel for an unavailable side.
    return a >= CAP - b ? CAP : a + b;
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

// Dinic's algorithm with fixed storage for the Sidney decomposition.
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
        to[ecnt] = v;
        cap[ecnt] = c;
        nxt[ecnt] = head[u];
        head[u] = ecnt++;
        to[ecnt] = u;
        cap[ecnt] = 0.0;
        nxt[ecnt] = head[v];
        head[v] = ecnt++;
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

    // Low to high, each edge stores risk (16 bits), gain (20), recent visit
    // frequency (8) and a signed repair priority (20). A move replaces at most
    // five links. Its absolute differences fit in 5,000, 500,000 and 120.
    // Accumulate a path in separate fields. Only risk and gain affect the
    // true objective. The two high fields guide proposals.
    alignas(64) uint64_t edge_data[MAXN * MAXN]{};
    int edge_pitch = 0;

    Bit512 desc[MAXN], anc[MAXN], can_adj[MAXN];
    int adj_deg_out[MAXN]{}, adj_deg_in[MAXN]{};
    double avg_adj_deg = 0.0;

    // Flat CSR transitive reduction graph
    int16_t red_in_csr[MAXN * MAXN]{}, red_out_csr[MAXN * MAXN]{};
    int32_t red_in_beg[MAXN + 1]{}, red_out_beg[MAXN + 1]{};
    // The compact lists for move checks follow the complete lists in
    // the same CSR buffers. Keep the original neighbor order for seeding.
    int32_t scan_in_beg[MAXN + 1]{}, scan_out_beg[MAXN + 1]{};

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

    static constexpr int KCAND = 18;
    int cand_out[MAXN][KCAND]{}, cand_out_sz[MAXN]{};
    int cand_in[MAXN][KCAND]{}, cand_in_sz[MAXN]{};
    double price_in[MAXN]{}, price_out[MAXN]{};
    struct TransportArc {
        int u, v;
        double mass;
    };
    TransportArc pool_edges[2 * MAXN * KCAND]{};
    double row_med_util[MAXN]{};
    double in_peak[MAXN]{};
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

    // Workspace for the subset DP on at most 13 chains.
    static constexpr int HK_MAXK = 13;
    double hk_dp[1 << HK_MAXK][HK_MAXK];
    int64_t hk_cost[1 << HK_MAXK][HK_MAXK];
    uint8_t hk_par[1 << HK_MAXK][HK_MAXK];
    int64_t hk_maskO[1 << HK_MAXK];
    int hk_maskLen[1 << HK_MAXK];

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

    // Add half a unit at the previous field before shifting, which cancels
    // a possible borrow when its difference was negative.
    static inline int32_t gain_change(uint64_t word) {
        return static_cast<int32_t>(((word + 32768) >> 16) << 12) >> 12;
    }
    static inline int change_heat(uint64_t word) {
        return static_cast<int8_t>((word + (1ULL << 35) + 32768) >> 36);
    }
    inline void set_heat(int u, int v, int z) {
        auto& word = edge(u, v);
        word = (word & ~(255ULL << 36)) | (uint64_t(z) << 36);
    }
    inline uint64_t& edge(int u, int v) { return edge_data[u * edge_pitch + v]; }
    inline uint64_t edge(int u, int v) const { return edge_data[u * edge_pitch + v]; }
    inline int32_t getS(int u, int v) const { return static_cast<int32_t>((edge(u, v) >> 16) & 131071); }
    inline int32_t getR(int u, int v) const { return static_cast<int32_t>(edge(u, v) & 65535); }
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
        // Keep the sentinel column. Use an odd number of 64-byte lines
        // per row to spread column accesses across cache sets (N <= 500).
        edge_pitch = ((N + 8) & ~15) + 8;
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
            for (int j = 1; j <= N; ++j) edge(i, j) = static_cast<uint64_t>(sc.read_milli()) << 16;
        }
        for (int i = 1; i <= N; ++i) {
            for (int j = 1; j <= N; ++j) edge(i, j) |= sc.read_milli();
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

    FAST_TARGET inline int64_t pair_regret(int u, int v) const { return O[u] * pin[v] - pair_min_cost(u, v); }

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

            // Tighten the position windows using Hall intervals in O(N^3).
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

            // Add the precedence constraints implied by disjoint windows.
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

        // An acyclic graph has at most N*(N-1)/2 arcs. Both copies fit.
        // Windows imply u before v if r[u] <= l[v], including equality
        // since distinct agents cannot occupy the same position.
        int ni = red_in_beg[N + 1], no = red_out_beg[N + 1];
        for (int u = 1; u <= N; ++u) {
            scan_in_beg[u] = ni;
            scan_out_beg[u] = no;
            for (int i = red_in_beg[u]; i < red_in_beg[u + 1]; ++i) {
                int v = red_in_csr[i];
                if (r[v] > l[u]) red_in_csr[ni++] = static_cast<int16_t>(v);
            }
            for (int i = red_out_beg[u]; i < red_out_beg[u + 1]; ++i) {
                int v = red_out_csr[i];
                if (r[u] > l[v]) red_out_csr[no++] = static_cast<int16_t>(v);
            }
        }
        scan_in_beg[N + 1] = ni;
        scan_out_beg[N + 1] = no;

        locked_cnt = 0;
        int64_t comp_pairs = 0;
        int64_t total_adj = 0;
        for (int i = 1; i <= N; ++i) {
            if (l[i] == r[i]) ++locked_cnt;
            comp_pairs += desc[i].count();
            total_adj += adj_deg_out[i];
        }
        lock_ratio = static_cast<double>(locked_cnt) / std::max(1, N);
        comparable_ratio =
            (N > 1) ? (2.0 * static_cast<double>(comp_pairs) / (static_cast<double>(N) * (N - 1))) : 1.0;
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
    FAST_TARGET inline double get_fgap_norm(int u, int v) const { return wspt_fgap[(u << 9) | v]; }

    // Price the two endpoints, a midpoint and a weighted meeting point.
    // Each insertion uses an exact prefix cost. The best of the four is a heuristic.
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
        if (lo > hi) return;
        st.tight_L.clear_interval(lo, hi + 1);
        st.tight_R.clear_interval(lo, hi + 1);
        for (int p = lo; p <= hi; ++p) {
            int x = st.pi[p];
            st.pos[x] = static_cast<int16_t>(p);
            st.prefO32[p] = st.prefO32[p - 1] + O32[x];
            st.prefP32[p] = st.prefP32[p - 1] + pin32[x];
            if (l[x] == p) st.tight_L.set(p);
            if (r[x] == p) st.tight_R.set(p);
        }
    }

    // Verify a feasible incumbent before copying it into the archive.
    void update_global_best(const State& st) {
        if (st.cost > B) return;
        double obj = exact_log_obj(st.G_m, st.E_m, st.cost);
        if (!best_feas.valid || obj > best_feas_obj + 1e-13) {
            if (!check_dag_pos_only(st)) return;
            best_feas = st;
            best_feas.valid = true;
            best_feas_obj = obj;
            if (recording) capture_route(st, true);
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

    // Project the tour onto a topological order within the position windows.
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
                    double reg_pen =
                        (beta_reg > 0.0) ? (beta_reg * static_cast<double>(rem_regret[u]) * inv_B) : 0.0;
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

    // Repair a Hungarian tour by moving its conflicting nodes.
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
                    double al =
                        lap_alpha_ref > 0.0
                            ? lap_alpha_ref
                            : (1.0 / std::max(1000.0, static_cast<double>(Q_milli_sum) + 65000.0 * (N - 1)));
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
                if (p < l[u] || p > r[u]) {
                    win_u = u;
                    break;
                }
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
                                        double beta_proj, const State* ref_st, State& patched_out,
                                        State* alt_proj_out = nullptr, bool* has_alt_out = nullptr) {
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

        // DAG-aware greedy asymmetric cycle patching (preserves orientation of all edges)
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

        // Try both the in-place repair and a guided topological projection.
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
        if (ok_rep) {
            patched_out = rep;
            return true;
        }
        if (ok_proj) {
            patched_out = proj;
            return true;
        }
        return false;
    }

    // =========================================================================
    // Candidate lists for both orientations, priced in the current order
    // =========================================================================

    // Reprice all directed links at refresh and reprice touched links
    // immediately after learning from a continuation. The fixed-point price affects ranking only.
    inline void quote_edge(int u, int v, double inv_QG) {
        double quote = e_val(inv_QG, u, v) - 0.115 * (row_top_e[u] + in_peak[v]) -
                       0.75 * (price_out[u] + price_in[v]) - 0.65 * link_credit[(u << 9) | v];
        uint64_t& word = edge(u, v);
        int64_t value = static_cast<int64_t>(std::clamp(quote, -.249, .249) * 2097152.);
        word = (word & ((1ULL << 44) - 1)) | (static_cast<uint64_t>(value) << 44);
    }

    NOINL void refresh_candidates(int64_t G_ref_milli, const State* ref_st = nullptr) {
        double alpha = safe_inv_QG(G_ref_milli);
        bool warm = relay_temp == 0.0;
        double lam_wspt = tight_budget_regime ? 0.65 : 0.15;
        // Rank both directions by edge value and live placement cost.
        // Calibration uses a WSPT-adjusted row median. The endgame
        // uses the unpriced edge distribution. Neither changes the true score.
        struct CandItem {
            double live_sc;
            int v;
        };
        CandItem buf[MAXN];
        double utils[MAXN], evs[MAXN];

        int in_cnt[MAXN]{};
        // Bounds for a single node if its direct neighbors stay at their
        // current positions. These intervals are only a ranking heuristic.
        int first[MAXN], last[MAXN];
        if (ref_st != nullptr) {
            for (int u = 1; u <= N; ++u) {
                first[u] = l[u];
                last[u] = r[u];
                for (int j = red_in_beg[u]; j < red_in_beg[u + 1]; ++j)
                    first[u] = std::max(first[u], ref_st->pos[red_in_csr[j]] + 1);
                for (int j = red_out_beg[u]; j < red_out_beg[u + 1]; ++j)
                    last[u] = std::min(last[u], ref_st->pos[red_out_csr[j]] - 1);
            }
        }

        for (int u = 1; u <= N; ++u) {
            int cnt = 0;
            for (int w = 0; w < 8; ++w) {
                uint64_t mask = can_adj[u].w[w];
                while (mask) {
                    int v = (w << 6) + __builtin_ctzll(mask);
                    mask &= mask - 1;
                    if (v < 1 || v > N) continue;
                    double ev = e_val(alpha, u, v);
                    // Account for the prefix cost of meeting and the distance
                    // from currently available positions. These are soft prices.
                    // Each proposed move must still satisfy the exact constraints.
                    double live_sc = ev;
                    if (ref_st) {
                        int pu = ref_st->pos[u], pv = ref_st->pos[v];
                        int z = std::clamp(pu, first[v] - 1, last[v] - 1);
                        int w = std::clamp(pv - 1, first[u], last[u]);
                        int d = std::min(std::abs(z - pu), std::abs(w - pv + 1));
                        double dc = static_cast<double>(min_meet_delta_cost(*ref_st, u, v)) * inv_B;
                        live_sc = ev - (0.9 + shadow_cost * 0.5) * std::max(dc, -0.00065) -
                                  1.2e-06 * std::abs(pu - pv) - 0.00065 * d / (d + 9.0);
                    }
                    // This scratch matrix is free after the initial assignment.
                    lap_mat[u * MAX_LAP + v] = -live_sc;
                    buf[cnt] = {live_sc, v};
                    if (warm) utils[cnt] = ev - lam_wspt * static_cast<double>(pair_regret(u, v)) * inv_B;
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
            if (warm) {
                std::nth_element(utils, utils + cnt / 2, utils + cnt);
                double med_u = utils[cnt / 2];
                row_med_util[u] = med_u;
            }

            std::nth_element(evs, evs + cnt / 2, evs + cnt);
            double med_e = evs[cnt / 2];
            int top_q = std::max(cnt / 2, cnt - 1 - std::min(3, (cnt - 1) / 8));
            std::nth_element(evs + cnt / 2, evs + top_q, evs + cnt);
            row_med_e[u] = med_e;
            row_top_e[u] = evs[top_q];

            int k = std::min(cnt, KCAND);
            std::partial_sort(buf, buf + k, buf + cnt,
                              [](const CandItem& a, const CandItem& b) { return a.live_sc > b.live_sc; });
            for (int t = 0; t < k; ++t) cand_out[u][t] = buf[t].v;
            cand_out_sz[u] = k;

            for (int i = 0; i < cnt; ++i) {
                int v = buf[i].v;
                in_pool_buf[v][in_cnt[v]++] = {-buf[i].live_sc, u};
            }
        }

        for (int v = 1; v <= N; ++v) {
            int cnt = in_cnt[v];
            int k = std::min(cnt, KCAND);
            if (cnt > k) std::partial_sort(in_pool_buf[v], in_pool_buf[v] + k, in_pool_buf[v] + cnt);
            else std::sort(in_pool_buf[v], in_pool_buf[v] + cnt);
            cand_in_sz[v] = k;
            in_peak[v] = 0.0;
            int take = std::min(k, 4);
            for (int i = 0; i < take; ++i) in_peak[v] += e_val(alpha, in_pool_buf[v][i].second, v);
            if (take) in_peak[v] /= take;
            for (int i = 0; i < k; ++i) cand_in[v][i] = in_pool_buf[v][i].second;
        }
        // Alternate row and column scaling on the union of the two top lists.
        // With centered edge weight w, kernel mass is exp(w/scale). Every
        // sweep rescales incident masses towards one common target. Clipping
        // bounds the potentials on sparse graphs without a perfect matching.
        double scale = 9e-05;
        int arc_count = 0;
        auto add_flow = [&](int u, int v) {
            double z = (-lap_mat[u * MAX_LAP + v] - 0.5 * (row_top_e[u] + in_peak[v])) / scale;
            pool_edges[arc_count++] = {u, v, std::exp(std::clamp(z, -50., 50.))};
        };
        for (int i = 1; i <= N; ++i) {
            for (int q = 0; q < cand_out_sz[i]; ++q) add_flow(i, cand_out[i][q]);
            for (int q = 0; q < cand_in_sz[i]; ++q) {
                int u = cand_in[i][q];
                if (std::find(cand_out[u], cand_out[u] + cand_out_sz[u], i) != cand_out[u] + cand_out_sz[u])
                    continue;
                add_flow(u, i);
            }
        }
        const double lim = std::exp(std::min(45., 0.0016 / scale));
        const double width = std::exp(1.0);
        double out[MAXN]{}, in[MAXN]{}, sum[MAXN];
        for (int i = 1; i <= N; ++i) out[i] = in[i] = 1.;
        for (int step = 0; step < 8; ++step) {
            std::fill_n(sum, MAXN, 0.);
            for (int e = 0; e < arc_count; ++e) {
                auto& arc = pool_edges[e];
                sum[arc.u] += arc.mass * in[arc.v];
            }
            for (int i = 1; i <= N; ++i) out[i] = sum[i] > 0 ? std::clamp(width / sum[i], 1. / lim, lim) : 1.;
            std::fill_n(sum, MAXN, 0.);
            for (int e = 0; e < arc_count; ++e) {
                auto& arc = pool_edges[e];
                sum[arc.v] += arc.mass * out[arc.u];
            }
            for (int i = 1; i <= N; ++i) in[i] = sum[i] > 0 ? std::clamp(width / sum[i], 1. / lim, lim) : 1.;
        }
        for (int i = 1; i <= N; ++i) {
            price_in[i] = 0.5 * in_peak[i] - scale * std::log(in[i]);
            price_out[i] = 0.5 * row_top_e[i] - scale * std::log(out[i]);
        }
        // Reorder each list by the live score minus the opportunity price
        // at the opposite end. A price at the fixed end cancels out.
        for (int i = 1; i <= N; ++i) {
            for (int t = 0; t < 2; ++t) {
                auto key = [&](int x) {
                    return t ? lap_mat[i * MAX_LAP + x] + 0.95 * price_in[x]
                             : lap_mat[x * MAX_LAP + i] + 0.95 * price_out[x];
                };
                int *list = t ? cand_out[i] : cand_in[i], n = t ? cand_out_sz[i] : cand_in_sz[i];
                for (int j = 1; j < n; ++j) {
                    int x = list[j], k = j;
                    while (k > 0 && key(x) < key(list[k - 1])) {
                        list[k] = list[k - 1];
                        --k;
                    }
                    list[k] = x;
                }
            }
        }
        for (int i = 1; i <= N; ++i) {
            cand_in_sz[i] = std::min(cand_in_sz[i], 16);
            cand_out_sz[i] = std::min(cand_out_sz[i], 16);
        }
        for (int x = 1; x <= N; ++x)
            for (int y = 1; y <= N; ++y) quote_edge(x, y, alpha);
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

        // Update the sum of pairwise ordering regret over the remaining nodes.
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
                        // Mode 3 & Mode 5 (LAP-guided + 1-step lookahead + exact incremental regret)
                        double edge_val = 0.0;
                        if (neighbor > 0) {
                            edge_val =
                                backward ? (e_val(alpha_est, u, neighbor)) : (e_val(alpha_est, neighbor, u));
                        }
                        if (mode == 5 && has_global_lap) {
                            if (u == lap_pref) edge_val += 0.0030;
                            if (neighbor > 0) {
                                double rloss =
                                    backward ? (lap_mat[u * MAX_LAP + neighbor] - lap_u[u] - lap_v[neighbor])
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
        for (int e = scan_out_beg[u], lim = scan_out_beg[u + 1]; e < lim; ++e) {
            if (st.pos[red_out_csr[e]] <= b) return false;
        }
        return true;
    }

    FAST_TARGET inline bool can_move_left_to(const State& st, int u, int b) const {
        if (b < l[u] || b > r[u]) return false;
        for (int e = scan_in_beg[u], lim = scan_in_beg[u + 1]; e < lim; ++e) {
            if (st.pos[red_in_csr[e]] >= b) return false;
        }
        return true;
    }

    FAST_TARGET inline bool can_swap_slots(const State& st, int a, int b) const {
        // Assumes 1 <= a < b <= N and b - a >= 2
        int u = st.pi[a], v = st.pi[b];
        return can_move_right_to(st, u, b) && can_move_left_to(st, v, a);
    }

    FAST_TARGET inline void delta_shift_right(const State& st, int a, int L, int b, int64_t& dC, int64_t& dG,
                                              int64_t& dE, int* dh = nullptr) const {
        const int64_t oa = st.prefO32[a - 1], pa = st.prefP32[a - 1];
        int64_t ol = st.prefO32[a + L - 1] - oa, pl = st.prefP32[a + L - 1] - pa;
        dC = pl * (st.prefO32[b] - oa) - ol * (st.prefP32[b] - pa);
        int prev = st.pi[a - 1], uL = st.pi[a], uR = st.pi[a + L - 1];
        int mL = st.pi[a + L], mR = st.pi[b], nxt = st.pi[b + 1];
        uint64_t mix =
            (edge(prev, mL) + edge(mR, uL) + edge(uR, nxt)) - (edge(prev, uL) + edge(uR, mL) + edge(mR, nxt));
        dE = static_cast<int16_t>(mix);
        dG = gain_change(mix);
        if (dh) *dh = change_heat(mix);
    }

    FAST_TARGET inline void delta_shift_left(const State& st, int a, int L, int b, int64_t& dC, int64_t& dG,
                                             int64_t& dE) const {
        int64_t OA = range_O(st, a, a + L - 1), PA = range_P(st, a, a + L - 1);
        int64_t OM = range_O(st, b, a - 1), PM = range_P(st, b, a - 1);
        dC = OA * PM - PA * OM;
        int prev = st.pi[b - 1], mL = st.pi[b], mR = st.pi[a - 1];
        int uL = st.pi[a], uR = st.pi[a + L - 1], nxt = st.pi[a + L];
        uint64_t mix =
            (edge(prev, uL) + edge(uR, mL) + edge(mR, nxt)) - (edge(prev, mL) + edge(mR, uL) + edge(uR, nxt));
        dE = static_cast<int16_t>(mix);
        dG = gain_change(mix);
    }

    FAST_TARGET inline void delta_pair_swap(const State& st, int a, int b, int64_t& dC, int64_t& dG, int64_t& dE,
                                            int* dh = nullptr) const {
        // Assumes a + 2 <= b
        int u = st.pi[a], v = st.pi[b];
        int64_t OM = range_O(st, a + 1, b - 1), PM = range_P(st, a + 1, b - 1);
        dC = (O[v] - O[u]) * PM + OM * (pin[u] - pin[v]) + (O[v] * pin[u] - O[u] * pin[v]);
        int pa = st.pi[a - 1], na = st.pi[a + 1], pb = st.pi[b - 1], nb = st.pi[b + 1];
        uint64_t mix = (edge(pa, v) + edge(v, na) + edge(pb, u) + edge(u, nb)) -
                       (edge(pa, u) + edge(u, na) + edge(pb, v) + edge(v, nb));
        dE = static_cast<int16_t>(mix);
        dG = gain_change(mix);
        if (dh) *dh = change_heat(mix);
    }

    FAST_TARGET inline void apply_adj_swap(State& st, int k) {
        int u = st.pi[k], v = st.pi[k + 1];
        int prev = st.pi[k - 1], nxt = st.pi[k + 2];
        int64_t dC = O[v] * pin[u] - O[u] * pin[v];
        int64_t dG = (getS(prev, v) + getS(v, u) + getS(u, nxt)) - (getS(prev, u) + getS(u, v) + getS(v, nxt));
        int64_t dE = (getR(prev, v) + getR(v, u) + getR(u, nxt)) - (getR(prev, u) + getR(u, v) + getR(v, nxt));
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

    FAST_TARGET inline void apply_right_shift(State& st, int a, int L, int b, int64_t dCost, int64_t dG,
                                              int64_t dE) {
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

    FAST_TARGET inline void apply_left_shift(State& st, int a, int L, int b, int64_t dCost, int64_t dG,
                                             int64_t dE) {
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

    FAST_TARGET inline void apply_pair_swap(State& st, int a, int b, int64_t dCost, int64_t dG, int64_t dE) {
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
                pl.dG +=
                    (getS(L_nb, z) + getS(z, w) + getS(w, R_nb)) - (getS(L_nb, w) + getS(w, z) + getS(z, R_nb));
                pl.dE +=
                    (getR(L_nb, z) + getR(z, w) + getR(w, R_nb)) - (getR(L_nb, w) + getR(w, z) + getR(z, R_nb));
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
                pl.dG +=
                    (getS(L_nb, w) + getS(w, z) + getS(z, R_nb)) - (getS(L_nb, z) + getS(z, w) + getS(w, R_nb));
                pl.dE +=
                    (getR(L_nb, w) + getR(w, z) + getR(z, R_nb)) - (getR(L_nb, z) + getR(z, w) + getR(w, R_nb));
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
    // Precedence and window checks for equal-length block swaps
    // =========================================================================
    FAST_TARGET inline bool can_equal_block_swap(const State& st, int a, int b, int L) const {
        if (L < 1 || a < 1 || a + L > b || b + L - 1 > N) return false;
        int endB = b + L - 1;
        for (int t = 0; t < L; ++t) {
            int x = st.pi[a + t];
            int y = st.pi[b + t];
            if (b + t > r[x] || a + t < l[y]) return false;
            for (int e = scan_out_beg[x], lim = scan_out_beg[x + 1]; e < lim; ++e) {
                int pv = st.pos[red_out_csr[e]];
                if (pv >= a + L && pv <= endB) return false;
            }
            for (int e = scan_in_beg[y], lim = scan_in_beg[y + 1]; e < lim; ++e) {
                int pw = st.pos[red_in_csr[e]];
                if (pw >= a && pw <= b - 1) return false;
            }
        }
        return true;
    }

    FAST_TARGET inline void delta_equal_block_swap(const State& st, int a, int b, int L, int64_t& dC, int64_t& dG,
                                                   int64_t& dE, int* dh = nullptr) const {
        int64_t OA = range_O(st, a, a + L - 1), PA = range_P(st, a, a + L - 1);
        int64_t OM = range_O(st, a + L, b - 1), PM = range_P(st, a + L, b - 1);
        int64_t OB = range_O(st, b, b + L - 1), PB = range_P(st, b, b + L - 1);
        dC = (OB * PA - OA * PB) + (OB - OA) * PM + OM * (PA - PB);

        int pL = st.pi[a - 1], a1 = st.pi[a], aR = st.pi[a + L - 1];
        int b1 = st.pi[b], bR = st.pi[b + L - 1], nR = st.pi[b + L];
        if (b == a + L) {
            uint64_t mix =
                (edge(pL, b1) + edge(bR, a1) + edge(aR, nR)) - (edge(pL, a1) + edge(aR, b1) + edge(bR, nR));
            dE = static_cast<int16_t>(mix);
            dG = gain_change(mix);
            if (dh) *dh = change_heat(mix);
        } else {
            int m1 = st.pi[a + L], mR = st.pi[b - 1];
            uint64_t mix = (edge(pL, b1) + edge(bR, m1) + edge(mR, a1) + edge(aR, nR)) -
                           (edge(pL, a1) + edge(aR, m1) + edge(mR, b1) + edge(bR, nR));
            dE = static_cast<int16_t>(mix);
            dG = gain_change(mix);
            if (dh) *dh = change_heat(mix);
        }
    }

    FAST_TARGET inline void apply_equal_block_swap(State& st, int a, int b, int L, int64_t dCost, int64_t dG,
                                                   int64_t dE) {
        int32_t dO32 = (st.prefO32[b + L - 1] - st.prefO32[b - 1]) - (st.prefO32[a + L - 1] - st.prefO32[a - 1]);
        int32_t dP32 = (st.prefP32[b + L - 1] - st.prefP32[b - 1]) - (st.prefP32[a + L - 1] - st.prefP32[a - 1]);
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

    // Exchange two blocks and rotate one of them next to the target arc.
    // Move the block at s to t and replace it with the block at e.
    // The intervening short strip shifts by k. Only the two blocks can
    // change order relative to other agents. All their incident arcs
    // are checked at their final positions, even if the simple swap fails.
    inline bool offset_ok(const State& st, int e, int s, int t, int k) const {
        auto mapped = [&](int p) {
            if (p >= e && p < e + k) return p + s - e;
            if (p >= s && p < s + k) return p + t - s;
            if (p >= t && p < e) return p + k;
            if (p >= e + k && p < t + k) return p - k;
            return p;
        };
        for (int a : {s, e}) {
            int dest = a == s ? t : s;
            for (int i = 0; i < k; ++i) {
                int x = st.pi[a + i], q = dest + i;
                if (q < l[x] || q > r[x]) return false;
                if (a > dest) {
                    for (int j = scan_in_beg[x]; j < scan_in_beg[x + 1]; ++j)
                        if (mapped(st.pos[red_in_csr[j]]) >= q) return false;
                } else {
                    for (int j = scan_out_beg[x]; j < scan_out_beg[x + 1]; ++j)
                        if (mapped(st.pos[red_out_csr[j]]) <= q) return false;
                }
            }
        }
        return true;
    }

    template <class EdgeFn>
    inline void offset_delta(const State& st, int e, int s, int t, int k, int64_t& dc, int64_t& dg, int64_t& dr,
                             const EdgeFn& emit, int* dh = nullptr) const {
        int a = std::min(s, e), b = std::max(s, e);
        int64_t op = range_O(st, a, a + k - 1), ip = range_P(st, a, a + k - 1);
        int64_t oq = range_O(st, b, b + k - 1), iq = range_P(st, b, b + k - 1);
        dc = (oq * ip - op * iq) + (oq - op) * range_P(st, a + k, b - 1) + range_O(st, a + k, b - 1) * (ip - iq);
        int i = t < e ? t : e + k, j = t < e ? e - 1 : t + k - 1;
        dc += (t < e ? 1 : -1) *
              (range_O(st, s, s + k - 1) * range_P(st, i, j) - range_P(st, s, s + k - 1) * range_O(st, i, j));
        int u = st.pi[e], v = st.pi[e + k - 1], x = st.pi[s], y = st.pi[s + k - 1];
        uint64_t mix = 0;
        auto plus = [&](int w, int z) {
            mix += edge(w, z);
            emit(w, z);
        };
        plus(st.pi[s - 1], u);
        plus(v, st.pi[s + k]);
        mix -= edge(st.pi[s - 1], x) + edge(y, st.pi[s + k]) + edge(st.pi[e - 1], u) + edge(v, st.pi[e + k]);
        if (t < e) {
            plus(st.pi[t - 1], x);
            plus(y, st.pi[t]);
            plus(st.pi[e - 1], st.pi[e + k]);
            mix -= edge(st.pi[t - 1], st.pi[t]);
        } else {
            plus(st.pi[e - 1], st.pi[e + k]);
            plus(st.pi[t + k - 1], x);
            plus(y, st.pi[t + k]);
            mix -= edge(st.pi[t + k - 1], st.pi[t + k]);
        }
        dr = static_cast<int16_t>(mix);
        dg = gain_change(mix);
        if (dh) *dh = change_heat(mix);
    }

    inline void apply_offset(State& st, int e, int s, int t, int k, int sign, int64_t dc, int64_t dg, int64_t dr) {
        // Apply the signed total once. The swap and the local slide form
        // one atomic move, so only their combined order needs to be legal.
        auto slide_block = [&](int from, int to) {
            if (from > to) apply_left_shift(st, from, k, to, 0, 0, 0);
            else apply_right_shift(st, from, k, to + k - 1, 0, 0, 0);
        };
        if (sign < 0) slide_block(t, e);
        apply_equal_block_swap(st, std::min(e, s), std::max(e, s), k, sign * dc, sign * dg, sign * dr);
        if (sign > 0) slide_block(e, t);
    }

    inline double edge_good_thr(int u, double eta = 0.24) const {
        return row_med_e[u] + eta * std::max(0.0, row_top_e[u] - row_med_e[u]) + 1e-9;
    }

    // =========================================================================
    // Merge two subsequences in a band. A unit can be one agent or a short chain.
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
            // Natural good-chain preserving coloring: switch ONLY at weak edges (never chop long good chains)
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
            // Group related nodes by the candidate conflicts between them.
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
            // Split at the median Smith ratio with a small random perturbation.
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
            // Group short chains whose preferred destinations occur in the same relative order.
            int bL[MAXN], bR[MAXN];
            int nb = 0;
            for (int k = 1; k <= N;) {
                if (l[st.pi[k]] == r[st.pi[k]]) {
                    ++k;
                    continue;
                }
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
                for (int p = bL[b]; p <= bR[b]; ++p)
                    if (lockA[p]) {
                        hitA = true;
                        break;
                    }
                if (hitA) continue;
                int best_pv = N + 5;
                if (!use_in_dir) {
                    int u = st.pi[bR[b]];
                    int lim = std::min(4, cand_out_sz[u]);
                    for (int ci = 0; ci < lim; ++ci) {
                        int pv = st.pos[cand_out[u][ci]];
                        if ((pv < bL[b] || pv > bR[b] + 1) && col[pv] == 0 && pv > last_pv + 2 && pv < best_pv)
                            best_pv = pv;
                    }
                } else {
                    int w = st.pi[bL[b]];
                    int lim = std::min(4, cand_in_sz[w]);
                    for (int ci = 0; ci < lim; ++ci) {
                        int px = st.pos[cand_in[w][ci]];
                        if ((px < bL[b] - 1 || px > bR[b]) && col[px] == 0 && px > last_pv + 2 && px < best_pv)
                            best_pv = px;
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
                        if (col[p] == 1) {
                            clash = true;
                            break;
                        }
                    }
                    if (!clash) {
                        for (int p = bL[b]; p <= bR[b]; ++p) col[p] = 1;
                        ++picked;
                    }
                }
            }
        } else if (color_mode == 7) {
            // Sort chains by the ratio of total output tokens to total input price.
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
                while (q < N && (q - k + 1) < 7 && l[st.pi[q]] < r[st.pi[q]] &&
                       l[st.pi[q + 1]] < r[st.pi[q + 1]] &&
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
                    c_col[b] = (b > 0 && (rng.next_u32() & 3) != 0) ? (c_col[b - 1] ^ 1)
                                                                    : static_cast<int>(rng.next_u32() & 1);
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

        // Pre-clip monotone reachable band [j_lo_band[i], j_hi_band[i]] (DAG + [l, r] window pruning)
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
                                double c1 =
                                    sc1 + w_alpha * getS(v_cur, v_nxt) - w_beta * getR(v_cur, v_nxt) - c_pen;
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
                        // Bisect the marginal price near the budget boundary.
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

        double ref_obj = std::max(exact_log_obj(pA.G_m, pA.E_m, pA.cost), exact_log_obj(pB.G_m, pB.E_m, pB.cost));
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
                if (curL.empty()) {
                    dead = true;
                    break;
                }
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
                        nxtL[slot_idx] = {static_cast<int16_t>(ni),
                                          static_cast<int16_t>(nj),
                                          static_cast<int16_t>(u),
                                          pidx,
                                          nW,
                                          nsc};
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
                            if (nd.last_u > 0)
                                sc += backward ? e_val(alpha, u, nd.last_u) : e_val(alpha, nd.last_u, u);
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
                            if (nd.last_u > 0)
                                sc += backward ? e_val(alpha, v, nd.last_u) : e_val(alpha, nd.last_u, v);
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
    // Reorder up to 13 chains on the whole route or inside a window.
    // Reorders up to 13 intact good chains across [L_span, R_span] (up to ALL 500 nodes)
    // =========================================================================
    NOINL bool optimize_macro_chains_dp(State& st, int L_span, int R_span, int targetK, int cut_mode,
                                        bool pure_min_cost) {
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
            // Use candidate arcs to select chains for the subset DP.
            for (int starts = 0; starts < 3 && n_cuts < need_cuts - 1; ++starts) {
                int p0 = rng.randint(L_span, R_span - 1);
                double w0 = e_val(alpha, st.pi[p0], st.pi[p0 + 1]);
                for (int tr = 0; tr < 3; ++tr) {
                    int cp = rng.randint(L_span, R_span - 1);
                    double wc = e_val(alpha, st.pi[cp], st.pi[cp + 1]);
                    if (wc < w0) {
                        w0 = wc;
                        p0 = cp;
                    }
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
                    double pair_inv =
                        static_cast<double>(std::max<int64_t>(0, O[u] * pin[v] - O[v] * pin[u])) * inv_B;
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
                        if (std::abs(cuts[j] - p) < min_gap) {
                            clash = true;
                            break;
                        }
                    }
                    if (!clash) {
                        has_cut[p] = true;
                        cuts[n_cuts++] = p;
                    }
                }
                for (int i = 0; i < n_cands && n_cuts < need_cuts; ++i) {
                    int p = cut_cands[i].second;
                    if (!has_cut[p]) {
                        has_cut[p] = true;
                        cuts[n_cuts++] = p;
                    }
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
                double sc = -gamma * static_cast<double>(scost) + w_alpha * getS(fl, chead[i]) -
                            w_beta * getR(fl, chead[i]);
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
                    if ((pred_blk[nxt] & mask) == pred_blk[nxt] && blk_lo[nxt] <= p_start &&
                        p_start <= blk_hi[nxt]) {
                        cand_base |= (1U << nxt);
                    }
                }
                if (!cand_base) continue;

                bool is_final_step =
                    ((mask | (cand_base & -cand_base)) == FULL - 1U) && (__builtin_popcount(mask) == K - 1);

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
                    double obj =
                        exact_log_obj(st.G_m - old_bnd_G + new_bnd_G, st.E_m - old_bnd_E + new_bnd_E, total_cost);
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
                        optimize_macro_chains_dp(st, L, L + K - 1, K, 0, true);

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
                    if (dC < best_dC) {
                        best_dC = dC;
                        best_b = b;
                    }
                }
                for (int b = a - 1; b >= l[u]; --b) {
                    if (!can_move_left_to(st, u, b) || st.tight_R.test(b)) break;
                    int64_t dC = O[u] * range_P(st, b, a - 1) - pin[u] * range_O(st, b, a - 1);
                    if (dC < best_dC) {
                        best_dC = dC;
                        best_b = b;
                    }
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

        struct Cfg {
            int mode;
            bool bwd;
            double beta;
            double noise;
        };
        const Cfg base_cfgs[] = {
            {0, false, 0.0, 0.0},  {0, true, 0.0, 0.0},  {4, false, 0.0, 0.0},  {4, true, 0.0, 0.0},
            {2, false, 0.0, 0.0},  {1, false, 0.0, 0.0}, {3, false, 0.15, 0.0}, {3, true, 0.15, 0.0},
            {3, false, 0.80, 0.0}, {3, true, 0.80, 0.0}, {3, false, 2.50, 0.0}, {3, false, 0.03, 0.0},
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
            tight_budget_regime =
                (min_cost_seen > B || var_min / var_B > 0.82 ||
                 static_cast<double>(B - min_cost_seen) <
                     0.04 * static_cast<double>(std::max<int64_t>(1, max_cost_seen - min_cost_seen)));
        }

        // Global WSPT-Fusion-Aware Seed FIRST, then Pure-Dual Hungarian Round SECOND (keeps lap_u/lap_v 100% pure)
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
                double lam_regA = tight_budget_regime ? 1.25 : (ultra_loose0 ? 0.38 : 0.42);
                double lam_fuseA = tight_budget_regime ? 0.52 : (ultra_loose0 ? 0.18 : 0.22);
                double lam_spanA = tight_budget_regime ? 0.28 : (ultra_loose0 ? 0.0 : 0.09);
                double beta_prA = tight_budget_regime ? 1.10 : 0.18;
                State patchedA, altA;
                bool hasAltA = false;
                if (run_global_lap_and_patch(best_feas.valid ? best_feas.G_m : best_G_est, lam_regA, lam_fuseA,
                                             lam_spanA, beta_prA, refA, patchedA, &altA, &hasAltA)) {
                    ingest_lap_seed(patchedA);
                    if (hasAltA) {
                        pool.push_back(altA);
                        if (altA.valid) archive_elite(altA);
                    }
                }
            }

            // Round B: Orthogonal WSPT-rank-gap + live-span Hungarian duals (stays pure 0.0 on ultra-loose ATSP Cost/B < 0.45)
            const State* refB = best_feas.valid ? &best_feas : (has_min_st ? &min_cost_st : nullptr);
            int64_t refB_c = (refB != nullptr) ? refB->cost : min_cost_seen;
            bool ultra_looseB = (!tight_budget_regime && static_cast<double>(refB_c) * inv_B < 0.45);
            double lam_regB = tight_budget_regime ? 0.85 : (ultra_looseB ? 0.18 : 0.22);
            double lam_fuseB = tight_budget_regime ? 0.26 : (ultra_looseB ? 0.0 : 0.09);
            double lam_spanB = tight_budget_regime ? 0.16 : (ultra_looseB ? 0.0 : 0.05);
            double beta_prB = tight_budget_regime ? 0.90 : 0.12;
            State patchedB, altB;
            bool hasAltB = false;
            if (run_global_lap_and_patch(best_feas.valid ? best_feas.G_m : best_G_est, lam_regB, lam_fuseB,
                                         lam_spanB, beta_prB, ultra_looseB ? nullptr : refB, patchedB, &altB,
                                         &hasAltB)) {
                ingest_lap_seed(patchedB);
                if (hasAltB) {
                    pool.push_back(altB);
                    if (altB.valid) archive_elite(altB);
                }
            }

            // Build LAP-guided b_crit seeds using exact pure Hungarian duals & optimal successors
            const Cfg lap_cfgs[] = {
                {5, false, 0.15, 0.0}, {5, true, 0.15, 0.0},     {5, false, 0.75, 0.0},   {5, true, 0.75, 0.0},
                {5, false, 2.20, 0.0}, {5, false, 0.25, 0.0005}, {5, true, 0.25, 0.0005}, {3, false, 0.40, 0.0006},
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
    // Calibrate the initial temperature from the edge distribution and sampled losses.
    // =========================================================================
    NOINL double calibrate_melt_temperature(const State& st) {
        double alpha = safe_inv_QG(st.G_m);
        double lam_wspt = tight_budget_regime ? 0.65 : 0.15;

        // 1. Estimate the gap from the median edge and adjust for the effective branching factor.
        std::vector<double> gaps;
        gaps.reserve(N);
        for (int u = 1; u <= N; ++u) {
            if (cand_out_sz[u] == 0) continue;
            int v0 = cand_out[u][0];
            double best_u = e_val(alpha, u, v0) - lam_wspt * static_cast<double>(pair_regret(u, v0)) * inv_B;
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

        // 2. Estimate the loss distribution for the proposed moves.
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
                int64_t dG =
                    (getS(prev, v) + getS(v, u) + getS(u, nxt)) - (getS(prev, u) + getS(u, v) + getS(v, nxt));
                int64_t dE =
                    (getR(prev, v) + getR(v, u) + getR(u, nxt)) - (getR(prev, u) + getR(u, v) + getR(v, nxt));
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

    // Grow a directed reversal from either end. In the forward orientation
    // j increases and in the reflected orientation j decreases in path order.
    template <class Visit> inline void flip_scan(const State& st, int a, int dir, int cap, Visit visit) const {
        int64_t dc = 0, dg = 0, dr = 0, so = 0, sp = 0;
        int low = 0, high = std::min(cap - 1, dir > 0 ? N - a : a - 1);
        for (int i = 0; i <= high; ++i) {
            int b = a + i * dir, v = st.pi[b];
            low = std::max(low, i + dir * ((dir > 0 ? l[v] : r[v]) - a));
            high = std::min(high, i + dir * ((dir > 0 ? r[v] : l[v]) - a));
            if (low > high || i > high) break;
            if (dir > 0) {
                for (int e = scan_in_beg[v]; e < scan_in_beg[v + 1]; ++e)
                    if (st.pos[red_in_csr[e]] >= a) return;
            } else {
                for (int e = scan_out_beg[v]; e < scan_out_beg[v + 1]; ++e)
                    if (st.pos[red_out_csr[e]] <= a) return;
            }
            dc += dir * (O[v] * sp - pin[v] * so);
            so += O[v];
            sp += pin[v];
            if (i == 0) continue;
            int p = st.pi[b - dir];
            dg += dir * (getS(v, p) - getS(p, v));
            dr += dir * (getR(v, p) - getR(p, v));
            if (i < low) continue;
            int x = std::min(a, b), y = std::max(a, b), u = st.pi[x], w = st.pi[y], prev = st.pi[x - 1],
                next = st.pi[y + 1];
            visit(x, y, dc, dg + getS(prev, w) + getS(u, next) - getS(prev, u) - getS(w, next),
                  dr + getR(prev, w) + getR(u, next) - getR(prev, u) - getR(w, next));
        }
    }
    inline void flip_apply(State& st, int a, int b, int64_t dc, int64_t dg, int64_t dr) {
        std::reverse(st.pi + a, st.pi + b + 1);
        sync_span(st, a, b);
        st.G_m += dg;
        st.E_m += dr;
        st.cost += dc;
        st.valid = st.cost <= B;
    }

    // =========================================================================
    // Simulated annealing with candidate arcs and variable-depth moves
    // =========================================================================
    // Smoothed correction to the estimated recovery from replacing a link.
    // It affects search priorities only. Scores use the unmodified matrices.
    float link_credit[MAXN * MAXN]{};
    // Carry the final temperature of the long pass into the cold pass.
    double relay_temp = 0.0;
    // Bounded estimate of the extra marginal cost when capacity runs out.
    // It is updated in batches and carried into the next cooling stage.
    double shadow_cost = 0;
    // Sample arcs along the live trajectory. A frequency comes from one
    // completed sampling window. Keep it fixed throughout the next path.
    unsigned visits[MAXN * MAXN]{};
    // Align two routes by a longest common subsequence of individual agents.
    // A mobile agent occurs once in each parent. Tie the two gaps containing it
    // together, so selecting whole components cannot duplicate or omit anybody.
    // Intersecting spans are allowed. Validate every assembled route from scratch.
    NOINL bool merge_gaps(const State& a, const State& b, State& child, double price, bool reverse) const {
        int tails[MAXN], place[MAXN], pred[MAXN], n = 0;
        const State& x = reverse ? b : a;
        const State& y = reverse ? a : b;
        for (int p = 1; p <= N; ++p) {
            int z = y.pos[x.pi[p]];
            int w = int(std::lower_bound(tails + 1, tails + 1 + n, z) - tails);
            pred[p] = w == 1 ? 0 : place[w - 1];
            tails[w] = z;
            place[w] = p;
            n += w > n;
        }
        if (n == N) return false;
        int u[MAXN]{}, v[MAXN]{}, parent[MAXN], group[MAXN];
        u[n + 1] = v[n + 1] = N + 1;
        for (int w = n, t = place[n]; w; --w, t = pred[t]) {
            int node = x.pi[t];
            u[w] = a.pos[node];
            v[w] = b.pos[node];
        }
        for (int i = 0; i <= n; ++i) {
            parent[i] = i;
            for (int p = u[i] + 1; p < u[i + 1]; ++p) group[a.pi[p]] = i;
        }
        auto find = [&](int t) {
            while (parent[t] != t) {
                parent[t] = parent[parent[t]];
                t = parent[t];
            }
            return t;
        };
        for (int i = 0; i <= n; ++i)
            for (int t = v[i] + 1; t < v[i + 1]; ++t) {
                int p = find(i), q = find(group[b.pi[t]]);
                if (p != q) parent[p] = q;
            }
        struct Gain {
            int64_t dc = 0, dg = 0, de = 0, carry = 0;
            double merit = 0;
        };
        Gain gain[MAXN];
        int which[MAXN], touched[MAXN], count = 0;
        bool active[MAXN]{};
        for (int i = 0; i <= n; ++i) {
            int j = which[i] = find(i);
            if (u[i] + 1 == u[i + 1] && v[i] + 1 == v[i + 1]) continue;
            auto& d = gain[j];
            if (!active[j]) {
                active[j] = true;
                touched[count++] = j;
            }
            // For a component, price its difference from a, including the
            // cross term with all earlier gaps in that same component.
            int64_t out = 0, in = 0;
            auto add = [&](const State& route, int l0, int r0, int sign) {
                for (int t = l0 + 1; t <= r0; ++t) {
                    int prev = route.pi[t - 1], cur = route.pi[t];
                    d.dg += sign * getS(prev, cur);
                    d.de += sign * getR(prev, cur);
                    if (t == r0) break;
                    d.dc += sign * pin[cur] * (route.prefO32[t - 1] - route.prefO32[l0]);
                    out += sign * O[cur];
                    in += sign * pin[cur];
                }
            };
            add(a, u[i], u[i + 1], -1);
            add(b, v[i], v[i + 1], 1);
            d.dc += (a.prefO32[u[i]] + d.carry) * in + out * (a.prefP32[N] - a.prefP32[u[i + 1] - 1]);
            d.carry += out;
        }
        double alpha = safe_inv_QG(a.G_m), best = exact_log_obj(a.G_m, a.E_m, a.cost);
        bool found = false, take[MAXN]{};
        int order[MAXN], size = 0;
        for (int t = 0; t < count; ++t) {
            int j = touched[t];
            auto& d = gain[j];
            d.merit = alpha * d.dg - 2.e-6 * d.de - price * d.dc;
            if (d.merit <= 1.e-13) continue;
            int p = size++;
            while (p && gain[order[p - 1]].merit < d.merit) {
                order[p] = order[p - 1];
                --p;
            }
            order[p] = j;
            take[j] = true;
        }
        if (!size) return false;
        auto evaluate = [&]() {
            State test;
            int p = 0;
            for (int i = 0; i <= n; ++i) {
                bool pick = take[which[i]];
                const int* w = pick ? v : u;
                const auto& src = pick ? b : a;
                for (int t = w[i] + 1; t < w[i + 1]; ++t) test.pi[++p] = src.pi[t];
                if (i < n) test.pi[++p] = a.pi[u[i + 1]];
            }
            if (p != N) return false;
            eval_full(test);
            if (!test.valid || !check_dag_pos_only(test)) return false;
            double obj = exact_log_obj(test.G_m, test.E_m, test.cost);
            if (obj <= best + 1.e-13) return false;
            best = obj;
            child = test;
            found = true;
            return true;
        };
        if (!evaluate() && size > 1) {
            std::fill_n(take, n + 1, false);
            for (int i = 0; i < std::min(size, 12); ++i) {
                int j = order[i];
                take[j] = true;
                if (!evaluate()) take[j] = false;
            }
        }
        return found;
    }

    // A layer is the set of visited agents. Shared prefixes may end in
    // several different agents. Keep one best history per (set, last).
    // The XOR indexes a bucket only. Check all 512 bits before a join.
    static constexpr int mix_cap = 2048;
    int16_t back_mix[MAXN][mix_cap];
    NOINL bool mix_archive(const State& root, const int16_t** path, int count,
                           State& child, double quote, double until) {
        uint64_t h[mix_cap]{}, label[MAXN]{};
        XorShift64 random(982231451);
        for (int u = 1; u <= N; ++u) label[u] = random.next_u64();
        Bit512 done[mix_cap];
        double alpha = safe_inv_QG(root.G_m);
        double score[mix_cap]{}, next[mix_cap];
        int heads[2 * mix_cap], chain[mix_cap], group[mix_cap], links[mix_cap], win[mix_cap];
        int produced[mix_cap]{};
        path[0] = root.pi;
        for (int p = 1; p <= N; ++p) {
            if (!(p & 15) && timer.elapsed() >= until) return false;
            std::memset(heads, -1, sizeof(heads));
            for (int a = 0; a < count; ++a) {
                int key = int(h[a] & (2 * mix_cap - 1));
                int g = heads[key];
                for (; g >= 0; g = chain[g]) {
                    if (h[g] != h[a]) continue;
                    int q = 0;
                    while (q < 8 && done[g].w[q] == done[a].w[q]) ++q;
                    if (q == 8) break;
                }
                if (g < 0) {
                    g = a;
                    links[a] = -1;
                    chain[a] = heads[key];
                    heads[key] = a;
                }
                group[a] = g;
                // chain[g] links bucket roots. Other chain entries link
                // distinct endpoints for that group. Stop at the root.
                int j = links[g];
                while (j >= 0 && path[win[j]][p - 1] != path[a][p - 1])
                    j = j == g ? -1 : chain[j];
                if (j < 0) {
                    if (a == g) {
                        links[a] = a;
                    } else {
                        chain[a] = links[g];
                        links[g] = a;
                    }
                    win[a] = a;
                } else if (score[a] > score[win[j]]) win[j] = a;
            }
            for (int a = 0; a < count; ++a) {
                int g = group[a], u = path[a][p], from = 0;
                double high = -1.e90;
                for (int j = links[g];; j = chain[j]) {
                    int z = win[j];
                    double value = score[z] + e_val(alpha, path[z][p - 1], u);
                    if (value > high) {
                        high = value;
                        from = z;
                    }
                    if (j == g) break;
                }
                // Equal visited sets have equal output token counts,
                // independent of the order used to reach them.
                back_mix[p][a] = int16_t(from);
                next[a] = high - quote * produced[a] * pin[u];
                produced[a] += O32[u];
                done[a].set(u);
                h[a] ^= label[u];
            }
            std::memcpy(score, next, count * sizeof(double));
        }
        int at = 0;
        for (int a = 1; a < count; ++a) if (score[a] > score[at]) at = a;
        for (int p = N; p; --p) {
            child.pi[p] = path[at][p];
            at = back_mix[p][at];
        }
        eval_full(child);
        return child.valid && exact_log_obj(child.G_m, child.E_m, child.cost)
               > exact_log_obj(root.G_m, root.E_m, root.cost) + 1.e-13;
    }

    // Reserve separate space for improvements and intermediate routes.
    // Use a private generator to draw a uniform sample of the entire pass.
    static constexpr int keep_best = 256;
    static constexpr int keep_live = mix_cap - 1 - keep_best;
    int16_t snapshots[mix_cap][MAXN];
    int rec_count = 0, live_size = 0, observed = 0;
    bool recording = false;
    XorShift64 sample_rng{42590419};
    NOINL void capture_route(const State& s, bool improvement) {
        int index;
        if (improvement) {
            index = rec_count++ % keep_best;
        } else {
            int j = observed < keep_live ? observed : sample_rng.randint(0, observed);
            ++observed;
            if (j >= keep_live) return;
            live_size = std::max(live_size, j + 1);
            index = keep_best + j;
        }
        std::memcpy(snapshots[index], s.pi, (N + 2) * sizeof(int16_t));
    }

    NOINL void finish_mix() {
        if (!best_feas.valid || rec_count + live_size < 2) return;
        const int16_t* route[mix_cap];
        int n = 1;
        for (int j = 0; j < std::min(rec_count, keep_best); ++j) route[n++] = snapshots[j];
        for (int j = 0; j < live_size; ++j) route[n++] = snapshots[j + keep_best];
        double until = HARD_DEADLINE_SEC - .012;
        for (int j = 0; j < 3 && timer.elapsed() < until; ++j) {
            State t;
            double price = j ? (j == 1 ? 1.12 : 1.55) * inv_B : inv_B;
            if (mix_archive(best_feas, route, n, t, price, until)) update_global_best(t);
            if (t.cost <= B) break;
        }
    }


    HOT_NOINL void run_sa(State& st, double end_sec, double t_start, double t_end, bool allow_oscillation) {
        if (N <= 1) return;

        double inv_QG = safe_inv_QG(st.G_m);
        // Compare reciprocity with the advantage over a typical neighbor.
        // Near-symmetric instances can preserve many good links in a flip.
        double divergence = 0, range = 0;
        for (int u = 1; u <= N; ++u)
            for (int i = 0; i < std::min(5, cand_out_sz[u]); ++i) {
                int v = cand_out[u][i];
                double e = e_val(inv_QG, u, v);
                divergence += std::abs(e - e_val(inv_QG, v, u));
                range += std::max(0., e - row_med_e[u]);
            }
        double lam_pen = tight_budget_regime ? 3.5 : 12.0;
        int64_t max_over_B = std::max<int64_t>(1, B / 125); // Max 0.8% controlled ridge excursion

        auto calc_pen = [&](int64_t c) -> double {
            return (c <= B) ? 0.0 : (lam_pen * static_cast<double>(c - B) * inv_B);
        };

        double t0 = timer.elapsed();
        double span = std::max(1e-4, end_sec - t0);
        double temp = t_start;
        double ratio_t = t_end / std::max(1e-12, t_start);
        // Count accepted worsening moves per eligible proposal. Ignore neutral ties.
        int down = 0;
        double multiplier = 1.0, target = 0.085;

        int feas_evals = 0, tot_evals = 0;
        double heat_unit = 0.;
        int short_n = 0;
        double last_refresh_t = t0;
        uint64_t iter = 0;

        auto fast_delta_obj = [&](int64_t dG, int64_t dE, int64_t dC) -> double {
            double d_ln = 0.0;
            {
                double x = static_cast<double>(dG) * inv_QG;
                if (x > -0.02 && x < 0.02) d_ln = x * (1.0 - 0.5 * x);
                else if (1.0 + x > 1e-12) d_ln = std::log(1.0 + x);
                else return -1e30;
            }
            return d_ln - static_cast<double>(dC) * (1. + shadow_cost) * inv_B -
                   0.000002 * static_cast<double>(dE);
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
            bool yes = (dF >= 0.0) || (dF > temp * log_u_tbl[(log_u_idx++) & 65535]);
            down += yes && dF < -1e-12;
            return yes;
        };

        // Compare each edge with the quality of its nearby alternatives.
        auto raw_score = [&](int u, int v) {
            return e_val(inv_QG, u, v) - 0.115 * (row_top_e[u] + in_peak[v]) - 0.75 * (price_out[u] + price_in[v]);
        };
        auto utility = [&](int u, int v) {
            return double(static_cast<int64_t>(edge(u, v)) >> 44) * (1.0 / 2097152.0);
        };
        auto pick_weak_cut = [&]() -> int {
            int c1 = rng.randint(1, N - 1);
            if ((rng.next_u32() & 7) == 0) return c1;
            double we = utility(st.pi[c1], st.pi[c1 + 1]);
            for (int tr = 0; tr < 5; ++tr) {
                int ck = rng.randint(1, N - 1);
                double ek = utility(st.pi[ck], st.pi[ck + 1]);
                if (ek < we) {
                    we = ek;
                    c1 = ck;
                }
            }
            return c1;
        };

        while (true) {
            if (tot_evals >= 1024) {
                // A small amount of headroom lets the next proposal trade
                // token cost for gain. Slack quickly resets this multiplier.
                double deviation = st.cost * inv_B - 0.9992;
                shadow_cost = std::clamp(shadow_cost + 0.12 * std::clamp(deviation * 600., -1., 1.), 0., 3.0);

                if (allow_oscillation) {
                    double rf = static_cast<double>(feas_evals) / static_cast<double>(tot_evals);
                    if (rf < 0.40) lam_pen = std::min(300.0, lam_pen * 1.35);
                    else if (rf > 0.85) lam_pen = std::max(1.2, lam_pen * 0.85);
                    if (feas_evals == 0 && best_feas.valid) {
                        st = best_feas;
                        inv_QG = safe_inv_QG(st.G_m);
                    }
                }
                if (span > 1.0) {
                    // Smooth the feedback and limit deviations from the instance calibration.
                    double ratio = (tot_evals * target + 2.0) / (down + 2.0);
                    multiplier = std::clamp(multiplier * std::pow(ratio, 0.095), 0.165, 2.1);
                }
                down = 0;
                tot_evals = 0;
                feas_evals = 0;
            }
            // Sample every 384 proposals without changing the clock,
            // cooling, heat or feedback cadence.
            if ((++iter & 127) == 0 && recording && span > 1. && iter % 384 == 0)
                capture_route(st, false);
            if ((iter & 255) == 0) {
                double now = timer.elapsed();
                if (now >= end_sec || now >= HARD_DEADLINE_SEC) break;
                double prog = (now - t0) / span;
                temp = t_start * std::pow(ratio_t, prog);
                if (span > 1.0) {
                    // Decrease the target acceptance rate geometrically.
                    target = 0.11 * std::pow(0.05, prog);
                    temp *= multiplier;
                    if (prog >= .18) recording = true;
                    relay_temp = temp;
                    heat_unit = (prog > 0.1 && prog < 0.96) ? temp * (0.4) / 24. : 0.;
                    if ((iter & 1023) == 0) {
                        const int16_t* pi = st.pi;
                        ++short_n;
                        for (int p = 1; p < N; ++p) ++visits[(pi[p] << 9) | pi[p + 1]];
                    }
                }
                if (prog > 0.85) allow_oscillation = false;

                if (!allow_oscillation && st.cost > B && best_feas.valid) {
                    st = best_feas;
                    inv_QG = safe_inv_QG(st.G_m);
                }

                if (span > 1. && (iter & 2047) == 0 && prog >= 0.26 && best_feas.valid) {

                    State child;
                    if (merge_gaps(best_feas, st, child, inv_B * (1. + shadow_cost), bool((iter / 2048) & 1))) {

                        update_global_best(child);
                    }
                }
                // Refresh positions and the marginal value of gain together.
                if (now - last_refresh_t >= 0.25 && now + 0.045 < end_sec) {
                    const State* ref_p = (!st.valid && best_feas.valid) ? &best_feas : &st;
                    // Quantise the completed sampling interval in one pass. Keep the
                    // signed repair quote separate when candidate prices are refreshed.
                    if (span > 1. && short_n > 0) {
                        double r = 24. / short_n;
                        for (int u = 1; u <= N; ++u)
                            for (int v = 1; v <= N; ++v) {
                                auto& count = visits[(u << 9) | v];
                                int level = int(r * count + .5);
                                set_heat(u, v, level);
                                count = 0;
                            }
                        short_n = 0;
                    }
                    refresh_candidates(ref_p->G_m, ref_p);
                    last_refresh_t = now;
                }
            }

            if (divergence < 0.7 * range && (rng.next_u32() & 127) < 45U) {
                int c = rng.randint(1, N - 1);
                int a = 0, b = 0;
                int64_t dc = 0, dg = 0, dr = 0;
                double best = -1e30;
                auto visit = [&](int x, int y, int64_t cost, int64_t gain, int64_t risk) {
                    double v = eval_net_dF(gain, risk, cost);
                    if (v > best) {
                        a = x;
                        b = y;
                        dc = cost;
                        dg = gain;
                        dr = risk;
                        best = v;
                    }
                };
                flip_scan(st, c, 1, 14, visit);
                if (a && metro_accept(best, st.cost + dc)) {
                    flip_apply(st, a, b, dc, dg, dr);
                    inv_QG = safe_inv_QG(st.G_m);
                    if (st.valid) update_global_best(st);
                }
                continue;
            }

            uint32_t rdraw = rng.next_u32() & 127;
            if (rdraw < 6) {
                // Op 0 (6/128). Adjacent swap.
                int k = rng.randint(1, N - 1);
                int u = st.pi[k], v = st.pi[k + 1];
                if (desc[u].test(v) || k + 1 > r[u] || k < l[v]) continue;
                int64_t dC = O[v] * pin[u] - O[u] * pin[v];
                int prev = st.pi[k - 1], nxt = st.pi[k + 2];
                int64_t dG =
                    (getS(prev, v) + getS(v, u) + getS(u, nxt)) - (getS(prev, u) + getS(u, v) + getS(v, nxt));
                int64_t dE =
                    (getR(prev, v) + getR(v, u) + getR(u, nxt)) - (getR(prev, u) + getR(u, v) + getR(v, nxt));
                double dF = eval_net_dF(dG, dE, dC);
                if (metro_accept(dF, st.cost + dC)) {
                    apply_adj_swap(st, k);
                    inv_QG = safe_inv_QG(st.G_m);
                    if (st.valid) update_global_best(st);
                }
            } else if (rdraw < 23) {
                // Op 1 (17/128). Sample up to five incoming or outgoing candidates.
                // Try both a relocation across tight positions and a direct swap.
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
                    if (use_out) {
                        x = u_left;
                        y = cand_out[u_left][idx];
                    } else {
                        x = cand_in[w_right][idx];
                        y = w_right;
                    }

                    int px = st.pos[x], py = st.pos[y];
                    if (py == px + 1) continue;

                    auto try_reloc = [&](int fp, int tp) {
                        RelocPlan pl = eval_relocate_one(st, fp, tp);
                        if (pl.ok) {
                            double dF = eval_net_dF(pl.dG, pl.dE, pl.dC);
                            if (dF > best_dF) {
                                best_dF = dF;
                                best_kind = 1;
                                best_pl = pl;
                                best_dC = pl.dC;
                            }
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
                                    best_dF = dF;
                                    best_kind = 2;
                                    best_sa = sa;
                                    best_sb = sb;
                                    best_dC = dC;
                                    best_dG = dG;
                                    best_dE = dE;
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
            } else if (rdraw < 112) {
                // Op 2 (89/128). Repair a weak arc with a path of legal moves.
                // Positive len rotates [a,b] left by len. Negative len swaps two
                // disjoint blocks of length -len starting at a and b. With t set,
                // the block from b also slides from a to t, leaving the middle fixed.
                // The temporary prefix is applied in place. A rejected proposal
                // is rolled back in reverse order. Only one Metropolis test is made.
                struct Rotation {
                    int a, len, b;
                    int64_t g, e, c;
                    int t = 0, dh = 0;
                };
                constexpr int depth_limit = 19;
                Rotation path[depth_limit], last_step{};
                // Net change of the frequency sum for the current prefix.
                // Each candidate is compared with the original starting state.
                int prior_heat = 0;
                double prev_val = 0;
                int performed = 0, take = 0;
                int64_t gc = 0, ec = 0, cc = 0, initial_cost = st.cost, final_cost = st.cost;
                double high = -1e30;
                // Only intermediate repairs may cross the current terminal
                // ceiling. A rejected path always restores the entire prefix.
                const int64_t allowed = B + (allow_oscillation ? max_over_B : 0);
                const int64_t interim = allowed + max_over_B;
                // Remember the second weakest seam by its endpoints. Reuse
                // it only while these agents remain consecutive, aging it each step.
                int sx = 0, sy = 0;
                double spare = 1.0;
                int c = pick_weak_cut();
                bool plan = ((rng.next_u32() & 255) < 85U);
                // The inverse rotation has length b-a+1-len. A block swap
                // is its own inverse. All three integer deltas simply change sign.
                auto perform = [&](const Rotation& t, int sign) {
                    if (t.t) apply_offset(st, t.a, t.b, t.t, -t.len, sign, t.c, t.g, t.e);
                    else if (t.len == -1 && t.b > t.a + 1)
                        apply_pair_swap(st, t.a, t.b, sign * t.c, sign * t.g, sign * t.e);
                    else if (t.len < 0)
                        apply_equal_block_swap(st, t.a, t.b, -t.len, sign * t.c, sign * t.g, sign * t.e);
                    else
                        apply_right_shift(st, t.a, sign < 0 ? t.b + 1 - t.a - t.len : t.len, t.b, sign * t.c,
                                          sign * t.g, sign * t.e);
                };
                for (int depth = 0; depth < depth_limit; ++depth) {
                    Rotation step{};
                    // Continuation ranking may anticipate the repair of a weak link.
                    // Terminal ranking uses no such credit. Its temporary frequency
                    // bonus never enters the incumbent score.
                    double best_dF = -1e30, best_key = -1e30;
                    const bool predict = plan && depth + 1 < depth_limit;
                    // Save the best actual termination independently of the step
                    // selected for continuation. The two may be different moves.
                    // Compare all terminal prefixes to the original order
                    // under one fixed marginal price and budget penalty. The ranking bonus estimates
                    // how much one bad new arc could recover on the following move.
                    auto consider = [&](int a, int len, int b) __attribute__((always_inline)) {
                        int64_t dC;
                        // Keep the new edge words for both the exact delta and repair ranking.
                        // An adjacent equal swap is a rotation. Otherwise four cuts are needed.
                        uint64_t fa, fb, fc, fd = 0, sum;
                        if (len > 0 || a - len == b) {
                            int p = a - 1, q = p + std::abs(len), end = len > 0 ? b : b - len - 1;
                            int64_t o = st.prefO32[p], w = st.prefP32[p];
                            dC = (st.prefP32[q] - w) * (st.prefO32[end] - o) -
                                 (st.prefO32[q] - o) * (st.prefP32[end] - w);
                            int u = st.pi[p], v = st.pi[q], z = st.pi[end];
                            int x = st.pi[a], y = st.pi[q + 1], h = st.pi[end + 1];
                            fa = edge(u, y);
                            fb = edge(v, h);
                            fc = edge(z, x);
                            sum = fa + fb + fc - edge(u, x) - edge(v, y) - edge(z, h);
                        } else {
                            int p = a - 1, q = p - len, r = b - 1, t = r - len;
                            int64_t oa = st.prefO32[q] - st.prefO32[p], pa = st.prefP32[q] - st.prefP32[p];
                            int64_t ob = st.prefO32[t] - st.prefO32[r], pb = st.prefP32[t] - st.prefP32[r];
                            int64_t om = st.prefO32[r] - st.prefO32[q], pm = st.prefP32[r] - st.prefP32[q];
                            dC = ob * pa - oa * pb + (ob - oa) * pm + om * (pa - pb);
                            int u = st.pi[p], v = st.pi[q], w = st.pi[r], z = st.pi[t];
                            int x = st.pi[a], y = st.pi[q + 1], h = st.pi[b], l0 = st.pi[t + 1];
                            fa = edge(u, h);
                            fb = edge(v, l0);
                            fc = edge(w, x);
                            fd = edge(z, y);
                            sum = fa + fb + fc + fd - edge(u, x) - edge(v, y) - edge(w, h) - edge(z, l0);
                        }
                        int64_t dG = gain_change(sum), dE = int16_t(sum);
                        int delta_heat = change_heat(sum);
                        if (depth) {
                            const Rotation& prev = path[depth - 1];
                            if (!(gc + dG || ec + dE || cc + dC) || !(prev.g + dG || prev.e + dE || prev.c + dC))
                                return;
                        }
                        int64_t nc = st.cost + dC;
                        if (nc > interim || (!predict && nc > allowed)) return;
                        double dF = fast_delta_obj(gc + dG, ec + dE, cc + dC) +
                                    (prior_heat + delta_heat) * heat_unit -
                                    (calc_pen(nc) - calc_pen(initial_cost));
                        if (dF > high && nc <= allowed) {
                            high = dF;
                            take = depth + 1;
                            final_cost = nc;
                            last_step = {a, len, b, dG, dE, dC, 0, delta_heat};
                        }
                        if (nc > B) dF = std::min(-1e-12, dF + (1. - 0.15) * calc_pen(nc));
                        double key = dF;
                        if (predict && dF < 0 && dF > -0.005) {
                            // The next step can pursue one new link immediately
                            // and keep a second link in reserve at lower weight.
                            int x = int(int64_t(fa) >> 44), y = int(int64_t(fb) >> 44);
                            int z = int(int64_t(fc) >> 44), w = int(int64_t(fd) >> 44);
                            // The two smallest signed quotes are either both pair minima or the
                            // two quotes of one pair. Clamp at zero before applying the weights.
                            int ab = std::min(x, y), cd = std::min(z, w);
                            int d1 = std::min(0, std::min(ab, cd));
                            int d2 =
                                std::min(0, std::min(std::max(ab, cd), std::min(std::max(x, y), std::max(z, w))));
                            double debt = d1 / 2097152., debt2 = d2 / 2097152.;
                            key -= debt * 0.8 + debt2 * 0.24;
                        }
                        if (dF >= 0) key += 10;
                        if (key > best_key) {
                            best_key = key;
                            best_dF = dF;
                            step = {a, len, b, dG, dE, dC, 0, delta_heat};
                        }
                    };
                    // Choosing e farther from t grows a strip shifted by k.
                    // Test just its new endpoint before checking the two blocks.
                    auto offset_try = [&](int s, int t, int k, int dir) {
                        if (s < 1 || t < 1 || std::max(s, t) + k > N + 1 || std::abs(t - s) <= k) return;
                        int x = st.pi[s];
                        if (t < l[x] || t > r[x]) return;
                        for (int d = 1; d <= 8; ++d) {
                            int e = t + d * dir;
                            if (e < 1 || e + k > N + 1 || std::abs(e - s) <= k) break;
                            int m = dir > 0 ? e - 1 : e + k;
                            if (dir > 0 ? m + k > r[st.pi[m]] : m - k < l[st.pi[m]]) break;
                            if (!offset_ok(st, e, s, t, k)) continue;
                            int64_t dC, dG, dE;
                            int delta_heat = 0;
                            // Limit the longer offset proposal to one credited link.
                            double debt = 0;
                            offset_delta(
                                st, e, s, t, k, dC, dG, dE,
                                [&](int u, int v) {
                                    if (predict && u && v) debt = std::min(debt, utility(u, v));
                                },
                                &delta_heat);
                            int64_t nc = st.cost + dC;
                            if (nc > interim || (!predict && nc > allowed)) continue;
                            double dF = fast_delta_obj(gc + dG, ec + dE, cc + dC) +
                                        (prior_heat + delta_heat) * heat_unit -
                                        (calc_pen(nc) - calc_pen(initial_cost));
                            if (dF > high && nc <= allowed) {
                                high = dF;
                                take = depth + 1;
                                final_cost = nc;
                                last_step = {e, -k, s, dG, dE, dC, t, delta_heat};
                            }
                            if (nc > B) dF = std::min(-1e-12, dF + (1. - 0.15) * calc_pen(nc));
                            double key = dF + (dF >= 0 ? 10.0 : -0.8 * debt);
                            if (key > best_key) {
                                best_key = key;
                                best_dF = dF;
                                step = {e, -k, s, dG, dE, dC, t, delta_heat};
                            }
                        }
                    };
                    int u_left = st.pi[c], w_right = st.pi[c + 1];
                    bool use_out = (cand_out_sz[u_left] > 0) && (cand_in_sz[w_right] == 0 || (rng.next_u32() & 1));
                    if (!use_out && cand_in_sz[w_right] == 0) break;
                    int csz2 = use_out ? cand_out_sz[u_left] : cand_in_sz[w_right];
                    // Candidate ranks in the two directions occupy separate halves.
                    static_assert(KCAND <= 32);
                    uint64_t tried = 0;
                    for (int tr = 0; tr < (depth ? 10 : 2); ++tr) {
                        if (!depth && (tr >= csz2 || step.len)) break;
                        if (depth && tr) {
                            if (cand_out_sz[u_left] && cand_in_sz[w_right]) use_out = !use_out;
                            csz2 = use_out ? cand_out_sz[u_left] : cand_in_sz[w_right];
                        }
                        if (depth) csz2 = std::min(csz2, 10);
                        double rd = rng.next_double();
                        int idx = std::min(csz2 - 1, static_cast<int>(rd * rd * csz2));
                        if (!depth && (rng.next_u32() & 255) < 240U) {
                            // The target link also removes a second seam at
                            // the other endpoint. Inspect the current order
                            // before picking which legal moves to enumerate.
                            auto rank = [&](int z) {
                                int cu = use_out ? c : st.pos[cand_in[w_right][z]];
                                int pv = use_out ? st.pos[cand_out[u_left][z]] : c + 1;
                                if (pv == cu + 1 || (pv > cu && l[st.pi[pv]] > cu + 1 && r[st.pi[cu]] < pv - 1))
                                    return -1e6;
                                int x = st.pi[cu], y = st.pi[pv], a = st.pi[pv - 1], b = st.pi[cu + 1];
                                double score = -0.6 * (use_out ? utility(a, y) : utility(x, b)) - 4e-05 * z;
                                if ((tried >> (z + 32 * int(use_out))) & 1) return -1e6;

                                return score;
                            };
                            double top = rank(idx);
                            for (int i = 1; i < 2; ++i) {
                                int z = std::min(csz2 - 1, int(rng.next_double() * rng.next_double() * csz2));
                                if (z == idx) continue;
                                double value = rank(z);
                                if (value > top) {
                                    idx = z;
                                    top = value;
                                }
                            }
                        }
                        uint64_t bit = 1ull << (idx + 32 * int(use_out));
                        if (tried & bit) {
                            if (!depth || best_key > -.00020) continue;
                            // A repeated draw can instead inspect the first
                            // as-yet untested rank on this side of the seam.
                            uint32_t mask = uint32_t(~(tried >> (32 * int(use_out)))) & ((1U << csz2) - 1);
                            if (!mask) continue;
                            idx = __builtin_ctz(mask);
                            bit = 1ULL << (idx + 32 * int(use_out));
                        }
                        tried |= bit;
                        int cu = use_out ? c : st.pos[cand_in[w_right][idx]];
                        int pv = use_out ? st.pos[cand_out[u_left][idx]] : (c + 1);
                        if (pv == cu + 1) continue;
                        __builtin_prefetch(&edge(st.pi[cu], st.pi[pv]), 0, 1);
                        __builtin_prefetch(&edge(st.pi[pv - 1], st.pi[cu + 1]), 0, 1);
                        // A forward join requires either v immediately after u
                        // or u immediately before v. Both are impossible here.
                        if (pv > cu && l[st.pi[pv]] > cu + 1 && r[st.pi[cu]] < pv - 1) continue;
                        {
                            int lo = std::min(cu + 1, pv), hi = std::max(cu + 1, pv);
                            int lim = std::min(hi - lo - int(pv <= cu), 4);
                            // Each side grows from its cut. A dependency fully
                            // inside one block moves with it. Postpone a length
                            // if the next endpoint must first be absorbed.
                            int right = 1, left = 1;
                            for (int k = 1; k <= lim && (left <= lim || right <= lim); ++k) {
                                if (right <= lim) {
                                    int a = lo + k - 1, b = hi + k - 1;
                                    if (b > N || b > r[st.pi[a]] || a < l[st.pi[b]]) right = lim + 1;
                                    else {
                                        int y = st.pi[b], x = st.pi[a];
                                        for (int e = scan_in_beg[y]; e < scan_in_beg[y + 1]; ++e) {
                                            int z = st.pos[red_in_csr[e]];
                                            if (unsigned(z - lo) < unsigned(hi - lo)) {
                                                right = lim + 1;
                                                break;
                                            }
                                        }
                                        for (int e = scan_out_beg[x]; e < scan_out_beg[x + 1]; ++e) {
                                            int z = st.pos[red_out_csr[e]];
                                            if (z < hi) right = std::max(right, z - lo + 1);
                                        }
                                        if (k >= right) consider(lo, -k, hi);
                                    }
                                }
                                if (left <= lim) {
                                    int a = lo - k, b = hi - k;
                                    if (a < 1 || b > r[st.pi[a]] || a < l[st.pi[b]]) left = lim + 1;
                                    else {
                                        int y = st.pi[b], x = st.pi[a];
                                        for (int e = scan_out_beg[x]; e < scan_out_beg[x + 1]; ++e) {
                                            int z = st.pos[red_out_csr[e]];
                                            if (unsigned(z - lo) < unsigned(hi - lo)) {
                                                left = lim + 1;
                                                break;
                                            }
                                        }
                                        for (int e = scan_in_beg[y]; e < scan_in_beg[y + 1]; ++e) {
                                            int z = st.pos[red_in_csr[e]];
                                            if (z >= lo) left = std::max(left, hi - z);
                                        }
                                        if (k >= left) consider(a, -k, b);
                                    }
                                }
                            }
                        }

                        if (plan && !depth) {
                            int k = rng.randint(1, 3);
                            offset_try(pv, cu + 1, k, 1);
                            offset_try(cu + 1 - k, pv - k, k, -1);
                        }
                        if (pv > cu + 1) {
                            // Move the middle block right or left. Only scan the CSR edges of
                            // the short block as it grows, never those of the entire middle.
                            int gap = pv - 1 - cu;
                            int right = (l[st.pi[pv]] <= cu + 1) ? std::min(N - pv + 1, 36) : 0;
                            int left = (r[st.pi[cu]] >= pv - 1) ? std::min(cu, 36) : 0;
                            if (right && st.tight_R.next_one(cu + 1, pv - 1) < pv) right = 0;
                            if (left && st.tight_L.next_one(cu + 1, pv - 1) < pv) left = 0;
                            if (!(right | left)) continue;
                            for (int p = cu + 1; p < pv; ++p) {
                                int x = st.pi[p];
                                right = std::min(right, r[x] - p);
                                left = std::min(left, p - l[x]);
                            }
                            for (int b = pv; b < pv + right; ++b) {
                                int x = st.pi[b];
                                if (l[x] > b - gap) break;
                                bool blocked = false;
                                for (int e = scan_in_beg[x]; e < scan_in_beg[x + 1]; ++e) {
                                    int p = st.pos[red_in_csr[e]];
                                    if (unsigned(p - cu - 1) < unsigned(gap)) {
                                        blocked = true;
                                        break;
                                    }
                                }
                                if (blocked) break;
                                consider(cu + 1, gap, b);
                            }
                            for (int a = cu; a > cu - left; --a) {
                                int x = st.pi[a];
                                if (r[x] < a + gap) break;
                                bool blocked = false;
                                for (int e = scan_out_beg[x]; e < scan_out_beg[x + 1]; ++e) {
                                    int p = st.pos[red_out_csr[e]];
                                    if (unsigned(p - cu - 1) < unsigned(gap)) {
                                        blocked = true;
                                        break;
                                    }
                                }
                                if (blocked) break;
                                consider(a, cu - a + 1, pv - 1);
                            }
                        } else {
                            // Every split [pv..b][b+1..cu] gives the edge u->v after rotation.
                            // Track prefix deadlines and crossing successors as a lower bound
                            // on b, and suffix release slack as an upper bound on prefix length.
                            int lo = std::max(pv, pv + cu - r[st.pi[pv]]);
                            int hi = std::min(cu - 1, pv + cu - 1 - l[st.pi[cu]]);
                            hi = st.tight_R.next_one(pv, hi) - 1;
                            if (lo > hi || st.tight_L.next_one(hi + 1, cu) <= cu) continue;
                            // Each suffix minimum is between 0 and N.
                            int16_t slack[MAXN];
                            slack[cu + 1] = N;
                            for (int p = cu; p > lo; --p) {
                                slack[p] = static_cast<int16_t>(std::min<int>(slack[p + 1], p - l[st.pi[p]]));
                                if (slack[p] <= lo - pv) {
                                    lo = p;
                                    break;
                                }
                            }
                            for (int b = pv; b <= hi && lo <= hi; ++b) {
                                int x = st.pi[b];
                                lo = std::max(lo, b + cu - r[x]);
                                for (int e = scan_out_beg[x]; e < scan_out_beg[x + 1]; ++e) {
                                    int p = st.pos[red_out_csr[e]];
                                    if (p <= cu) lo = std::max(lo, p);
                                }
                                int len = b - pv + 1;
                                if (b >= lo && len <= slack[b + 1]) consider(pv, len, cu);
                            }
                        }
                    }
                    if (depth) {
                        int cap = 7;
                        int lo = std::max(c + 1 - cap, 1);
                        for (int b = c + 1; b <= std::min(N, c + cap) && lo <= c; ++b) {
                            int v = st.pi[b];
                            lo = std::max(lo, c + 1 + l[v] - b);
                            for (int j = scan_in_beg[v]; j < scan_in_beg[v + 1]; ++j) {
                                int p = st.pos[red_in_csr[j]];
                                if (p <= c) lo = std::max(lo, p + 1);
                            }
                            for (int a = c; a >= lo; --a) {
                                if (r[st.pi[a]] < a + b - c) {
                                    lo = a + 1;
                                    break;
                                }
                                consider(a, c + 1 - a, b);
                            }
                        }
                    }
                    // Compare the observed repair of the open link at c
                    // and the discounted value of the next possible repair
                    // with the prior for this specific directed link.
                    if (depth > 0) {
                        int u = st.pi[c], v = st.pi[c + 1];
                        double prior = std::max(0., -raw_score(u, v));
                        double achieved = std::clamp(
                            best_dF - prev_val + (best_dF < 0 ? 0.5 * (best_key - best_dF) : 0.), 0.0, 0.004);
                        double diff = (achieved - prior - link_credit[(u << 9) | v]) * 0.15;
                        link_credit[(u << 9) | v] += static_cast<float>(diff);
                        quote_edge(u, v, inv_QG);
                    }
                    prev_val = best_dF;
                    if (!step.len) break;
                    path[performed++] = step;
                    prior_heat += step.dh;
                    gc += step.g;
                    ec += step.e;
                    cc += step.c;
                    // Stop after a gain, a run of unproductive steps, or a
                    // temporary loss too large to justify another expansion.
                    bool extend = performed < depth_limit && performed - take < 5 && high < 0 &&
                                  best_dF > -0.003 && plan && best_key > high - 0.00068;
                    if (!extend) {
                        --performed;
                        break;
                    }
                    perform(step, 1);
                    int unused = 0;
                    double runner = 1.0;
                    double worst = 1e30;
                    int k = step.len;
                    for (int p : {step.t ? step.t - 1 : step.a - 1,
                                  step.t ? step.t - k - 1 : (k < 0 ? step.a - k - 1 : step.b - k),
                                  k < 0 ? step.b - 1 : step.b, k < 0 ? step.b - k - 1 : 0,
                                  step.t ? (step.t < step.a ? step.a - k - 1 : step.a - 1) : 0}) {
                        if (p < 1 || p >= N) continue;
                        double w = utility(st.pi[p], st.pi[p + 1]);
                        if (w < worst) {
                            runner = worst;
                            unused = c;
                            worst = w;
                            c = p;
                        } else if (w < runner) {
                            runner = w;
                            unused = p;
                        }
                    }
                    if (sx && st.pos[sx] + 1 == st.pos[sy]) {
                        double v = spare + 8e-05;
                        if (v < worst - 2e-05) {
                            runner = worst;
                            unused = c;
                            c = st.pos[sx];
                        } else if (v < runner) {
                            runner = v;
                            unused = st.pos[sx];
                        }
                    }
                    spare = runner;
                    sx = 0;
                    if (unused > 0 && unused < N && unused != c && runner < -0.0002) {
                        sx = st.pi[unused];
                        sy = st.pi[unused + 1];
                    }
                }
                // Charge nominal cuts along the selected prefix only. Count the saved
                // terminal move once, even if a different continuation was explored.
                // The correction affects acceptance and the negative-step count only.
                double mass = 0.;
                for (int i = 0; i < take; ++i) {
                    const auto& x = i + 1 == take ? last_step : path[i];
                    mass += x.t ? 5 : x.len < 0 && x.b > x.a - x.len ? 4 : 3;
                }
                mass *= .25;
                bool keep =
                    take && metro_accept(high < 0 ? high + temp * (0.56) * std::min(5., mass) : high, final_cost);
                // Restore the state just before the winning terminal move.
                // A rejected path rolls all the way back to its initial state.
                take = keep ? take - 1 : 0;
                while (performed > take) {
                    perform(path[--performed], -1);
                }
                if (keep) {
                    perform(last_step, 1);
                    inv_QG = safe_inv_QG(st.G_m);
                    if (st.valid) update_global_best(st);
                }
            } else if (rdraw < 115 && N >= 6) {
                // Op 3 (3/128). Try longer equal blocks while keeping the anchor fixed.
                int c1 = pick_weak_cut();
                int u = st.pi[c1], w = st.pi[c1 + 1];
                int best_a = 0, best_b = 0, best_L = 0;
                int64_t best_dC = 0, best_dG = 0, best_dE = 0;
                double best_dF = -1e30;
                auto try_blocks = [&](int x, int y, bool incoming) {
                    int lo = std::min(x, y), hi = std::max(x, y);
                    int lim = std::min(hi - lo - int(incoming ? y > x : y < x), 9);
                    lim = std::min(lim, incoming ? lo : N + 1 - hi);
                    for (int L = 2; L <= lim; ++L) {
                        int offset = incoming ? 1 - L : 0;
                        int a = lo + offset, b = hi + offset;
                        if (!can_equal_block_swap(st, a, b, L)) continue;
                        int64_t dC, dG, dE;
                        delta_equal_block_swap(st, a, b, L, dC, dG, dE);
                        double dF = eval_net_dF(dG, dE, dC);
                        if (dF > best_dF) {
                            best_dF = dF;
                            best_a = a;
                            best_b = b;
                            best_L = L;
                            best_dC = dC;
                            best_dG = dG;
                            best_dE = dE;
                        }
                    }
                };
                if (cand_out_sz[u])
                    try_blocks(c1 + 1, st.pos[cand_out[u][rng.randint(0, std::min(6, cand_out_sz[u]) - 1)]],
                               false);
                if (cand_in_sz[w])
                    try_blocks(c1, st.pos[cand_in[w][rng.randint(0, std::min(6, cand_in_sz[w]) - 1)]], true);
                if (best_L != 0 && metro_accept(best_dF, st.cost + best_dC)) {
                    apply_equal_block_swap(st, best_a, best_b, best_L, best_dC, best_dG, best_dE);
                    inv_QG = safe_inv_QG(st.G_m);
                    if (st.valid) update_global_best(st);
                }
            } else if (N >= 5) {
                // Op 4 (13/128). Try all short block pairs around a cut. Each new right
                // item further limits the left span via its release time and predecessors.
                int c = pick_weak_cut();
                int cap = (lock_ratio > 0.02 || comparable_ratio > 0.05) ? 12 : 5;
                int lo = std::max(c + 1 - cap, 1);
                int best_a = 0, best_b = 0;
                int64_t best_dC = 0, best_dG = 0, best_dE = 0;
                double best_dF = -1e30;
                for (int b = c + 1; b <= std::min(N, c + cap) && lo <= c; ++b) {
                    int v = st.pi[b];
                    lo = std::max(lo, c + 1 + l[v] - b);
                    for (int j = scan_in_beg[v]; j < scan_in_beg[v + 1]; ++j) {
                        int p = st.pos[red_in_csr[j]];
                        if (p <= c) lo = std::max(lo, p + 1);
                    }
                    for (int a = c; a >= lo; --a) {
                        if (r[st.pi[a]] < a + b - c) {
                            lo = a + 1;
                            break;
                        }
                        int64_t dC, dG, dE;
                        delta_shift_right(st, a, c + 1 - a, b, dC, dG, dE);
                        double dF = eval_net_dF(dG, dE, dC);
                        if (dF > best_dF) {
                            best_dF = dF;
                            best_a = a;
                            best_b = b;
                            best_dC = dC;
                            best_dG = dG;
                            best_dE = dE;
                        }
                    }
                }
                if (best_a && metro_accept(best_dF, st.cost + best_dC)) {
                    apply_right_shift(st, best_a, c + 1 - best_a, best_b, best_dC, best_dG, best_dE);
                    inv_QG = safe_inv_QG(st.G_m);
                    if (st.valid) update_global_best(st);
                }
            }
        }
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

    // Perturb the elite order by moving short blocks around weak links.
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
    // Local search and dynamic programming on the best feasible orders
    // =========================================================================
    NOINL void run_endgame_pass(State& fin, int, bool) {
        if (timer.elapsed() >= HARD_DEADLINE_SEC) return;

        // 1. Reorder chains globally and in local windows.
        run_macro_chain_burst(fin, N >= 300 ? 3 : 5, N >= 300 ? 8 : 16);

        // 2. Merge two subsequences using a banded dynamic program.
        run_two_chain_burst(fin, N >= 300 ? 28 : 16);

        // 3. Repeat the two chain passes while time permits.
        if (timer.elapsed() < HARD_DEADLINE_SEC) run_macro_chain_burst(fin, N >= 300 ? 2 : 4, 2);
        if (timer.elapsed() < HARD_DEADLINE_SEC) run_two_chain_burst(fin, N >= 300 ? 12 : 8);
        if (fin.valid) archive_elite(fin);

        // 4. Merge elite orders in both directions.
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

    // At most 10! leaves. Enumerate every prefix compatible with the
    // original constraints. Later additions to the cost are nonnegative.
    NOINL bool solve_small() const {
        int need[11]{}, eligible[11]{}, pi[11]{}, best[11]{};
        for (int e = 0; e < M_orig; ++e) need[orig_v[e]] |= 1 << orig_u[e];
        for (int i = 1; i <= N; ++i)
            for (int j = l_orig[i]; j <= r_orig[i]; ++j) eligible[j] |= 1 << i;
        double value = -1e100;
        auto visit = [&](auto&& self, int t, int used, int64_t out, int64_t cost, int64_t gain,
                         int64_t risk) -> void {
            if (cost > B) return;
            if (t > N) {
                double z = exact_log_obj(gain, risk, cost);
                if (z > value) {
                    value = z;
                    for (int i = 1; i <= N; ++i) best[i] = pi[i];
                }
                return;
            }
            int last = pi[t - 1];
            for (int mask = eligible[t] & ~used; mask; mask &= mask - 1) {
                int x = __builtin_ctz(mask);
                if (need[x] & ~used) continue;
                pi[t] = x;
                self(self, t + 1, used | (1 << x), out + O[x], cost + out * pin[x], gain + getS(last, x),
                     risk + getR(last, x));
            }
        };
        visit(visit, 1, 0, 0, C0, 0, 0);
        if (!best[1]) return false;
        for (int i = 1; i <= N; ++i) std::printf("%d%c", best[i], i == N ? '\n' : ' ');
        return true;
    }

    // A suspension during startup can expire the wall guard before a
    // feasible incumbent exists. Try four bounded precedence schedules
    // without spending time on score improvements. Only an independently
    // re-evaluated feasible permutation may replace the last state.
    NOINL void emergency_schedule(State& output) const {
        int release[MAXN], deadline[MAXN];
        for (int u = 1; u <= N; ++u) {
            release[u] = l_orig[u];
            deadline[u] = r_orig[u];
        }
        // Propagate only original arcs in the two topological directions.
        for (int i = 0; i < topo_sz; ++i) {
            int left = topo_order[i], right = topo_order[topo_sz - i - 1];
            for (int e = 0; e < M_orig; ++e) {
                int u = orig_u[e], v = orig_v[e];
                if (u == left) release[v] = std::max(release[v], release[u] + 1);
                if (v == right) deadline[u] = std::min(deadline[u], deadline[v] - 1);
            }
        }
        for (int mode = 0; mode < 4; ++mode) {
            bool backwards = mode & 1, earliest = mode >= 2;
            int deg[MAXN]{}, start[MAXN], due[MAXN], freq[MAXN]{};
            for (int e = 0; e < M_orig; ++e) ++deg[backwards ? orig_u[e] : orig_v[e]];
            for (int u = 1; u <= N; ++u) {
                start[u] = backwards ? N + 1 - deadline[u] : release[u];
                due[u] = backwards ? N + 1 - release[u] : deadline[u];
                if (start[u] > due[u] || start[u] < 1 || due[u] > N) return;
                ++freq[due[u]];
            }
            State candidate;
            for (int i = 1; i <= N; ++i) {
                int bound = N;
                if (!earliest) {
                    int count = 0;
                    for (int j = i; j <= N; ++j) {
                        count += freq[j];
                        if (count == j - i + 1) {
                            bound = j;
                            break;
                        }
                    }
                }
                int x = 0;
                for (int u = 1; u <= N; ++u)
                    if (!deg[u] && start[u] <= i && i <= due[u] && due[u] <= bound) {
                        if (!x) {
                            x = u;
                            continue;
                        }
                        int64_t diff = O[u] * pin[x] - O[x] * pin[u];
                        if (backwards) diff = -diff;
                        if ((earliest && due[u] != due[x]) ? due[u] < due[x]
                                                           : diff < 0 || (diff == 0 && due[u] < due[x]))
                            x = u;
                    }
                if (!x) break;
                candidate.pi[backwards ? N + 1 - i : i] = static_cast<int16_t>(x);
                --freq[due[x]];
                deg[x] = -1;
                for (int e = 0; e < M_orig; ++e) {
                    int u = orig_u[e], v = orig_v[e];
                    if (backwards ? x == v : x == u) --deg[backwards ? u : v];
                }
                if (i == N) {
                    eval_full(candidate);
                    if (candidate.valid) {
                        output = candidate;
                        return;
                    }
                }
            }
        }
    }

    // Exact Held-Karp over the currently open windows. A bit is reused only
    // after its agent's deadline. A Hall block therefore forgets its interior
    // at its right seam, retaining just the best path for each possible last
    // agent. This works also when arbitrary chains connect neighboring blocks.
    NOINL bool solve_pockets() {
        // Pass zero counts reachable sets and tails without computing any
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
        // With T = Q + target, maximize the exact tangent numerator
        // B*(500000*G - T*E) - 500000*T*(C - C0) over the relaxation.
        // The trace packs a 9-bit vertex and a 23-bit predecessor index.
        using Wide = __int128_t;
        struct Prefix {
            uint64_t mask;
            int produced, head;
        };
        struct Tail {
            Wide value;
            int previous, last;
        };
        constexpr int slots = 1 << 18;
        constexpr int max_sets = 110000, max_layer = 940000, max_trace = 8350000;
        std::vector<Prefix> src, dst;
        std::vector<Tail> tails, next;
        std::vector<int> lookup(slots);
        std::vector<uint32_t> trace;
        src.reserve(max_sets);
        dst.reserve(max_sets);
        int64_t target = 65000LL * (N - 1);

        std::vector<Wide> scaled((N + 1) * (N + 1));
        int64_t low = 0, high_gain = 100000LL * (N - 1);
        int count_trace = 1, widest = 1;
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
            }
            src.clear();
            tails.clear();
            trace.clear();
            src.push_back({0, 0, 0});
            tails.push_back({0, -1, 0});
            trace.push_back(0);
            int who[64]{};
            uint64_t taken = 0;
            for (int pos = 1; pos <= N; ++pos) {
                if (timer.elapsed() > (pass ? 2.25 : probe_end)) return false;
                int count_layer = 0;
                uint64_t fresh = 0, due = 0, need[64]{};
                for (int u = 1; u <= N; ++u) {
                    if (l[u] != pos) continue;
                    if (!~taken) return false;
                    int b = __builtin_ctzll(~taken);
                    who[b] = u;
                    fresh |= 1ULL << b;
                    taken |= 1ULL << b;
                }
                for (uint64_t m = taken; m; m &= m - 1) {
                    int b = __builtin_ctzll(m), u = who[b];
                    if (r[u] == pos) due |= 1ULL << b;
                    for (uint64_t h = taken; h; h &= h - 1) {
                        int z = __builtin_ctzll(h);
                        if (anc[u].test(who[z])) need[b] |= 1ULL << z;
                    }
                }
                taken &= ~due;
                dst.clear();
                next.clear();
                int epoch = (pass * MAXN + pos) * slots;
                int offset = int(trace.size() - tails.size());
                for (const auto& group : src) {
                    uint64_t mask = group.mask | fresh;
                    uint64_t must = mask & due;
                    if (must & (must - 1)) continue;
                    for (uint64_t m = must ? must : mask; m; m &= m - 1) {
                        int b = __builtin_ctzll(m);
                        if (mask & need[b]) continue;
                        int u = who[b];
                        uint64_t rem = mask ^ (1ULL << b);
                        int h = int((rem * 11400714819323198485ULL) >> 46);
                        while (lookup[h] >= epoch && dst[lookup[h] - epoch].mask != rem) h = (h + 1) & (slots - 1);
                        if (lookup[h] < epoch) {
                            if (int(dst.size()) >= max_sets) return false;
                            lookup[h] = epoch + int(dst.size());
                            dst.push_back({rem, group.produced + O32[u], -1});
                        }
                        if (!pass) {
                            if (++count_layer > max_layer || ++count_trace > max_trace) return false;
                            if (!(count_trace & 65535) && timer.elapsed() > probe_end) return false;
                            continue;
                        }
                        // The predecessor SET for (rem,u) is unique. Only its
                        // final agent varies. The token increment is common.
                        Wide high = 0;
                        int from = -1;
                        for (int k = group.head; k >= 0; k = tails[k].previous) {
                            int v = tails[k].last;
                            Wide z = tails[k].value + scaled[u * (N + 1) + v];
                            if (from < 0 || z > high) {
                                high = z;
                                from = k;
                            }
                        }
                        if (int(next.size()) >= max_layer || int(trace.size()) >= max_trace) return false;
                        high -= Wide(den) * 500000 * group.produced * pin[u];
                        Prefix& add = dst[lookup[h] - epoch];
                        next.push_back({high, add.head, u});
                        add.head = int(next.size()) - 1;
                        trace.push_back((uint32_t(offset + from) << 9) | uint32_t(u));
                    }
                }
                if (dst.empty()) return false;
                src.swap(dst);
                if (pass) tails.swap(next);
                else widest = std::max(widest, count_layer);
            }
            if (!pass) continue;
            int win = 0;
            for (int k = 1; k < int(tails.size()); ++k)
                if (tails[k].value > tails[win].value) win = k;
            State result;
            int t = int(trace.size() - tails.size()) + win;
            for (int pos = N; pos; --pos) {
                result.pi[pos] = int16_t(trace[t] & 511);
                t = int(trace[t] >> 9);
            }
            eval_full(result);
            if (!result.valid) return false;
            update_global_best(result);
            // Concavity makes the linearized optimum a certificate only
            // if its gain equals the tangent point and it meets the budget.
            if (result.G_m == target) {
                // The assignment proved above can be closer to the incumbent
                // than the floating-point record tolerance. Return it directly.
                best_feas = result;
                return true;
            }
            // The gain of a maximizing path cannot increase as the
            // tangent denominator grows. Bracket a fixed point to avoid
            // cycling between two different supporting lines.
            if (result.G_m > target) {
                low = target + 1;
                high_gain = std::min(high_gain, result.G_m);
            } else {
                high_gain = target - 1;
                low = std::max(low, result.G_m);
            }
            if (low > high_gain) break;
            target = result.G_m < low || result.G_m > high_gain ? (low + high_gain) / 2 : result.G_m;
        }
        return false;
    }

    NOINL void solve() {
        init_tables();
        read_input();

        if (N == 1) {
            std::printf("1\n");
            return;
        }

        if (N <= 10 && solve_small()) return;
        tighten_constraints();

        // Instant exit if all positions are uniquely fixed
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

        if (avg_adj_deg <= 54.0 && timer.elapsed() < 1.95 && solve_pockets()) {
            for (int i = 1; i <= N; ++i) std::printf("%d%c", best_feas.pi[i], i == N ? '\n' : ' ');
            return;
        }

        compute_sidney_ranks();
        auto pool = build_initial_pool();

        // Use the topological order as a starting point if the seed pool is empty.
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

        // For small orders above the exhaustive cutoff, alternate chain DP and annealing.
        if (N <= HK_MAXK && best_feas.valid) {
            State dp_st = best_feas;
            optimize_macro_chains_dp(dp_st, 1, N, N, 0, false);

            double tm = calibrate_melt_temperature(best_feas);
            run_sa(dp_st, std::min(1.80, HARD_DEADLINE_SEC), tm * 1.4, tm * 0.02, true);
            if (best_feas.valid) {
                State fin = best_feas;
                optimize_macro_chains_dp(fin, 1, N, N, 0, false);
            }
        } else {
            // Retain up to three seeds with distinct adjacency patterns.
            std::sort(pool.begin(), pool.end(), [&](const State& a, const State& b) {
                if (a.valid != b.valid) return a.valid > b.valid;
                if (!a.valid) return a.cost < b.cost;
                return exact_log_obj(a.G_m, a.E_m, a.cost) > exact_log_obj(b.G_m, b.E_m, b.cost);
            });

            bool big_open_cost =
                (N >= 300 && lock_ratio < 0.02 &&
                 (tight_budget_regime ||
                  static_cast<double>(best_feas.valid ? best_feas.cost : min_cost_pool) * inv_B >= 0.45));
            std::vector<State> seeds;
            size_t max_seeds = big_open_cost ? 2 : 3;
            int sim_cap = std::max(1, static_cast<int>((N - 1) * 0.86));
            for (const auto& cand : pool) {
                bool dup = false;
                for (const auto& s : seeds) {
                    if (edge_overlap_count(cand, s) >= sim_cap) {
                        dup = true;
                        break;
                    }
                }
                if (!dup) seeds.push_back(cand);
                if (seeds.size() >= max_seeds) break;
            }
            if (seeds.empty()) seeds.push_back(pool[0]);

            for (auto& s : seeds) {
                if (s.valid) {
                    run_macro_chain_burst(s, 4, 2);
                    run_two_chain_burst(s, 8);
                    archive_elite(s);
                }
            }

            double t_melt = calibrate_melt_temperature(best_feas.valid ? best_feas : seeds[0]);

            // Stage 1. Warm extra seeds only if the initial pool left time in the startup allowance.
            double explore_end = 0.13;
            double now = timer.elapsed();
            if (now < explore_end && seeds.size() > 1) {
                double per_seed = (explore_end - now) / static_cast<double>(seeds.size());
                for (size_t si = 0; si < seeds.size(); ++si) {
                    auto& s = seeds[si];
                    bool condensed = (si == 0 && is_condensed_atsp_seed(s));
                    double ts_beg = condensed ? std::min(t_melt * 0.88, last_t_edge * 0.95)
                                              : (t_melt * (big_open_cost ? 0.90 : 1.00));
                    double ts_end = condensed ? std::min(t_melt * 0.28, last_t_edge * 0.30)
                                              : (t_melt * (big_open_cost ? 0.32 : 0.34));
                    run_sa(s, timer.elapsed() + per_seed, ts_beg, ts_end, true);
                    if (!s.valid && s.cost > B) {
                        optimize_macro_chains_dp(s, 1, N, HK_MAXK, 1, true);
                        optimize_two_chain_dp(s, 2, true);
                    }
                    if (s.valid) {
                        run_macro_chain_burst(s, 3, 6);
                        run_two_chain_burst(s, 8);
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

            // Stage 2. Adapt the temperature, refine the incumbent, then cool.
            State work = best_feas.valid ? best_feas : seeds[0];
            refresh_candidates(work.G_m, &work);
            double t_base2 = is_condensed_atsp_seed(work) ? std::min(t_melt, last_t_edge * 1.15) : t_melt;

            double mid_sa_t = 4.36;
            double stage2_end = 4.6;
            if (timer.elapsed() < mid_sa_t) {
                run_sa(work, mid_sa_t, t_base2 * 0.58, t_base2 * 0.16, true);
                if (best_feas.valid) work = best_feas;
                run_macro_chain_burst(work, 4, 12);
                run_two_chain_burst(work, 12);
                if (work.valid) archive_elite(work);

                refresh_candidates(work.G_m, &work);
            }

            if (timer.elapsed() < stage2_end) {
                if (best_feas.valid && exact_log_obj(best_feas.G_m, best_feas.E_m, best_feas.cost) >
                                           exact_log_obj(work.G_m, work.E_m, work.cost) + 1e-13) {
                    work = best_feas;
                }
                double t_base2b = is_condensed_atsp_seed(work) ? std::min(t_melt, last_t_edge * 1.15) : t_melt;
                double resume = relay_temp > 0.0 ? relay_temp : t_base2b * 0.16;
                run_sa(work, stage2_end, resume, resume * 0.18, true);
                if (!work.valid && best_feas.valid) work = best_feas;
                if (work.valid) archive_elite(work);
            }

            recording = false;
            // Stage 3. Polish feasible orders with local search, DP and perturbations.
            if (best_feas.valid && timer.elapsed() < HARD_DEADLINE_SEC) {
                finish_mix();
                State fin0 = best_feas;
                run_endgame_pass(fin0, 0, true);
                if (best_feas.valid && timer.elapsed() + 0.045 < HARD_DEADLINE_SEC)
                    refresh_candidates(best_feas.G_m, &best_feas);
            }

            int round_id = 1;
            int stag_cnt = 0;
            int min_kick = std::max(3, N / 55);
            int max_kick_base = std::max(7, N / 22);
            int max_kick_deep = std::max(8, N / 14 + 3);
            int kick_scale = min_kick;
            while (best_feas.valid && timer.elapsed() < HARD_DEADLINE_SEC - 0.018) {
                double prev_best = best_feas_obj;

                State kicked = (round_id % 3 == 0 && elites.size() >= 2)
                                   ? elites[rng.randint(0, static_cast<int>(elites.size()) - 1)]
                                   : best_feas;
                perturb_elite_chains(kicked, kick_scale);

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
                    kick_scale =
                        std::min(deep_esc ? max_kick_deep : max_kick_base, kick_scale + (deep_esc ? 2 : 1));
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
        if (!out_st.valid) emergency_schedule(out_st);

        {
            bool seen[MAXN]{};
            int missing[MAXN];
            int nm = 0;
            for (int k = 1; k <= N; ++k) {
                int v = out_st.pi[k];
                if (v >= 1 && v <= N && !seen[v]) seen[v] = true;
                else out_st.pi[k] = 0;
            }
            for (int v = 1; v <= N; ++v)
                if (!seen[v]) missing[nm++] = v;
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

} // namespace

int main() {
    static Solver solver;
    solver.solve();
    return 0;
}
