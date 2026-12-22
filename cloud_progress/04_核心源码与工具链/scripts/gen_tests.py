import os
import random
from dataclasses import dataclass

@dataclass
class Spec:
    idx: int
    name: str
    N: int
    L0: int
    M: int
    regime: str
    budget_mult: float      # B = max(1, int(ref_cost * budget_mult) + add_slack)
    win_half: float         # average half-width as fraction of N
    pin_prob: float         # probability l_i == r_i

SPECS = [
    Spec(1,  "tiny_n1_zeroQ",        1,   100,    0,    "zero_q",        1.50, 1.00, 1.00),
    Spec(2,  "small_n12_exact",      12,  500,    18,   "balanced",      1.08, 0.25, 0.08),
    Spec(3,  "small_n18_tightB",     18,  1200,   35,   "tight_budget",  1.01, 0.30, 0.05),
    Spec(4,  "med_n35_denseDAG",     35,  3000,   220,  "locked",        1.15, 0.14, 0.10),
    Spec(5,  "med_n60_sidney_trap",  60,  500,    120,  "sidney_trap",   1.005,0.40, 0.02),
    Spec(6,  "med_n80_G_dom",        80,  5000,   90,   "G_dom",         3.50, 0.45, 0.00),
    Spec(7,  "med_n100_E_dom",       100, 8000,   140,  "E_dom",         3.00, 0.40, 0.02),
    Spec(8,  "med_n120_pinned",      120, 4000,   350,  "locked",        1.20, 0.10, 0.18),
    Spec(9,  "med_n150_cost_skew",   150, 2000,   260,  "cost_dom",      1.12, 0.35, 0.03),
    Spec(10, "med_n180_pipeline",    180, 15000,  900,  "pipeline",      1.25, 0.18, 0.05),
    Spec(11, "lrg_n220_balanced",    220, 20000,  600,  "balanced",      1.35, 0.30, 0.03),
    Spec(12, "lrg_n250_razorB",      250, 1000,   800,  "sidney_trap",   1.003,0.32, 0.04),
    Spec(13, "lrg_n280_hall_blocks", 280, 25000,  1200, "hall_blocks",   1.22, 0.12, 0.12),
    Spec(14, "lrg_n320_atsp_chain",  320, 40000,  400,  "G_dom",         4.00, 0.50, 0.00),
    Spec(15, "lrg_n350_risk_corrid", 350, 30000,  500,  "E_dom",         3.20, 0.45, 0.01),
    Spec(16, "lrg_n380_maxM_5000",   380, 50000,  5000, "balanced",      1.18, 0.22, 0.05),
    Spec(17, "max_n420_anti_SR",     420, 60000,  1100, "anti_SR",       1.45, 0.35, 0.02),
    Spec(18, "max_n450_anti_WSPT",   450, 10000,  900,  "anti_WSPT",     1.20, 0.38, 0.02),
    Spec(19, "max_n480_heavy_pin",   480, 80000,  3200, "locked",        1.16, 0.09, 0.14),
    Spec(20, "max_n500_balanced",    500, 100000, 1500, "balanced",      1.40, 0.30, 0.02),
    Spec(21, "max_n500_G_cluster",   500, 50000,  800,  "G_dom",         4.50, 0.48, 0.00),
    Spec(22, "max_n500_E_minefield", 500, 120000, 1200, "E_dom",         3.50, 0.42, 0.02),
    Spec(23, "max_n500_sidney_hard", 500, 2500,   3800, "sidney_trap",   1.004,0.28, 0.04),
    Spec(24, "max_n500_io_stress",   500, 200000, 5000, "balanced",      1.25, 0.20, 0.06),
    Spec(25, "max_n500_adversarial", 500, 15000,  4200, "adversarial",   1.03, 0.15, 0.10),
]

