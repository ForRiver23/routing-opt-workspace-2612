#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <iostream>
#include <numeric>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

constexpr int MAXN = 512;

struct Bit512 {
    uint64_t w[8]{};
    void clear() { std::memset(w, 0, sizeof(w)); }
    void set(int idx) { w[idx >> 6] |= (1ULL << (idx & 63)); }
    bool test(int idx) const { return (w[idx >> 6] >> (idx & 63)) & 1ULL; }
    void operator|=(const Bit512& o) { for (int i = 0; i < 8; ++i) w[i] |= o.w[i]; }
    bool intersects(const Bit512& o) const {
        uint64_t a = 0;
        for (int i = 0; i < 8; ++i) a |= (w[i] & o.w[i]);
        return a != 0;
    }
    int count() const {
        int c = 0;
        for (int i = 0; i < 8; ++i) c += __builtin_popcountll(w[i]);
        return c;
    }
};

inline int64_t sat_add(int64_t a, int64_t b) {
    constexpr int64_t CAP = (1LL << 61);
    return a >= CAP - b ? CAP : a + b;
}

struct Analyzer {
    int N = 0, M_orig = 0;
    int64_t L0 = 0, B = 0, C0 = 0, B_var = 0;
    int64_t Q_m_sum = 0;
    int32_t Q_m[MAXN]{};
    int64_t O[MAXN]{}, pin[MAXN]{}, pout[MAXN]{};
    int32_t S_m[MAXN][MAXN]{}, R_m[MAXN][MAXN]{};
    int l_orig[MAXN]{}, r_orig[MAXN]{};
    int l[MAXN]{}, r[MAXN]{};
    int orig_u[5005]{}, orig_v[5005]{};

    Bit512 desc[MAXN], anc[MAXN], can_adj[MAXN];
    int topo_order[MAXN]{}, topo_sz = 0;

    // Residual pairwise regret matrix: R_res[u][v] > 0 when u >_wspt v (i.e. O[u]*pin[v] > O[v]*pin[u]) and u,v incomparable
    int64_t R_res[MAXN][MAXN]{};

    static int32_t parse_milli(const std::string& s) {
        int32_t w = 0, f = 0, d = 0;
        size_t i = 0;
        while (i < s.size() && s[i] >= '0' && s[i] <= '9') { w = w * 10 + (s[i++] - '0'); }
        if (i < s.size() && s[i] == '.') {
            ++i;
            while (i < s.size() && s[i] >= '0' && s[i] <= '9') {
                if (d < 3) { f = f * 10 + (s[i] - '0'); ++d; }
                ++i;
            }
        }
        while (d < 3) { f *= 10; ++d; }
        return w * 1000 + f;
    }

    bool load(const std::string& path) {
        std::ifstream in(path);
        if (!in.is_open()) return false;
        in >> N >> L0 >> B;
        C0 = 0; Q_m_sum = 0;
        for (int i = 1; i <= N; ++i) {
            std::string qs;
            in >> qs >> O[i] >> pin[i] >> pout[i];
            Q_m[i] = parse_milli(qs);
            Q_m_sum += Q_m[i];
            C0 += L0 * pin[i] + O[i] * pout[i];
            desc[i].clear(); anc[i].clear(); can_adj[i].clear();
        }
        B_var = B - C0;
        for (int i = 1; i <= N; ++i)
            for (int j = 1; j <= N; ++j) {
                std::string ts; in >> ts;
                S_m[i][j] = parse_milli(ts);
            }
        for (int i = 1; i <= N; ++i)
            for (int j = 1; j <= N; ++j) {
                std::string tr; in >> tr;
                R_m[i][j] = parse_milli(tr);
            }
        in >> M_orig;
        for (int e = 0; e < M_orig; ++e) {
            in >> orig_u[e] >> orig_v[e];
            desc[orig_u[e]].set(orig_v[e]);
        }
        for (int i = 1; i <= N; ++i) {
            in >> l_orig[i] >> r_orig[i];
            l[i] = l_orig[i]; r[i] = r_orig[i];
        }
        return true;
    }

