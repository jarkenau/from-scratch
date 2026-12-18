# Matmul

Compiled with `clang -O3 -mcpu=native matmul.c`.

`-mcpu=native` detect the processor architecture and optimize the code specifically for this machine.

## Results

M1 MacBook Air (A = `1024×2048` and B = `2048×1024`)

| Implementation | GFLOP/s |
| --- | --- |
| Naive triple loop | ~1.6 |
| Cache-aware loop order | ~24 |
| NumPy `np.matmul` | ~700 |
