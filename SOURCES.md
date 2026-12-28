# Inputs and replay

- Xu's [signed potentials](https://github.com/kryptonite309/binary-lcs-signed-potentials/tree/110d725f6637d9dcedd79112ae31becc4fd04e78) supply the signed seed and method. [c81675.i32](https://github.com/kryptonite309/binary-lcs-signed-potentials/releases/download/v1.0/c81675.i32) has 1,062,312,928 bytes. Its SHA-256 is f7dcdd058d05567103877775874323b407bc53628e79f2d6c57f0f44681a2dd0.
- The [signed construction](https://github.com/SonnyChecksIn/chvatal-sankoff-31a-signed-rescaled/tree/6419fd312bf037b54d4cc696ea77e01eb9d6adef) supplies the identical signed.i64 and the baseline parameters in base.txt. See witness.sha256. [Comparison PR](https://github.com/teorth/optimizationproblems/pull/1617).

The previous witness batch4.i64 has SHA-256 057846ce9a3e221f9d47f4f52b276866bf336598d97beb83647a8d4f5b819855. All prior reconstruction steps from the public seed are included.

Run in a writable disk-backed directory on little-endian Linux with Python 3.11+, g++ C++17, OpenMP, at least 9 GiB free RAM and 6 GiB extra disk beyond the input. Use one command with the best available input. The driver recognizes its SHA-256 regardless of filename. It only generates the subsequent stages and runs both proof programs on the last witness.

```sh
OMP_NUM_THREADS=16 python3 -BISOWerror verify.py /path/to/batch4.i64
OMP_NUM_THREADS=16 python3 -BISOWerror verify.py /path/to/signed.i64
OMP_NUM_THREADS=16 python3 -BISOWerror verify.py /path/to/c81675.i32
```

The logs cover 202 additional sweeps. Both direct integer checks and both excessive-price tests were run on the resulting batch12.i64. See witness.sha256. To retain the reconstructed final table, set KEEP_TABLE to a new filename with 2 GiB of extra disk available. Setting DIRECT_SWEEPS=1 uses stride.cpp to reconstruct all accelerated stages, comparing the mass logs and every table hash. No search dependencies are needed.