    void recompute_closure() {
        int indeg[MAXN]{};
        for (int u = 1; u <= N; ++u)
            for (int w = 0; w < 8; ++w) {
                uint64_t m = desc[u].w[w];
                while (m) {
                    int v = (w << 6) + __builtin_ctzll(m);
                    if (v >= 1 && v <= N) ++indeg[v];
                    m &= m - 1;
                }
            }
        topo_sz = 0;
        for (int i = 1; i <= N; ++i) if (indeg[i] == 0) topo_order[topo_sz++] = i;
        for (int qi = 0; qi < topo_sz; ++qi) {
            int u = topo_order[qi];
            for (int w = 0; w < 8; ++w) {
                uint64_t m = desc[u].w[w];
                while (m) {
                    int v = (w << 6) + __builtin_ctzll(m);
                    if (v >= 1 && v <= N && --indeg[v] == 0) topo_order[topo_sz++] = v;
                    m &= m - 1;
                }
            }
        }
        for (int idx = topo_sz - 1; idx >= 0; --idx) {
            int u = topo_order[idx];
            for (int w = 0; w < 8; ++w) {
                uint64_t m = desc[u].w[w];
                while (m) {
                    int v = (w << 6) + __builtin_ctzll(m);
                    if (v >= 1 && v <= N) desc[u] |= desc[v];
                    m &= m - 1;
                }
            }
        }
        for (int i = 1; i <= N; ++i) anc[i].clear();
        for (int u = 1; u <= N; ++u)
            for (int w = 0; w < 8; ++w) {
                uint64_t m = desc[u].w[w];
                while (m) {
                    int v = (w << 6) + __builtin_ctzll(m);
                    if (v >= 1 && v <= N) anc[v].set(u);
                    m &= m - 1;
                }
            }
    }

    int64_t pair_min_cost(int u, int v) const {
        if (desc[u].test(v)) return O[u] * pin[v];
        if (desc[v].test(u)) return O[v] * pin[u];
        return std::min(O[u] * pin[v], O[v] * pin[u]);
    }
    int64_t pair_regret(int u, int v) const {
        return O[u] * pin[v] - pair_min_cost(u, v);
    }

    bool sweep_windows() {
        bool changed = false;
        int cnt[MAXN];
        for (int u = 1; u <= N; ++u) {
            std::memset(cnt, 0, (N + 2) * sizeof(int));
            for (int w = 0; w < 8; ++w) {
                uint64_t m = anc[u].w[w];
                while (m) { int a = (w << 6) + __builtin_ctzll(m); if (a >= 1 && a <= N) ++cnt[l[a]]; m &= m - 1; }
            }
            int suf = 0, nl = l[u];
            for (int p = N; p >= 1; --p) { suf += cnt[p]; if (suf > 0 && p + suf > nl) nl = p + suf; }
            if (nl > l[u] && nl <= r[u]) { l[u] = nl; changed = true; }

            std::memset(cnt, 0, (N + 2) * sizeof(int));
            for (int w = 0; w < 8; ++w) {
                uint64_t m = desc[u].w[w];
                while (m) { int d = (w << 6) + __builtin_ctzll(m); if (d >= 1 && d <= N) ++cnt[r[d]]; m &= m - 1; }
            }
            int pre = 0, nr = r[u];
            for (int p = 1; p <= N; ++p) { pre += cnt[p]; if (pre > 0 && p - pre < nr) nr = p - pre; }
            if (nr < r[u] && nr >= l[u]) { r[u] = nr; changed = true; }
        }
        return changed;
    }

