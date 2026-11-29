import numpy as np
import time

DIM = 4096

A = np.random.randn(DIM, DIM).astype(np.float32)
B = np.random.randn(DIM, DIM).astype(np.float32)
C = np.empty((DIM, DIM), dtype=np.float32) 

# warmup
for _ in range (30):
    start = time.perf_counter()
    # matmul is 2N * N * N ops
    np.matmul(A, B, out=C)
    end = time.perf_counter()
    print(f"{(2 * DIM**3) / (end - start) / 10**9:.5f} GFLOP/s")

# numpy uses the AMX instruction set: https://github.com/corsix/amx

# TODO: calulate from fp32 intructions: Max 1.6 GFLOP/s 
