import os
import random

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

def write_instance(path, N, L0, B, Q_m, O, pin, pout, S_m, R_m, edges, l_arr, r_arr):
    with open(path, "w", encoding="ascii", newline="\n") as f:
        f.write(f"{N} {L0} {B}\n")
        for i in range(1, N + 1):
            f.write(f"{fmt_milli(Q_m[i])} {O[i]} {pin[i]} {pout[i]}\n")
        for i in range(1, N + 1):
            f.write(" ".join(fmt_milli(S_m[i][j]) for j in range(1, N + 1)) + "\n")
        for i in range(1, N + 1):
            f.write(" ".join(fmt_milli(R_m[i][j]) for j in range(1, N + 1)) + "\n")
        f.write(f"{len(edges)}\n")
        for u, v in edges:
            f.write(f"{u} {v}\n")
        for i in range(1, N + 1):
            f.write(f"{l_arr[i]} {r_arr[i]}\n")

def main():
    out_dir = os.path.join(os.path.dirname(os.path.abspath(__file__)), "tests")
    os.makedirs(out_dir, exist_ok=True)

    # 1. spec01: N=500 Uniform Random Loose ATSP (wide windows, sparse M=40, loose B)
    rng = random.Random(7799)
    N, L0 = 500, 20000
    Q_m = [0] + [rng.randint(20000, 80000) for _ in range(N)]
    O = [0] + [rng.randint(500, 25000) for _ in range(N)]
    pin = [0] + [rng.randint(50, 5000) for _ in range(N)]
    pout = [0] + [rng.randint(10, 2000) for _ in range(N)]
    S_m = [[0] * (N + 1) for _ in range(N + 1)]
    R_m = [[0] * (N + 1) for _ in range(N + 1)]
    for i in range(1, N + 1):
        for j in range(1, N + 1):
            if i != j:
                S_m[i][j] = rng.randint(0, 100000)
                R_m[i][j] = rng.randint(0, 1000)
    pi_ref = list(range(1, N + 1))
    rng.shuffle(pi_ref)
    edges = [(pi_ref[rng.randint(0, 200)], pi_ref[rng.randint(250, 499)]) for _ in range(40)]
    edges = list(set(edges))
    l_arr = [1] * (N + 1)
    r_arr = [N] * (N + 1)
    B = int(compute_cost(pi_ref, L0, O, pin, pout) * 2.2)
    write_instance(os.path.join(out_dir, "spec01_n500_loose_atsp.in"), N, L0, B, Q_m, O, pin, pout, S_m, R_m, edges, l_arr, r_arr)

    # 2. spec02: N=500 Sparse Golden Corridor + Minefield (M=100, wide windows [p-180, p+180])
    rng = random.Random(7802)
    N, L0 = 500, 30000
    Q_m = [0] + [rng.randint(40000, 90000) for _ in range(N)]
    O = [0] + [rng.randint(1000, 30000) for _ in range(N)]
    pin = [0] + [rng.randint(100, 6000) for _ in range(N)]
    pout = [0] + [rng.randint(10, 3000) for _ in range(N)]
    pi_opt = list(range(1, N + 1))
    rng.shuffle(pi_opt)
    pos_opt = [0] * (N + 1)
    for idx, u in enumerate(pi_opt):
        pos_opt[u] = idx + 1
    S_m = [[0] * (N + 1) for _ in range(N + 1)]
    R_m = [[0] * (N + 1) for _ in range(N + 1)]
    for i in range(1, N + 1):
        for j in range(1, N + 1):
            if i != j:
                if rng.random() < 0.008:
                    S_m[i][j] = rng.randint(75000, 96000)
                    R_m[i][j] = rng.randint(0, 60)
                else:
                    S_m[i][j] = rng.randint(0, 32000)
                    R_m[i][j] = rng.randint(700, 1000)
    for k in range(N - 1):
        u, v = pi_opt[k], pi_opt[k + 1]
        S_m[u][v] = rng.randint(92000, 100000)
        R_m[u][v] = rng.randint(0, 25)
    edges = set()
    while len(edges) < 100:
        a = rng.randint(0, N - 2)
        b = rng.randint(a + 1, N - 1)
        edges.add((pi_opt[a], pi_opt[b]))
    l_arr = [0] + [max(1, pos_opt[i] - rng.randint(120, 240)) for i in range(1, N + 1)]
    r_arr = [0] + [min(N, pos_opt[i] + rng.randint(120, 240)) for i in range(1, N + 1)]
    B = int(compute_cost(pi_opt, L0, O, pin, pout) * 1.45)
    write_instance(os.path.join(out_dir, "spec02_n500_golden_corridor.in"), N, L0, B, Q_m, O, pin, pout, S_m, R_m, list(edges), l_arr, r_arr)

    # 3. spec03: N=500 Moderate-Window Multi-Cycle Trap + Scattered Pins (4% pinned, win_half=0.35, M=220)
    rng = random.Random(7805)
    N, L0 = 500, 15000
    Q_m = [0] + [rng.randint(5000, 35000) for _ in range(N)]
    O = [0] + [rng.randint(0, 45000) for _ in range(N)]
    pin = [0] + [rng.randint(5, 9500) for _ in range(N)]
    pout = [0] + [rng.randint(1, 4000) for _ in range(N)]
    pi_ref = sorted(range(1, N + 1), key=lambda x: (O[x] / pin[x]) * (0.5 + rng.random()))
    pos_ref = [0] * (N + 1)
    for idx, u in enumerate(pi_ref):
        pos_ref[u] = idx + 1
    S_m = [[0] * (N + 1) for _ in range(N + 1)]
    R_m = [[0] * (N + 1) for _ in range(N + 1)]
    for i in range(1, N + 1):
        for j in range(1, N + 1):
            if i != j:
                S_m[i][j] = rng.randint(0, 45000)
                R_m[i][j] = rng.randint(150, 950)
        # 4 strong outgoing partners within window reach, plus 2 decoy cycle-trap partners
        for _ in range(4):
            d = rng.randint(-120, 120)
            p2 = max(1, min(N, pos_ref[i] + d))
            j = pi_ref[p2 - 1]
            if j != i:
                S_m[i][j] = rng.randint(85000, 100000)
                R_m[i][j] = rng.randint(0, 50)
    edges = set()
    while len(edges) < 220:
        a = rng.randint(0, N - 2)
        b = min(N - 1, a + rng.randint(1, 160))
        edges.add((pi_ref[a], pi_ref[b]))
    l_arr, r_arr = [1] * (N + 1), [N] * (N + 1)
    for i in range(1, N + 1):
        p = pos_ref[i]
        if rng.random() < 0.04:
            l_arr[i] = r_arr[i] = p
        else:
            l_arr[i] = max(1, p - rng.randint(80, 200))
            r_arr[i] = min(N, p + rng.randint(80, 200))
    B = int(compute_cost(pi_ref, L0, O, pin, pout) * 1.18)
    write_instance(os.path.join(out_dir, "spec03_n500_pinned_barrier_chains.in"), N, L0, B, Q_m, O, pin, pout, S_m, R_m, list(edges), l_arr, r_arr)

    # 4. spec04: N=500 Anti-WSPT Tight Budget + Sparse High-S (B = 1.035x WSPT, forces mode-3/cost-gain balance)
    rng = random.Random(7809)
    N, L0 = 500, 5000
    Q_m = [0] + [rng.randint(10000, 50000) for _ in range(N)]
    O, pin, pout = [0] * (N + 1), [1] * (N + 1), [1] * (N + 1)
    for i in range(1, N + 1):
        r = rng.random()
        if r < 0.25:
            O[i] = rng.randint(0, 80)
            pin[i] = rng.randint(6000, 10000)
        elif r < 0.50:
            O[i] = rng.randint(30000, 50000)
            pin[i] = rng.randint(1, 60)
        else:
            O[i] = rng.randint(500, 15000)
            pin[i] = rng.randint(100, 4000)
        pout[i] = rng.randint(1, 2000)
    pi_wspt = sorted(range(1, N + 1), key=lambda x: O[x] / pin[x])
    pos_w = [0] * (N + 1)
    for idx, u in enumerate(pi_wspt):
        pos_w[u] = idx + 1
    S_m = [[0] * (N + 1) for _ in range(N + 1)]
    R_m = [[0] * (N + 1) for _ in range(N + 1)]
    for i in range(1, N + 1):
        for j in range(1, N + 1):
            if i != j:
                if abs(pos_w[i] - pos_w[j]) <= 45 and rng.random() < 0.12:
                    S_m[i][j] = rng.randint(82000, 100000)
                    R_m[i][j] = rng.randint(0, 80)
                else:
                    S_m[i][j] = rng.randint(0, 35000)
                    R_m[i][j] = rng.randint(100, 900)
    edges = [(pi_wspt[k], pi_wspt[min(N - 1, k + rng.randint(25, 120))]) for k in range(0, N - 30, 3)]
    l_arr = [0] + [max(1, pos_w[i] - 160) for i in range(1, N + 1)]
    r_arr = [0] + [min(N, pos_w[i] + 160) for i in range(1, N + 1)]
    B = int(compute_cost(pi_wspt, L0, O, pin, pout) * 1.045)
    write_instance(os.path.join(out_dir, "spec04_n500_tight_skew_atsp.in"), N, L0, B, Q_m, O, pin, pout, S_m, R_m, list(set(edges)), l_arr, r_arr)

    # 5. spec05: N=500 All-Pinned Hall O(N^4) Bomb Test (92% pinned + narrow blocks)
    rng = random.Random(7813)
    N, L0 = 500, 10000
    Q_m = [0] + [50000] * N
    O = [0] + [rng.randint(100, 10000) for _ in range(N)]
    pin = [0] + [rng.randint(100, 5000) for _ in range(N)]
    pout = [0] + [100] * N
    S_m = [[0 if i == j else rng.randint(0, 100000) for j in range(N + 1)] for i in range(N + 1)]
    R_m = [[0 if i == j else rng.randint(0, 1000) for j in range(N + 1)] for i in range(N + 1)]
    for i in range(N + 1):
        S_m[i][0] = R_m[i][0] = 0
    pi_ref = list(range(1, N + 1))
    l_arr = [0] + [i for i in range(1, N + 1)]
    r_arr = [0] + [i for i in range(1, N + 1)]
    for k in range(10, N - 10, 25):
        for t in range(k, k + 4):
            l_arr[t] = k
            r_arr[t] = k + 3
    B = int(compute_cost(pi_ref, L0, O, pin, pout) * 1.5)
    write_instance(os.path.join(out_dir, "spec05_n500_hall_pinned_bomb.in"), N, L0, B, Q_m, O, pin, pout, S_m, R_m, [], l_arr, r_arr)

    # 6. spec06: GPT-6.3-Astra's Exact 5-Node VND Stale-Cache Counterexample!
    N, L0, B = 5, 100, 1000000000
    Q_m = [0, 10000, 10000, 10000, 10000, 10000]
    O = [0, 100, 100, 100, 100, 100]
    pin = [0, 100, 100, 100, 100, 100]
    pout = [0, 10, 10, 10, 10, 10]
    rawS = [
        [0, 7, 0, 0, 5],
        [0, 0, 7, 0, 0],
        [6, 0, 0, 1, 0],
        [0, 0, 0, 0, 1],
        [0, 6, 0, 0, 0],
    ]
    S_m = [[0] * 6 for _ in range(6)]
    R_m = [[0] * 6 for _ in range(6)]
    for i in range(5):
        for j in range(5):
            S_m[i + 1][j + 1] = rawS[i][j] * 10000
    edges = [(1, 5)]
    l_arr = [0, 1, 1, 1, 1, 1]
    r_arr = [0, 5, 5, 5, 5, 5]
    write_instance(os.path.join(out_dir, "spec06_n5_vnd_counterexample.in"), N, L0, B, Q_m, O, pin, pout, S_m, R_m, edges, l_arr, r_arr)

    print("Generated spec01..spec06 special test suite.")

if __name__ == "__main__":
    main()