    // Compute cycle-packing lower bound above C_lb_pair, updating R_res[u][v]
    int64_t pack_conflict_cycles() {
        for (int u = 1; u <= N; ++u)
            for (int v = 1; v <= N; ++v) R_res[u][v] = 0;
        for (int u = 1; u <= N; ++u) {
            for (int v = u + 1; v <= N; ++v) {
                if (desc[u].test(v) || desc[v].test(u)) continue;
                int64_t uv = O[u] * pin[v], vu = O[v] * pin[u];
                if (uv > vu) R_res[u][v] = uv - vu;
                else if (vu > uv) R_res[v][u] = vu - uv;
            }
        }
        // Collect all anti-WSPT mandatory edges u -> v where O[u]*pin[v] > O[v]*pin[u]
        struct AntiEdge { int u, v; double gap; };
        std::vector<AntiEdge> anti;
        for (int u = 1; u <= N; ++u) {
            for (int v = 1; v <= N; ++v) {
                if (u != v && desc[u].test(v) && O[u] * pin[v] > O[v] * pin[u]) {
                    double ru = static_cast<double>(O[u]) / std::max<int64_t>(1, pin[u]);
                    double rv = static_cast<double>(O[v]) / std::max<int64_t>(1, pin[v]);
                    anti.push_back({u, v, ru - rv});
                }
            }
        }
        std::sort(anti.begin(), anti.end(), [](const AntiEdge& a, const AntiEdge& b) { return a.gap > b.gap; });

        int64_t packed = 0;
        // 3-cycles: u <_prec v, and w incomparable with O[v]/pin[v] < O[w]/pin[w] < O[u]/pin[u]
        // Preferred edges are v -> w (reversed cost R_res[w][v]) and w -> u (reversed cost R_res[u][w])
        int wspt_nodes[MAXN];
        for (int i = 0; i < N; ++i) wspt_nodes[i] = i + 1;
        std::sort(wspt_nodes, wspt_nodes + N, [&](int a, int b) {
            return O[a] * pin[b] < O[b] * pin[a];
        });

        for (const auto& e : anti) {
            int u = e.u, v = e.v;
            for (int idx = 0; idx < N; ++idx) {
                int w = wspt_nodes[idx];
                if (w == u || w == v) continue;
                int64_t c1 = R_res[w][v]; // w before v pays R_res[w][v]
                int64_t c2 = R_res[u][w]; // u before w pays R_res[u][w]
                if (c1 > 0 && c2 > 0) {
                    int64_t d = std::min(c1, c2);
                    R_res[w][v] -= d;
                    R_res[u][w] -= d;
                    packed = sat_add(packed, d);
                }
            }
        }
        // 4-cycles: u1 <_prec v1 and u2 <_prec v2, preferred v1 -> u2 (cost R_res[u2][v1]) and v2 -> u1 (cost R_res[u1][v2])
        int m_anti = std::min<int>(static_cast<int>(anti.size()), 1200);
        for (int i = 0; i < m_anti; ++i) {
            int u1 = anti[i].u, v1 = anti[i].v;
            for (int j = i + 1; j < m_anti; ++j) {
                int u2 = anti[j].u, v2 = anti[j].v;
                int64_t c1 = R_res[u2][v1];
                int64_t c2 = R_res[u1][v2];
                if (c1 > 0 && c2 > 0) {
                    int64_t d = std::min(c1, c2);
                    R_res[u2][v1] -= d;
                    R_res[u1][v2] -= d;
                    packed = sat_add(packed, d);
                }
            }
        }
        return packed;
    }

    int64_t C_lb_pair = 0, C_lb_pack_extra = 0;
    int v14_locked = 0, upg_locked = 0;
    int v14_adj_arcs = 0, upg_adj_arcs = 0;

