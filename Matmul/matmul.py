import numpy as np
import time
import os

# only use a single thread
os.environ["VECLIB_MAXIMUM_THREADS"] = "1"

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

# AMX has three regisers
#   X: 8 Registers of 64B
#   Y: 8 Registers of 64B
#   Z: 64x64B grid used for accumulation 

# fma32 takes a 16 element vector x from X register, same for Y
# computes the outer product and adds it to a tile 16x16 tile in Z
# z[i][j] += y[i] + x[j|

# that's 16x16 = 256 FMAs from a single instruction
# 256 FMAs * 2 = 512 FLOPs 

# 512 FLOP/instr * 1 intr/cyle * 3.2 * 10^9 cycles/s = ~1.5 TFLOP/s
# We currently reach ~880 GLOP/s so 60% of the max
