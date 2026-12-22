import glob
import os
import re
import subprocess
from collections import deque

REAL_RE = re.compile(r"^[0-9]{1,3}(\.[0-9]{1,3})?$")
INT_RE = re.compile(r"^[0-9]+$")

def validate_file(path: str, scorer_exe: str, out_dir: str):
    errs = []
    warns = []
    with open(path, "r", encoding="utf-8") as f:
        raw = f.read()

    # Check ASCII whitespace & characters only
    for idx, ch in enumerate(raw):
        if ord(ch) > 127:
            errs.append(f"Non-ASCII char at byte {idx}: {repr(ch)}")
            break

    tokens = raw.split()
    it = iter(tokens)
    def nxt(label):
        try:
            return next(it)
        except StopIteration:
            errs.append(f"Unexpected EOF reading {label}")
            return None

    tN, tL0, tB = nxt("N"), nxt("L0"), nxt("B")
    if None in (tN, tL0, tB):
        return errs, warns, {}
    for nm, tok, lo, hi in [("N", tN, 1, 500), ("L0", tL0, 1, 200000), ("B", tB, 1, 10**15)]:
        if not INT_RE.match(tok):
            errs.append(f"{nm} is not unsigned integer token: {tok}")
        else:
            val = int(tok)
            if not (lo <= val <= hi):
                errs.append(f"{nm}={val} out of [{lo}, {hi}]")

    N, L0, B = int(tN), int(tL0), int(tB)

    Q = [0.0] * (N + 1)
    O = [0] * (N + 1)
    pin = [0] * (N + 1)
    pout = [0] * (N + 1)

    for i in range(1, N + 1):
        tq, to, tpi, tpo = nxt(f"Q_{i}"), nxt(f"O_{i}"), nxt(f"pin_{i}"), nxt(f"pout_{i}")
        if None in (tq, to, tpi, tpo):
            return errs, warns, {}
        if not REAL_RE.match(tq):
            errs.append(f"Q_{i} format violation: '{tq}'")
        else:
            Q[i] = float(tq)
            if not (0.0 <= Q[i] <= 100.0):
                errs.append(f"Q_{i}={Q[i]} out of [0, 100]")
        for nm, tok, arr, lo, hi in [
            (f"O_{i}", to, O, 0, 50000),
            (f"pin_{i}", tpi, pin, 1, 10000),
            (f"pout_{i}", tpo, pout, 1, 10000),
        ]:
            if not INT_RE.match(tok):
                errs.append(f"{nm} not integer: '{tok}'")
            else:
                arr[i] = int(tok)
                if not (lo <= arr[i] <= hi):
                    errs.append(f"{nm}={arr[i]} out of [{lo}, {hi}]")

    # Matrix S
    for i in range(1, N + 1):
        for j in range(1, N + 1):
            ts = nxt(f"S_{i}_{j}")
            if ts is None:
                return errs, warns, {}
            if not REAL_RE.match(ts):
                errs.append(f"S_{i},{j} format violation: '{ts}'")
            else:
                v = float(ts)
                if not (0.0 <= v <= 100.0):
                    errs.append(f"S_{i},{j}={v} out of [0, 100]")
                if i == j and v != 0.0:
                    errs.append(f"Diagonal S_{i},{i}={v} != 0")

    # Matrix R
    for i in range(1, N + 1):
        for j in range(1, N + 1):
            tr = nxt(f"R_{i}_{j}")
            if tr is None:
                return errs, warns, {}
            if not REAL_RE.match(tr):
                errs.append(f"R_{i},{j} format violation: '{tr}'")
            else:
                v = float(tr)
                if not (0.0 <= v <= 1.0):
                    errs.append(f"R_{i},{j}={v} out of [0, 1]")
                if i == j and v != 0.0:
                    errs.append(f"Diagonal R_{i},{i}={v} != 0")

    tM = nxt("M")
    if tM is None:
        return errs, warns, {}
    if not INT_RE.match(tM):
        errs.append(f"M not integer: '{tM}'")
        return errs, warns, {}
    M = int(tM)
    if not (0 <= M <= 5000):
        errs.append(f"M={M} out of [0, 5000]")

    seen_edges = set()
    adj = [[] for _ in range(N + 1)]
    indeg = [0] * (N + 1)
    for e in range(M):
        tu, tv = nxt(f"u_{e}"), nxt(f"v_{e}")
        if None in (tu, tv):
            return errs, warns, {}
        if not (INT_RE.match(tu) and INT_RE.match(tv)):
            errs.append(f"Edge {e} non-int: {tu} {tv}")
            continue
        u, v = int(tu), int(tv)
        if not (1 <= u <= N and 1 <= v <= N):
            errs.append(f"Edge ({u},{v}) out of [1, {N}]")
            continue
        if u == v:
            errs.append(f"Self-loop ({u},{v})")
        if (u, v) in seen_edges:
            errs.append(f"Duplicate directed edge ({u},{v})")
        seen_edges.add((u, v))
        adj[u].append(v)
        indeg[v] += 1

    # Check acyclicity via Kahn's algorithm
    q = deque(i for i in range(1, N + 1) if indeg[i] == 0)
    vis_cnt = 0
    topo = []
    while q:
        u = q.popleft()
        vis_cnt += 1
        topo.append(u)
        for v in adj[u]:
            indeg[v] -= 1
            if indeg[v] == 0:
                q.append(v)
    if vis_cnt != N:
        errs.append(f"Precedence graph has a cycle! (visited {vis_cnt}/{N})")

    l_arr = [0] * (N + 1)
    r_arr = [0] * (N + 1)
    for i in range(1, N + 1):
        tl, tr = nxt(f"l_{i}"), nxt(f"r_{i}")
        if None in (tl, tr):
            return errs, warns, {}
        if not (INT_RE.match(tl) and INT_RE.match(tr)):
            errs.append(f"Interval {i} non-int: {tl} {tr}")
            continue
        l_arr[i], r_arr[i] = int(tl), int(tr)
        if not (1 <= l_arr[i] <= r_arr[i] <= N):
            errs.append(f"Interval {i}: [{l_arr[i]}, {r_arr[i]}] violates 1 <= l <= r <= N")

    extra = None
    try:
        extra = next(it)
    except StopIteration:
        pass
    if extra is not None:
        errs.append(f"Extra trailing token(s) starting with '{extra}'")

    # Compute transitive closure comparable ratio & avg window span
    desc = [0] * (N + 1)
    for u in reversed(topo):
        m = 0
        for v in adj[u]:
            m |= (1 << v) | desc[v]
        desc[u] = m
    comp_pairs = sum(desc[u].bit_count() for u in range(1, N + 1))
    tot_pairs = N * (N - 1) // 2 if N > 1 else 1
    comp_ratio = comp_pairs / tot_pairs if N > 1 else 1.0
    avg_win = sum(r_arr[i] - l_arr[i] + 1 for i in range(1, N + 1)) / (N * N)

    # Check if existing output in outputs/ is verified feasible by official_scorer.exe
    base = os.path.splitext(os.path.basename(path))[0]
    out_path = os.path.join(out_dir, f"{base}.out")
    feas_witness = False
    pts = None
    if os.path.exists(out_path):
        sc = subprocess.run([scorer_exe, path, out_path], stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True)
        if "valid: yes" in sc.stdout:
            feas_witness = True
            for ln in sc.stdout.splitlines():
                if ln.startswith("points:"):
                    pts = float(ln.split(":")[1].strip())

    if not feas_witness:
        warns.append("No verified feasible witness .out found yet in outputs/")

    stats = {
        "N": N, "L0": L0, "B": B, "M": M,
        "dag_comp_ratio": comp_ratio,
        "avg_rel_win": avg_win,
        "feas_witness": feas_witness,
        "v4_pts": pts,
    }
    return errs, warns, stats