def fmt_milli(v_milli: int) -> str:
    if v_milli % 1000 == 0:
        return str(v_milli // 1000)
    return f"{v_milli // 1000}.{v_milli % 1000:03d}"

def compute_cost(pi, L0, O, pin, pout):
    T = L0
    c = 0
    for u in pi:
        c += pin[u] * T + pout[u] * O[u]
        T += O[u]
    return c

def generate_one(spec: Spec, out_dir: str):
    rng = random.Random(20262291 + spec.idx * 1009)
    N = spec.N
    L0 = spec.L0

    # Agents 1..N
    Q_m = [0] * (N + 1)
    O = [0] * (N + 1)
    pin = [1] * (N + 1)
    pout = [1] * (N + 1)

    for i in range(1, N + 1):
        if spec.regime == "zero_q":
            Q_m[i] = 0
        elif spec.regime == "G_dom":
            Q_m[i] = rng.randint(0, 8000)  # 0..8.0
        elif spec.regime == "E_dom":
            Q_m[i] = rng.randint(75000, 100000)  # 75..100
        else:
            Q_m[i] = rng.randint(10000, 90000)

        if spec.regime in ("cost_dom", "sidney_trap", "anti_WSPT", "adversarial"):
            # Heavy skew in O and pin
            mode = rng.random()
            if mode < 0.22:
                O[i] = rng.randint(25000, 50000)
                pin[i] = rng.randint(1, 80)
            elif mode < 0.45:
                O[i] = rng.randint(0, 150)
                pin[i] = rng.randint(4000, 10000)
            else:
                O[i] = rng.randint(200, 12000)
                pin[i] = rng.randint(100, 4000)
        else:
            O[i] = rng.randint(0, 30000)
            pin[i] = rng.randint(10, 8000)
        pout[i] = rng.randint(1, 5000)

    # Construct reference permutation pi_ref (0-indexed list of agents 1..N)
    agents = list(range(1, N + 1))
    if spec.regime in ("cost_dom", "sidney_trap", "adversarial"):
        # Start close to WSPT order, then inject Sidney-trap pairs!
        agents.sort(key=lambda x: (O[x] / pin[x], rng.random()))
        pi_ref = agents[:]
        if spec.regime in ("sidney_trap", "adversarial") and N >= 10:
            # Plant pairs (u -> v) where u has big O, small pin, and v has tiny O, huge pin,
            # placed right next to each other early-middle in pi_ref!
            num_traps = max(2, N // 15)
            used = set()
            for _ in range(num_traps):
                pos_a = rng.randint(max(0, N // 6), max(1, (2 * N) // 3 - 2))
                u = pi_ref[pos_a]
                v = pi_ref[pos_a + 1]
                if u in used or v in used:
                    continue
                used.add(u)
                used.add(v)
                O[u] = rng.randint(35000, 50000)
                pin[u] = rng.randint(1, 20)
                O[v] = rng.randint(0, 20)
                pin[v] = rng.randint(8000, 10000)
            # Re-optimize block order approximately by sorting disjoint pairs/singles by aggregate O/pin
    else:
        rng.shuffle(agents)
        # Mildly bias toward WSPT so reference cost is reasonably healthy
        agents.sort(key=lambda x: (O[x] / pin[x]) * (0.4 + 1.2 * rng.random()))
        pi_ref = agents

    pos_ref = [0] * (N + 1)
    for idx0, u in enumerate(pi_ref):
        pos_ref[u] = idx0 + 1

    # Generate DAG edges consistent with pi_ref
    edges_set = set()
    if spec.regime in ("sidney_trap", "adversarial") and N >= 10:
        # Lock adjacent heavy->light pairs with precedence u -> v
        for idx0 in range(N - 1):
            u, v = pi_ref[idx0], pi_ref[idx0 + 1]
            if O[u] > 30000 and pin[v] > 7500 and len(edges_set) < spec.M:
                edges_set.add((u, v))

    if spec.regime == "pipeline" and N >= 12:
        stages = 6
        stage_size = N // stages
        for idx0, u in enumerate(pi_ref):
            st = min(stages - 1, idx0 // stage_size)
            if st + 1 < stages:
                nxt_start = (st + 1) * stage_size
                nxt_end = N if st + 2 == stages else (st + 2) * stage_size
                for _ in range(4):
                    if len(edges_set) >= spec.M:
                        break
                    v = pi_ref[rng.randint(nxt_start, nxt_end - 1)]
                    edges_set.add((u, v))

    max_possible_edges = N * (N - 1) // 2
    target_M = min(spec.M, max_possible_edges)
    attempts = 0
    while len(edges_set) < target_M and attempts < target_M * 10 + 100:
        attempts += 1
        a = rng.randint(0, N - 2)
        span = min(N - 1 - a, max(1, int(rng.expovariate(1.0 / max(2.0, N * 0.18)))))
        b = a + rng.randint(1, span)
        edges_set.add((pi_ref[a], pi_ref[b]))

    edges = list(edges_set)
    rng.shuffle(edges)

    # Generate position intervals containing pos_ref[i]
    l_arr = [1] * (N + 1)
    r_arr = [N] * (N + 1)
    if spec.regime == "hall_blocks" and N >= 20:
        # Partition into several Hall-saturated blocks plus some pinned nodes
        cur = 1
        while cur <= N:
            blk = min(N - cur + 1, rng.randint(12, 35))
            lo, hi = cur, cur + blk - 1
            for p in range(lo, hi + 1):
                u = pi_ref[p - 1]
                if rng.random() < spec.pin_prob:
                    l_arr[u] = r_arr[u] = p
                else:
                    w = max(1, int(blk * 0.45))
                    l_arr[u] = max(lo, p - rng.randint(0, w))
                    r_arr[u] = min(hi, p + rng.randint(0, w))
            cur = hi + 1
    else:
        for i in range(1, N + 1):
            p = pos_ref[i]
            if rng.random() < spec.pin_prob:
                l_arr[i] = r_arr[i] = p
            else:
                hw = max(1, int(N * spec.win_half * (0.3 + 1.4 * rng.random())))
                l_arr[i] = max(1, p - rng.randint(1, hw))
                r_arr[i] = min(N, p + rng.randint(1, hw))

    # Generate S and R matrices (N x N, milli-units)
    S_rows = []
    R_rows = []
    # Optional cluster / motif assignment
    cluster = [rng.randint(0, 7) for _ in range(N + 1)]
    wspt_rank = [0] * (N + 1)
    for rk, u in enumerate(sorted(range(1, N + 1), key=lambda x: O[x] / pin[x])):
        wspt_rank[u] = rk

    for i in range(1, N + 1):
        s_row = [0] * N
        r_row = [0] * N
        for j in range(1, N + 1):
            if i == j:
                continue
            if spec.regime == "G_dom":
                # Sparse high-gain edges + cluster bonus
                if cluster[i] == cluster[j] and rng.random() < 0.25:
                    s_val = rng.randint(70000, 100000)
                elif rng.random() < 0.04:
                    s_val = rng.randint(80000, 100000)
                else:
                    s_val = rng.randint(0, 25000)
                r_val = rng.randint(0, 120)
            elif spec.regime == "E_dom":
                s_val = rng.randint(5000, 30000)
                # Minefield: mostly high risk, ~8-12 safe corridors per row
                if rng.random() < min(0.35, 10.0 / max(1, N)):
                    r_val = rng.randint(0, 60)
                else:
                    r_val = rng.randint(650, 1000)
            elif spec.regime == "anti_SR":
                s_val = rng.randint(0, 100000)
                # High S correlated with high R, with occasional golden low-R high-S edges
                if rng.random() < 0.03:
                    s_val = rng.randint(75000, 100000)
                    r_val = rng.randint(0, 100)
                else:
                    r_val = min(1000, max(0, int(s_val / 100 + rng.randint(-150, 150))))
            elif spec.regime == "anti_WSPT":
                # High S when j is earlier in WSPT than i (going backwards against cost!)
                if wspt_rank[j] < wspt_rank[i]:
                    s_val = rng.randint(45000, 100000)
                else:
                    s_val = rng.randint(0, 35000)
                r_val = rng.randint(0, 600)
            else:
                if cluster[i] == cluster[j]:
                    s_val = rng.randint(35000, 98000)
                    r_val = rng.randint(0, 450)
                else:
                    s_val = rng.randint(0, 70000)
                    r_val = rng.randint(50, 950)
            s_row[j - 1] = s_val
            r_row[j - 1] = r_val
        S_rows.append(" ".join(fmt_milli(v) for v in s_row))
        R_rows.append(" ".join(fmt_milli(v) for v in r_row))

    ref_cost = compute_cost(pi_ref, L0, O, pin, pout)
    B = max(1, min(10**15, int(ref_cost * spec.budget_mult) + (0 if spec.N == 1 else 5)))
    if B < ref_cost:
        B = ref_cost

    path = os.path.join(out_dir, f"bench{spec.idx:02d}_{spec.name}.in")
    with open(path, "w", encoding="ascii", newline="\n") as f:
        f.write(f"{N} {L0} {B}\n")
        for i in range(1, N + 1):
            f.write(f"{fmt_milli(Q_m[i])} {O[i]} {pin[i]} {pout[i]}\n")
        for row in S_rows:
            f.write(row + "\n")
        for row in R_rows:
            f.write(row + "\n")
        f.write(f"{len(edges)}\n")
        for u, v in edges:
            f.write(f"{u} {v}\n")
        for i in range(1, N + 1):
            f.write(f"{l_arr[i]} {r_arr[i]}\n")
    return path, ref_cost, B

def main():
    out_dir = os.path.join(os.path.dirname(os.path.abspath(__file__)), "tests")
    os.makedirs(out_dir, exist_ok=True)
    for sp in SPECS:
        p, rc, B = generate_one(sp, out_dir)
        print(f"Generated {os.path.basename(p):34s} | N={sp.N:3d} M={sp.M:4d} | ref_cost={rc} B={B} ({B/max(1,rc):.4f}x)")

if __name__ == "__main__":
    main()
