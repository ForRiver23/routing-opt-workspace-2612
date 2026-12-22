import os
import random
from dataclasses import dataclass

@dataclass
class RealSpec:
    idx: int
    name: str
    N: int
    L0: int
    dag_type: str      # "layered", "branch", "sparse", "none"
    dag_param: int     # layers or edge count
    matrix_type: str   # "balanced", "G_corridor", "E_minefield", "anti_SR", "cluster_workflow", "cost_skew"
    budget_slack: float  # B relative to witness / WSPT blend
    win_half: float
    pin_prob: float

# Calibrated to match the real 25-test preliminary distribution:
# All N in [45, 500] (no trivial N<=18), realistic workflow DAGs (0%..52% comparable pairs, NOT 98% total orders!),
# role-based windows decoupled from WSPT token cost, and controlled G / E / Cost regimes.
REAL_SPECS = [
    RealSpec(1,  "n120_loose_workflow",   120,  8000,  "layered",  4,   "G_corridor",       2.60, 0.45, 0.01),
    RealSpec(2,  "n160_cluster_loose",    160, 12000,  "sparse",   90,  "cluster_workflow", 2.10, 0.40, 0.02),
    RealSpec(3,  "n200_balanced_pipe",    200, 15000,  "layered",  5,   "balanced",         1.40, 0.32, 0.03),
    RealSpec(4,  "n240_risk_corridor",    240, 20000,  "sparse",  140,  "E_minefield",      1.55, 0.35, 0.02),
    RealSpec(5,  "n280_tight_cost_skew",  280,  4000,  "branch",  220,  "cost_skew",        1.08, 0.30, 0.03),
    RealSpec(6,  "n300_anti_SR_mid",      300, 25000,  "layered",  5,   "anti_SR",          1.50, 0.38, 0.02),
    RealSpec(7,  "n320_pinned_stages",    320, 18000,  "layered",  6,   "balanced",         1.30, 0.22, 0.07),
    RealSpec(8,  "n350_G_sparse_chains",  350, 30000,  "sparse",  180,  "G_corridor",       1.85, 0.42, 0.02),
    RealSpec(9,  "n380_razor_budget",     380,  3000,  "sparse",  260,  "cost_skew",        1.03, 0.34, 0.02),
    RealSpec(10, "n400_E_mine_windows",   400, 35000,  "branch",  300,  "E_minefield",      1.42, 0.28, 0.04),
    RealSpec(11, "n420_wide_atsp",        420, 40000,  "sparse",   80,  "G_corridor",       2.50, 0.50, 0.00),
    RealSpec(12, "n440_tight_pinned",     440, 20000,  "layered",  7,   "balanced",         1.12, 0.16, 0.09),
    RealSpec(13, "n450_razor_anti_wspt",  450,  2500,  "branch",  360,  "cost_skew",        1.015,0.26, 0.04),
    RealSpec(14, "n460_cluster_rich",     460, 50000,  "sparse",  110,  "cluster_workflow", 2.40, 0.46, 0.01),
    RealSpec(15, "n480_corridor_midB",    480, 45000,  "layered",  5,   "G_corridor",       1.95, 0.40, 0.02),
    RealSpec(16, "n480_anti_SR_branch",   480, 60000,  "branch",  340,  "anti_SR",          1.45, 0.33, 0.03),
    RealSpec(17, "n500_balanced_1",       500, 80000,  "layered",  6,   "balanced",         1.35, 0.30, 0.03),
    RealSpec(18, "n500_E_mine_tightB",    500, 50000,  "sparse",  280,  "E_minefield",      1.18, 0.30, 0.04),
    RealSpec(19, "n500_cluster_atsp",     500, 70000,  "sparse",  150,  "cluster_workflow", 1.75, 0.44, 0.01),
    RealSpec(20, "n500_heavy_pin_cost",   500, 25000,  "layered",  8,   "cost_skew",        1.10, 0.18, 0.08),
    RealSpec(21, "n500_open_corridor",    500, 90000,  "none",      0,  "G_corridor",       1.85, 0.48, 0.01),
    RealSpec(22, "n500_minefield_stages", 500, 65000,  "layered",  6,   "E_minefield",      1.22, 0.25, 0.05),
    RealSpec(23, "n500_anti_SR_pins",     500,100000,  "branch",  400,  "anti_SR",          1.32, 0.27, 0.05),
    RealSpec(24, "n500_ultra_open_atsp",  500,120000,  "sparse",   50,  "G_corridor",       2.75, 1.00, 0.00),
    RealSpec(25, "n500_razor_workflow",   500,  6000,  "layered",  7,   "cost_skew",        1.04, 0.24, 0.05),
]