def main():
    import argparse
    ap = argparse.ArgumentParser()
    ap.add_argument("--dir", default="tests")
    args = ap.parse_args()
    root = os.path.dirname(os.path.abspath(__file__))
    scorer = os.path.join(root, "official_scorer.exe")
    out_dir = os.path.join(root, "outputs")
    files = sorted(glob.glob(os.path.join(root, args.dir, "*.in")))

    any_err = False
    print(f"{'File':36s} | {'N':3s} | {'M':4s} | {'DAG%':5s} | {'Win%':5s} | {'Witness':7s} | {'Status'}")
    print("-" * 92)
    for fp in files:
        name = os.path.basename(fp)
        errs, warns, st = validate_file(fp, scorer, out_dir)
        if errs:
            any_err = True
            status = "INVALID: " + "; ".join(errs[:3])
        elif warns:
            status = "WARN: " + "; ".join(warns)
        else:
            status = "PASS (100% compliant)"
        print(
            f"{name:36s} | {st.get('N',0):3d} | {st.get('M',0):4d} | "
            f"{st.get('dag_comp_ratio',0)*100:4.1f}% | {st.get('avg_rel_win',0)*100:4.1f}% | "
            f"{'YES' if st.get('feas_witness') else 'NO':7s} | {status}"
        )

    print("-" * 92)
    print("Hard constraint errors found:", any_err)

if __name__ == "__main__":
    main()