    void tighten(bool use_cycle_pack) {
        for (int i = 1; i <= N; ++i) {
            l[i] = l_orig[i]; r[i] = r_orig[i];
            desc[i].clear(); anc[i].clear(); can_adj[i].clear();
        }
        for (int e = 0; e < M_orig; ++e) desc[orig_u[e]].set(orig_v[e]);
        recompute_closure();

        int by_r_head[MAXN], by_r_nxt[MAXN];
        int64_t c_lb = 0, c_pack = 0;
        for (int iter = 0; iter < 15; ++iter) {
            bool changed = sweep_windows();
            for (int a = 1; a <= N; ++a) {
                std::memset(by_r_head + a, -1, (N - a + 1) * sizeof(int));
                for (int i = 1; i <= N; ++i)
                    if (l[i] >= a) { by_r_nxt[i] = by_r_head[r[i]]; by_r_head[r[i]] = i; }
                int inside = 0;
                Bit512 kmask;
                for (int b = a; b <= N; ++b) {
                    for (int u = by_r_head[b]; u != -1; u = by_r_nxt[u]) { ++inside; kmask.set(u); }
                    if (inside == b - a + 1 && inside < N) {
                        for (int j = 1; j <= N; ++j) {
                            if (kmask.test(j)) continue;
                            if (l[j] >= a && l[j] <= b && b + 1 <= r[j]) { l[j] = b + 1; changed = true; }
                            if (r[j] <= b && r[j] >= a && a - 1 >= l[j]) { r[j] = a - 1; changed = true; }
                        }
                    }
                }
            }
            bool edge_added = false;
            for (int u = 1; u <= N; ++u)
                for (int v = 1; v <= N; ++v)
                    if (u != v && r[u] <= l[v] && !desc[u].test(v) && !desc[v].test(u)) {
                        desc[u].set(v); edge_added = true;
                    }
            if (edge_added) { recompute_closure(); changed = true; }

            c_lb = 0;
            for (int u = 1; u <= N; ++u)
                for (int v = u + 1; v <= N; ++v) c_lb = sat_add(c_lb, pair_min_cost(u, v));
            c_pack = use_cycle_pack ? pack_conflict_cycles() : 0;

            int64_t slack = B_var - sat_add(c_lb, c_pack);
            if (slack >= 0) {
                bool budget_edge = false;
                for (int u = 1; u <= N; ++u) {
                    for (int v = u + 1; v <= N; ++v) {
                        if (desc[u].test(v) || desc[v].test(u)) continue;
                        // IMPORTANT: if use_cycle_pack, only R_res[u][v] / R_res[v][u] is uncharged!
                        int64_t r_uv = use_cycle_pack ? R_res[u][v] : std::max<int64_t>(0, O[u]*pin[v] - O[v]*pin[u]);
                        int64_t r_vu = use_cycle_pack ? R_res[v][u] : std::max<int64_t>(0, O[v]*pin[u] - O[u]*pin[v]);
                        if (r_uv > slack) { desc[v].set(u); budget_edge = true; }
                        else if (r_vu > slack) { desc[u].set(v); budget_edge = true; }
                    }
                }
                if (budget_edge) { recompute_closure(); changed = true; }
            }
            if (!changed) break;
        }
        sweep_windows();
        c_lb = 0;
        for (int u = 1; u <= N; ++u)
            for (int v = u + 1; v <= N; ++v) c_lb = sat_add(c_lb, pair_min_cost(u, v));
        c_pack = pack_conflict_cycles();
        C_lb_pair = c_lb;
        C_lb_pack_extra = c_pack;

        int64_t tot_lb = use_cycle_pack ? sat_add(c_lb, c_pack) : c_lb;
        int64_t slack = B_var - tot_lb;
        int adj_cnt = 0;
        for (int u = 1; u <= N; ++u) {
            can_adj[u].clear();
            for (int v = 1; v <= N; ++v) {
                if (u == v) continue;
                bool has_mid = desc[u].intersects(anc[v]);
                int pmin = std::max(l[u], l[v] - 1);
                int pmax = std::min(r[u], r[v] - 1);
                if (!desc[v].test(u) && !has_mid && pmin <= pmax) {
                    bool ok = true;
                    if (slack >= 0) {
                        int64_t extra = use_cycle_pack ? R_res[u][v] : pair_regret(u, v);
                        if (extra > slack) ok = false;
                        else {
                            for (int w = 1; w <= N; ++w) {
                                if (w == u || w == v) continue;
                                bool canL = !desc[u].test(w) && !desc[v].test(w) && (l[w] <= pmax - 1);
                                bool canR = !anc[u].test(w) && !anc[v].test(w) && (r[w] >= pmin + 2);
                                if (!canL && !canR) { ok = false; break; }
                                constexpr int64_t INF64 = (1LL << 61);
                                int64_t rw_u = use_cycle_pack ? R_res[w][u] : pair_regret(w, u);
                                int64_t rw_v = use_cycle_pack ? R_res[w][v] : pair_regret(w, v);
                                int64_t ru_w = use_cycle_pack ? R_res[u][w] : pair_regret(u, w);
                                int64_t rv_w = use_cycle_pack ? R_res[v][w] : pair_regret(v, w);
                                int64_t cL = canL ? sat_add(rw_u, rw_v) : INF64;
                                int64_t cR = canR ? sat_add(ru_w, rv_w) : INF64;
                                extra = sat_add(extra, std::min(cL, cR));
                                if (extra > slack) { ok = false; break; }
                            }
                        }
                    }
                    if (ok) { can_adj[u].set(v); ++adj_cnt; }
                }
            }
        }
        int lck = 0;
        for (int i = 1; i <= N; ++i) if (l[i] == r[i]) ++lck;
        if (!use_cycle_pack) { v14_locked = lck; v14_adj_arcs = adj_cnt; }
        else { upg_locked = lck; upg_adj_arcs = adj_cnt; }
    }