def fmt_milli(v: int) -> str:
    if v % 1000 == 0:
        return str(v // 1000)
    return f"{v // 1000}.{v % 1000:03d}"

def compute_cost(pi, L0, O, pin, pout):
    T = L0
    c = 0
    for u in pi:
        c += pin[u] * T + pout[u] * O[u]
        T += O[u]
    return c

def gen_one(sp: RealSpec, out_dir: str):
    rng = random.Random(20269900 + sp.idx * 1337)
    N, L0 = sp.N, sp.L0

    # Role permutation pi_role IS INDEPENDENT of (O_i, pin_i) token costs!
    pi_role = list(range(1, N + 1))
    rng.shuffle(pi_role)
    pos_role = [0] * (N + 1)
    for idx0, u in enumerate(pi_role):
        pos_role[u] = idx0 + 1

    Q_m = [0] * (N + 1)
    O = [0] * (N + 1)
    pin = [1] * (N + 1)
    pout = [1] * (N + 1)

    for i in range(1, N + 1):
        if sp.matrix_type == "G_corridor":
            Q_m[i] = rng.randint(5000, 45000)
        elif sp.matrix_type == "E_minefield":
            Q_m[i] = rng.randint(55000, 98000)
        else:
            Q_m[i] = rng.randint(15000, 85000)

        if sp.matrix_type == "cost_skew":
            r = rng.random()
            if r < 0.24:
                O[i] = rng.randint(25000, 50000)
                pin[i] = rng.randint(1, 90)
            elif r < 0.48:
                O[i] = rng.randint(0, 120)
                pin[i] = rng.randint(4500, 10000)
            else:
                O[i] = rng.randint(300, 15000)
                pin[i] = rng.randint(100, 4500)
        else:
            O[i] = rng.randint(0, 35000)
            pin[i] = rng.randint(20, 8500)
        pout[i] = rng.randint(1, 6000)

    # Build realistic workflow DAG (parallel layers / branching trees / sparse dependencies)
    edges_set = set()
    if sp.dag_type == "layered":
        K_lay = sp.dag_param
        lay_sz = max(1, N // K_lay)
        for idx0, u in enumerate(pi_role):
            lid = min(K_lay - 1, idx0 // lay_sz)
            if lid + 1 < K_lay:
                nxt_lo = (lid + 1) * lay_sz
                nxt_hi = N if lid + 2 == K_lay else (lid + 2) * lay_sz
                deg = rng.randint(1, 2)
                for _ in range(deg):
                    if len(edges_set) < 5000:
                        v = pi_role[rng.randint(nxt_lo, nxt_hi - 1)]
                        edges_set.add((u, v))
    elif sp.dag_type == "branch":
        # Parallel independent chains/trees of length 4..10 (agents across chains are incomparable!)
        num_chains = max(6, N // 8)
        buckets = [[] for _ in range(num_chains)]
        for u in pi_role:
            buckets[rng.randint(0, num_chains - 1)].append(u)
        for b in buckets:
            for k in range(len(b) - 1):
                if len(edges_set) < min(5000, sp.dag_param):
                    edges_set.add((b[k], b[k + 1]))
        while len(edges_set) < min(5000, sp.dag_param):
            a = rng.randint(0, N - 2)
            b = rng.randint(a + 1, N - 1)
            if b - a >= N // 5:
                edges_set.add((pi_role[a], pi_role[b]))
    elif sp.dag_type == "sparse":
        while len(edges_set) < min(5000, sp.dag_param):
            a = rng.randint(0, N - 2)
            b = rng.randint(a + 1, N - 1)
            edges_set.add((pi_role[a], pi_role[b]))

    edges = list(edges_set)
    rng.shuffle(edges)

    # Role-based position intervals containing pos_role[i]
    l_arr = [1] * (N + 1)
    r_arr = [N] * (N + 1)
    if sp.win_half < 0.99:
        for i in range(1, N + 1):
            p = pos_role[i]
            if rng.random() < sp.pin_prob:
                l_arr[i] = r_arr[i] = p
            else:
                hw = max(3, int(N * sp.win_half * (0.45 + 1.1 * rng.random())))
                l_arr[i] = max(1, p - rng.randint(2, hw))
                r_arr[i] = min(N, p + rng.randint(2, hw))

    # Build a valid WSPT-improved witness inside (DAG + [l, r]) so tight budgets are genuinely achievable!
    adj = [[] for _ in range(N + 1)]
    indeg = [0] * (N + 1)
    for u, v in edges:
        adj[u].append(v)
        indeg[v] += 1
    # Propagate r[u] <= r[v] - 1 on DAG for witness EDF+WSPT construction
    r_eff = r_arr[:]
    for _ in range(4):
        for u in reversed(pi_role):
            for v in adj[u]:
                if r_eff[v] - 1 < r_eff[u]:
                    r_eff[u] = r_eff[v] - 1
    placed = [False] * (N + 1)
    cntD = [0] * (N + 2)
    for i in range(1, N + 1):
        cntD[r_eff[i]] += 1
    pi_wit = []
    deg_cur = indeg[:]
    for step in range(1, N + 1):
        dcrit = N
        pref = 0
        for d in range(step, N + 1):
            pref += cntD[d]
            if pref == d - step + 1:
                dcrit = d
                break
        cands = [u for u in range(1, N + 1) if not placed[u] and deg_cur[u] == 0 and l_arr[u] <= step and r_eff[u] <= dcrit]
        if not cands:
            pi_wit = pi_role[:]
            break
        best_u = min(cands, key=lambda u: (O[u] / pin[u], r_eff[u]))
        pi_wit.append(best_u)
        placed[best_u] = True
        cntD[r_eff[best_u]] -= 1
        for v in adj[best_u]:
            deg_cur[v] -= 1

    wit_cost = compute_cost(pi_wit, L0, O, pin, pout)
    role_cost = compute_cost(pi_role, L0, O, pin, pout)
    B = max(wit_cost, min(10**15, int(wit_cost * sp.budget_slack) + 10))
    if sp.budget_slack > 1.30:
        B = max(B, min(10**15, int((0.5 * wit_cost + 0.5 * role_cost) * sp.budget_slack)))

    # Generate S and R matrices
    cluster = [rng.randint(0, 9) for _ in range(N + 1)]
    S_rows, R_rows = [], []
    for i in range(1, N + 1):
        sr = [0] * N
        rr = [0] * N
        for j in range(1, N + 1):
            if i == j:
                continue
            if sp.matrix_type == "G_corridor":
                if rng.random() < min(0.15, 8.0 / N):
                    sv = rng.randint(84000, 100000)
                    rv = rng.randint(0, 70)
                elif cluster[i] == cluster[j] and rng.random() < 0.25:
                    sv = rng.randint(65000, 92000)
                    rv = rng.randint(20, 220)
                else:
                    sv = rng.randint(0, 28000)
                    rv = rng.randint(100, 650)
            elif sp.matrix_type == "E_minefield":
                sv = rng.randint(10000, 55000)
                if rng.random() < min(0.30, 11.0 / N):
                    rv = rng.randint(0, 55)
                    sv = rng.randint(35000, 90000)
                else:
                    rv = rng.randint(700, 1000)
            elif sp.matrix_type == "anti_SR":
                sv = rng.randint(0, 100000)
                if rng.random() < 0.025:
                    sv = rng.randint(80000, 100000)
                    rv = rng.randint(0, 80)
                else:
                    rv = min(1000, max(0, int(sv / 100 + rng.randint(-120, 120))))
            elif sp.matrix_type == "cluster_workflow":
                nxt_c = (cluster[i] + 1) % 10
                if cluster[j] == cluster[i] or cluster[j] == nxt_c:
                    sv = rng.randint(50000, 100000)
                    rv = rng.randint(0, 250)
                else:
                    sv = rng.randint(0, 35000)
                    rv = rng.randint(200, 950)
            else:
                if cluster[i] == cluster[j]:
                    sv = rng.randint(40000, 98000)
                    rv = rng.randint(0, 400)
                else:
                    sv = rng.randint(0, 68000)
                    rv = rng.randint(50, 920)
            sr[j - 1] = sv
            rr[j - 1] = rv
        S_rows.append(" ".join(fmt_milli(v) for v in sr))
        R_rows.append(" ".join(fmt_milli(v) for v in rr))

    path = os.path.join(out_dir, f"real{sp.idx:02d}_{sp.name}.in")
    with open(path, "w", encoding="ascii", newline="\n") as f:
        f.write(f"{N} {L0} {B}\n")
        for i in range(1, N + 1):
            f.write(f"{fmt_milli(Q_m[i])} {O[i]} {pin[i]} {pout[i]}\n")
        for r in S_rows:
            f.write(r + "\n")
        for r in R_rows:
            f.write(r + "\n")
        f.write(f"{len(edges)}\n")
        for u, v in edges:
            f.write(f"{u} {v}\n")
        for i in range(1, N + 1):
            f.write(f"{l_arr[i]} {r_arr[i]}\n")
    return path

def main():
    out_dir = os.path.join(os.path.dirname(os.path.abspath(__file__)), "tests_real")
    os.makedirs(out_dir, exist_ok=True)
    for sp in REAL_SPECS:
        gen_one(sp, out_dir)
    print("Generated 25 realistic online-calibrated tests in tests_real/.")

if __name__ == "__main__":
    main()
