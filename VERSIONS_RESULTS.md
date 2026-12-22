# Detailed Version-by-Version Test Results & Proven / Disproven Ledger

## 1. Proven High-ROI Mechanisms (Retained in `v12 → v16_ab`)
1. **19-Step Variable-Depth `Op 2` Chain Repair (`v12`, `+4.827` online)**: Combines interval rotations, equal-length block swaps, and (`v13`) cross-barrier shifted block swaps (`offset_try`), evaluating all prefixes against a fixed starting baseline and keeping a separate best terminal move (`last_step`) from the continuation step (`step`).
2. **Sinkhorn Row/Column Opportunity Pricing + Live Meeting Cost (`v13–v14`, `+1.367` online)**: `refresh_candidates()` every `0.25s` ranks top-16 incoming/outgoing candidate arcs by synergy minus live `min_meet_delta_cost` and 8-iteration Sinkhorn dual potentials.
3. **Recent Directed-Edge Frequency Bias (`v15`, `+0.0442/case` on 1,568-case ablation)**: Samples active route edges every `1,024` steps, quantizes frequency to `0..24` per `0.25s` window, and adds `0.4 * temp / 24` per unit frequency delta inside `Op 2` (acts as positive backbone-restoration pheromone).
4. **Multi-Cut Acceptance Threshold Compensation (`v15`, `+0.0304/case`)**: Adds `0.56 * temp * min(5.0, nominal_cuts / 4.0)` to negative `high` before `metro_accept`, creating an effective `2.8T` macro-move threshold acceptance window coupled with acceptance-rate feedback.
5. **Background Route Recombination without Resetting `st` (`v15` LCS `merge_gaps` `+0.0102/case` -> `v16_a` 2,048-Parent Zobrist Prefix-Set DAG DP `+0.0165/case`)**: Harvests compatible sub-routes across up to 2,048 sampled historical trajectories into `best_feas` without collapsing the active SA explorer `st`.
6. **Order-Preserving Window-Implied CSR Dependency Filtering + Odd Cache-Line Pitch + Non-Root Duplicate Fallback (`v16_b`, `+0.0243/case`, `1.201x` pure speed)**: Any reduced precedence arc `u -> v` with `r[u] <= l[v]` is already enforced by per-slot windows; skipping those `91.03%` arcs in move scans + `edge_pitch = ((N+8)&~15)+8` + `Op 2` non-root untried fallback (`tailrank`) yields superlinear gain (`+0.0312` combined vs `+0.010` each alone) and pushed 5 online tests (`#01, #13, #19, #21, #22`) to all-time highs.
7. **Fast-Bailout Narrow-Window Rolling 64-Bit Frontier DP + `__int128_t` Concave-Tangent Certificate (`v16_a` / `v16_ab`)**: Certifies exact global optima (`36/36` on 18 certified benchmarks) and solves Hall-pocket / narrow-window graphs (`avg_adj_deg <= 54`) without taxing non-certifiable medium/large graphs.

---

## 2. Empirically Disproven Ideas (DO NOT REPEAT in Cloud Experiments!)
All items below were tested in paired, same-core `4.68 s` experiments (`v15/README.md`, `v16_a/README.md`, `v16_b/README.md`) and failed or regressed:
- **Uncapping 36-slot forward rotation limit in `Op 2`**: `-0.01705` (`[-0.0312, -0.0041]`, 234 cases).
- **Slashing `Op 2` scan width / candidate depth (`widthPilot`)**: `-0.06029` despite `2.32x` raw speed.
- **Dropping currently connected edges from `cand_out`/`cand_in`**: `-0.20676` (`34.33%` of winning chain endings restore broken edges!).
- **Naive multi-start time splitting (`2×2.34s` or `4×1.17s`)**: `-0.00684` and `-0.05339`.
- **Coupled 2-replica parallel tempering (`cross` / `load0` / `duet0` in `v16_a`)**: `-0.00477`, `-0.00217`, `-0.00481` (halving per-chain time outweighs replica exchange when 2,048-parent trajectory reservoir already captures cross-time diversity!).
- **Non-adjacent Antichain-LAP (`lap` in `v16_a`)**: `-0.01044 [-0.0248, +0.0032]` on 98 cases.
- **Large infeasible budget excursions (`C > 1.008 B`)**: `-0.036` to `-0.038` on razor-budget cases.
- **Decoupling / removing `heat` from `Op 2` exit or `high < 0` extension (`true01` in `v16_b`)**: `-0.02060`, `-0.02025`, `-0.03785` (`heat` inside `high` and exit acceptance is essential to backbone closure!).
- **`p(1-p)` cut focusing / fail-streak penalty in `pick_weak_cut` (`memory01` `m3/m4` in `v16_b`)**: `-0.02113`, `-0.01862`.
- **Quality-weighted EMA + elite anti-pheromone (`memory01` `m1/m2` in `v16_b`)**: `-0.00341`, `-0.00310`.
- **Root width-2 `Op 2` branching & `depth <= 1` `offset_try` (`breadth01` in `v16_b`)**: `+0.00118` (flat) and `-0.00815` / `-0.01450`.
- **Overwriting active SA `st` with `merge_gaps` child**: `-0.00319` (`-0.0228` on `>48`).
- **Mid-run reset `st = best_feas` + reheat**: `-0.01532`.
- **Single-node `gap_dp`, `optimize_slots_exact_dp`, `run_vnd_polish`**: Removing all three saved `~6.0 KB` CRLF and improved score `+0.00390` (`gap_dp` alone hurt by `-0.00452`).