    // Solve (N+1)x(N+1) Hungarian max-weight assignment on can_adj
    double solve_lap_max(double alpha0, double mu, int64_t& out_G, int64_t& out_E, int64_t& out_Rarc) const {
        if (N <= 1) { out_G = 0; out_E = 0; out_Rarc = 0; return 0.0; }
        const int M = N + 1, D = N + 1;
        static double mat[515][515];
        static double u_pot[515], v_pot[515], minv[515];
        static int p[515], way[515];
        static uint8_t used[515];
        constexpr double FORBID = 1e9;

        for (int u = 1; u <= M; ++u) {
            for (int v = 1; v <= M; ++v) {
                double w = -FORBID;
                if (u == D && v == D) w = -FORBID;
                else if (u == D) {
                    // v can be first iff l[v] == 1 and no ancestor
                    if (l[v] == 1 && anc[v].count() == 0) w = 0.0;
                } else if (v == D) {
                    if (r[u] == N && desc[u].count() == 0) w = 0.0;
                } else if (can_adj[u].test(v)) {
                    w = alpha0 * S_m[u][v] - 0.000002 * R_m[u][v] - mu * static_cast<double>(R_res[u][v]);
                }
                mat[u][v] = -w; // Hungarian minimizes
            }
        }
        for (int j = 0; j <= M; ++j) { u_pot[j] = 0.0; v_pot[j] = 0.0; p[j] = 0; way[j] = 0; }
        for (int i = 1; i <= M; ++i) {
            p[0] = i;
            int j0 = 0;
            for (int j = 0; j <= M; ++j) { minv[j] = 1e30; used[j] = 0; }
            do {
                used[j0] = 1;
                int i0 = p[j0], j1 = 0;
                double delta = 1e30;
                for (int j = 1; j <= M; ++j) {
                    if (!used[j]) {
                        double cur = mat[i0][j] - u_pot[i0] - v_pot[j];
                        if (cur < minv[j]) { minv[j] = cur; way[j] = j0; }
                        if (minv[j] < delta) { delta = minv[j]; j1 = j; }
                    }
                }
                for (int j = 0; j <= M; ++j) {
                    if (used[j]) { u_pot[p[j]] += delta; v_pot[j] -= delta; }
                    else minv[j] -= delta;
                }
                j0 = j1;
            } while (p[j0] != 0);
            do {
                int j1 = way[j0];
                p[j0] = p[j1];
                j0 = j1;
            } while (j0);
        }
        double tot_w = 0.0;
        out_G = 0; out_E = 0; out_Rarc = 0;
        for (int j = 1; j <= M; ++j) {
            int u = p[j], v = j;
            tot_w += -mat[u][v];
            if (u <= N && v <= N) {
                out_G += S_m[u][v];
                out_E += R_m[u][v];
                out_Rarc += R_res[u][v];
            }
        }
        return tot_w;
    }

