# Binary Chvátal–Sankoff Upper Bound ($C_{31a} < 0.816709446515715$)

Sonny (`GoCheckYourself.org`) · 28 December 2026 · Unrefereed

A strict upper bound on the binary Chvátal–Sankoff constant $\gamma_2 = C_{31a}$:

$$
C_{31a} < \frac{816709446515715}{10^{15}} = 0.816709446515715^*
$$

This improves on Jiarui Xu's signed-potential bound `[Xu2026-31a-signed]` ($< 0.81674708517119^*$) by $> 3.7638 \times 10^{-5}$ and on `[Son2026-31a-signed-stride]` (`0.816737906894523*`) by $> 2.8460 \times 10^{-5}$.

Starting from `signed.i64` (regenerated from Xu's public seed `c81675.i32`), 17 deterministic integer sweep stages (including 202 additional sweeps and 8 joint price fits beyond `jump.i64`, with accelerated transition-cached sweeps in `cached.cpp` cross-checked byte-for-byte against `stride.cpp` in [comparison.log](comparison.log)) produce `batch12.i64` (`66,394,558` keys, `2,124,625,856` bytes, SHA-256 `7e413263e78ae9d937612a6fcf8aac47653f3443ac9e2547809f9e3c00acfdea`), paired with `prices.txt`.

Two integer C++17 checkers verify the final witness with zero floating-point arithmetic: `relative.cpp` (`531,221,232` swap-reduced tests at scale $10^{19}$, `min_mass = 10000000`, `min gap = 19584074343454323199`, `bad = 0`) and `ordered.cpp` (`1,062,312,928` outward-rounded signed 128-bit ordered inequalities at scale $10^{18}$, `0` tight), plus excessive-price controls rejected by both. Two exact integer logarithm series (`atanh` and $-\log(1-v)$) and an independent direct integer product check (`bracket.py`) all enclose the quotient strictly in `[0.816709446515714573, 0.816709446515714574]`. See [PROOF.md](PROOF.md). Marked `*` pending independent third-party replay.

## Verification and replay

Requirements: little-endian 64-bit Linux, Python 3.11+, `g++` (C++17 with `__int128_t` and OpenMP), `>= 9 GiB` available RAM, and `>= 6 GiB` free disk beyond the input. Download Xu's public `1,062,312,928`-byte seed [`c81675.i32`](https://github.com/kryptonite309/binary-lcs-signed-potentials/releases/download/v1.0/c81675.i32) (SHA-256 `f7dcdd058d05567103877775874323b407bc53628e79f2d6c57f0f44681a2dd0`).

```sh
# 1. Verify repository digests and exact rational log / product enclosures (no seed needed)
sha256sum --strict -c SHA256SUMS.txt
python3 -B -I -S -O -W error verify.py --summary
python3 -B -I -S -O -W error bracket.py

# 2. Full 17-stage regeneration and dual integer replay (~7:47 wall, ~5.5 GiB peak RSS at 24 threads)
OMP_NUM_THREADS=24 python3 -B -I -S -O -W error verify.py /path/to/c81675.i32
```

(Pass `DIRECT_SWEEPS=1` to substitute `stride.cpp` for `cached.cpp` on stages 11–17; set `KEEP_TABLE=/path/to/batch12.i64` to keep the final table.)

## Provenance and disclosures

Credits, upstream commit SHAs, and checksums are listed in [SOURCES.md](SOURCES.md). Prepared using the GCY Standard AI-enabled workflow under Sonny's direction (GoCheckYourself.org); Sonny reviewed the claims, references, checksums, and verification outputs and takes responsibility for the submission.