---

## 3. Local Holdout Progression Across Major Releases
- **`v12 vs v11`**: Fresh 100 `+24.897` (`84/14/2`), Alt 48 `+10.811` (`44/4/0`), Orig 56×5 `+10.167` (`40/4/12`) -> Online **`906.032 → 910.859 (+4.827)`**.
- **`v13 vs v12`**: Fresh 100 `+6.528 [+3.525, +9.782]`, Alt 96 `+2.982 [+1.249, +4.781]`, Orig 56×5 `+2.056 [+1.251, +2.947]` -> Online **`910.859 → 911.734 (+0.875)`**.
- **`v14 vs v13`**: Fresh 100 `+7.962 [+5.006, +11.407]`, Alt 96 `+3.226 [+1.507, +5.310]`, Orig 56×5 `+2.435 [+1.444, +3.541]` -> Online **`911.734 → 912.226 (+0.492)`**.
- **`v15 vs v14`**: Fresh 100 `+7.1834 [+3.6846, +11.3469]`, Alt 96 `+6.0023 [+4.1579, +8.1564]`, Orig 56×5 `+1.9926 [+1.0159, +3.1402]` (252 total **`+15.1783`**, 181/53/18) -> Online **`912.226 → 913.101 (+0.875)`**.
- **`v16_a vs v15`**: 252 holdouts **`+4.8467`** (`+0.01923 [+0.0110, +0.0280]`, 146/85/21, certified optima `36/36`).
- **`v16_b vs v15`**: 252 holdouts **`+6.1304`** (`+0.02433 [+0.0131, +0.0366]`, 140/92/20) -> Online probe `#403142984` `913.041` (12/12/1, **5 new all-time test records**, envelope **`913.487`**).
- **`v16_ab (`ab_fast_exact`) vs `v15 / v16_a / v16_b`**:
  - 196-case 6-way dev shoot-out: `+0.02503/case` over `v15`, `+0.02178/case` over `v16_a`, `+0.00668/case` over `v16_b` (`18/18` certified optima).
  - **252-case 4-way post-freeze holdout (`versions/v16_ab/README.md`)**:
    - vs `v15`: **`+6.51011 [+3.88112, +9.36981]`** (`+0.02583/case [+0.01611, +0.03580]`, `164/68/20`; `<30` `+0.01501`, `30–48` `+0.02227`, `>48` `+0.04447`, all 95% CIs strictly positive!)
    - vs `v16_a`: **`+4.07685 [+1.96580, +6.39121]`** (`+0.01618/case [+0.00807, +0.02471]`, `142/85/25`)
    - vs `v16_b`: **`+2.37435 [+0.10966, +4.57603]`** (`+0.00942/case [+0.00042, +0.01797]`, `152/83/17`)
    - Certified optima **`36/36` (100%)** vs `v15` `27/36` & `v16_b` `26/36`; max CPU `4.71875 s`, peak memory `67.34 MiB`, packed size `60,308 B` LF / `60,714 B` CRLF.
  - **Codeforces Online Submission (`#403146809`, Promoted to Root `solver.cpp` / `solver_submit.cpp`)**: **`913.481` pts** (exact **`913.482380`**, `+0.3815` over `v15` with `17 W / 7 L / 1 T`, `+0.4408` over `v16_b` with `15 W / 8 L / 2 T`; **11 new all-time test records** `#02/#03/#04/#08/#09/#11/#12/#17/#19/#23/#25`, `#20` certified exact optimum in **`46 ms`**, cumulative envelope **`913.751036`**).