    // Count independent Hall blocks [a, b] into which [1, N] partitions!
    int count_hall_components(int& max_comp_sz) const {
        // After tightening, every node i has [l[i], r[i]]. A cut after k exists iff max_{i: l[i] <= k} r[i] == k (when sorted/partitioned)!
        // Even more exact: sort intervals; positions [1..N] split into minimal contiguous Hall blocks where
        // exactly b-a+1 nodes have [l[i], r[i]] subseteq [a, b].
        int comps = 0;
        max_comp_sz = 0;
        int a = 1;
        while (a <= N) {
            int found_b = N;
            for (int b = a; b <= N; ++b) {
                int cnt = 0;
                for (int i = 1; i <= N; ++i)
                    if (l[i] >= a && r[i] <= b) ++cnt;
                if (cnt == b - a + 1) {
                    found_b = b;
                    break;
                }
            }
            ++comps;
            max_comp_sz = std::max(max_comp_sz, found_b - a + 1);
            a = found_b + 1;
        }
        return comps;
    }
};

int main(int argc, char** argv) {
    if (argc < 2) {
        std::cerr << "Usage: bound_analyzer LIST_FILE\n";
        return 1;
    }
    std::ifstream list_in(argv[1]);
    std::string line;
    static Analyzer az;

    std::printf("name,suite,N,M,v14_pts,v14_cost_ratio,C0_ratio,CLB_pair_ratio,CLB_pack_ratio,v14_lock_pct,upg_lock_pct,avg_win_pct,comp_pct,hall_comps,max_hall_sz,v14_adj,upg_adj,UB_pure_G_pts,UB_Lag_pts,gap_to_UB_Lag\n");
    while (std::getline(list_in, line)) {
        if (line.empty()) continue;
        std::stringstream ss(line);
        std::string name, suite, path;
        double v14_pts = 0.0;
        int64_t v14_cost = 0, v14_G = 0, v14_E = 0;
        std::getline(ss, name, '\t');
        std::getline(ss, suite, '\t');
        std::getline(ss, path, '\t');
        ss >> v14_pts >> v14_cost >> v14_G >> v14_E;

        if (!az.load(path)) {
            std::fprintf(stderr, "Failed to load %s\n", path.c_str());
            continue;
        }
        if (az.N == 1) {
            double c0r = static_cast<double>(az.C0) / az.B;
            double ub = 100.0 * std::exp(-c0r);
            std::printf("%s,%s,1,0,%.6f,%.6f,%.6f,%.6f,%.6f,100.0,100.0,100.0,100.0,1,1,0,0,%.6f,%.6f,%.6f\n",
                        name.c_str(), suite.c_str(), v14_pts, c0r, c0r, c0r, c0r, ub, ub, ub - v14_pts);
            continue;
        }
        az.tighten(false);
        az.tighten(true);

        double inv_B = 1.0 / static_cast<double>(az.B);
        int64_t CLB_pair_tot = sat_add(az.C0, az.C_lb_pair);
        int64_t CLB_pack_tot = sat_add(CLB_pair_tot, az.C_lb_pack_extra);

        double win_sum = 0;
        int64_t comp_pairs = 0;
        for (int i = 1; i <= az.N; ++i) {
            win_sum += (az.r[i] - az.l[i] + 1);
            comp_pairs += az.desc[i].count();
        }
        double avg_win_pct = 100.0 * win_sum / (static_cast<double>(az.N) * az.N);
        double comp_pct = 100.0 * (2.0 * comp_pairs) / (static_cast<double>(az.N) * (az.N - 1));
        int max_hsz = 0;
        int hcomps = az.count_hall_components(max_hsz);

        double U_milli = static_cast<double>(az.Q_m_sum) + 100000.0 * (az.N - 1);

        // 1. Pure max(alpha*S - 0.002*R) assignment ignoring arc cost, combined with CLB_pack_tot
        int64_t g0_ref = std::max<int64_t>(v14_G, 50000LL * (az.N - 1));
        int64_t outG = 0, outE = 0, outR = 0;
        double al_pure = (U_milli > 0) ? (1.0 / std::max(1.0, static_cast<double>(az.Q_m_sum + g0_ref))) : 0.0;
        double w_pure = az.solve_lap_max(al_pure, 0.0, outG, outE, outR);
        // Re-center tangent at outG for tightest pure-G upper bound!
        if (U_milli > 0 && outG > 0) {
            al_pure = 1.0 / static_cast<double>(az.Q_m_sum + outG);
            w_pure = az.solve_lap_max(al_pure, 0.0, outG, outE, outR);
        }
        double ln_ub_pure = (U_milli > 0 ? (std::log((az.Q_m_sum + outG) / U_milli) - al_pure * outG) : 0.0)
                            - static_cast<double>(CLB_pack_tot) * inv_B + w_pure;
        double ub_pure_pts = std::min(100.0, 100.0 * std::exp(ln_ub_pure));

        // 2. Rigorous Joint Lagrangian UB minimizing over lambda >= 0 and self-consistent G0!
        double best_ln_ub = ln_ub_pure;
        const double lam_mults[] = {0.0, 0.25, 0.6, 1.2, 2.5, 6.0, 15.0, 40.0, 110.0};
        // Note: budget slack for residual arcs is B - CLB_pack_tot. If CLB_pack_tot == B, large lambda crushes any R_res > 0!
        int64_t cur_G0 = (outG > 0) ? outG : g0_ref;
        for (double lm : lam_mults) {
            double lam = lm * inv_B;
            double mu = inv_B + lam;
            double al0 = (U_milli > 0) ? (1.0 / std::max(1.0, static_cast<double>(az.Q_m_sum + cur_G0))) : 0.0;
            int64_t g1 = 0, e1 = 0, r1 = 0;
            double w1 = az.solve_lap_max(al0, mu, g1, e1, r1);
            // Every (G0, lam >= 0) gives a 100% rigorous upper bound!
            auto eval_ub = [&](int64_t G_tan, double al_tan, double w_lap) {
                double q_part = (U_milli > 0) ? (std::log((az.Q_m_sum + G_tan) / U_milli) - al_tan * G_tan) : 0.0;
                return q_part + lam * static_cast<double>(az.B) - mu * static_cast<double>(CLB_pack_tot) + w_lap;
            };
            best_ln_ub = std::min(best_ln_ub, eval_ub(cur_G0, al0, w1));
            if (U_milli > 0 && g1 >= 0 && std::abs(g1 - cur_G0) > 1000) {
                double al1 = 1.0 / std::max(1.0, static_cast<double>(az.Q_m_sum + g1));
                int64_t g2 = 0, e2 = 0, r2 = 0;
                double w2 = az.solve_lap_max(al1, mu, g2, e2, r2);
                best_ln_ub = std::min(best_ln_ub, eval_ub(g1, al1, w2));
                cur_G0 = g2;
            } else {
                cur_G0 = g1;
            }
        }
        double ub_lag_pts = std::min(100.0, 100.0 * std::exp(best_ln_ub));

        std::printf("%s,%s,%d,%d,%.6f,%.6f,%.6f,%.6f,%.6f,%.2f,%.2f,%.2f,%.2f,%d,%d,%d,%d,%.6f,%.6f,%.6f\n",
                    name.c_str(), suite.c_str(), az.N, az.M_orig, v14_pts,
                    static_cast<double>(v14_cost) * inv_B,
                    static_cast<double>(az.C0) * inv_B,
                    static_cast<double>(CLB_pair_tot) * inv_B,
                    static_cast<double>(CLB_pack_tot) * inv_B,
                    100.0 * az.v14_locked / az.N,
                    100.0 * az.upg_locked / az.N,
                    avg_win_pct, comp_pct, hcomps, max_hsz,
                    az.v14_adj_arcs, az.upg_adj_arcs,
                    ub_pure_pts, ub_lag_pts, ub_lag_pts - v14_pts);
        std::fflush(stdout);
    }
    return 0;
}
