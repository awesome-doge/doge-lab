"""Compare real randomness with the public Yasmarang formula, 1,000,000 keys each.
usage: gcc -O3 toy.c -o toy && python3 stats.py"""
import os, subprocess, hashlib
import numpy as np
from scipy.stats import chi2

N = 1_000_000
real = np.frombuffer(os.urandom(32 * N), np.uint8)
formula = np.frombuffer(subprocess.run(["./toy", "dump", str(N)], capture_output=True).stdout, np.uint8)
for name, x in (("real", real), ("formula", formula)):
    c = np.bincount(x, minlength=256); p = c / c.sum()
    h = -(p * np.log2(p)).sum(); e = c.sum() / 256; k = ((c - e) ** 2 / e).sum()
    s = np.sort(x.reshape(-1, 32), 1); d = (np.diff(s, axis=1) != 0).sum(1) + 1
    print(f"{name:8s} entropy {h:.6f} bits/byte | chi2 {k:.1f} (df 255, p={chi2.sf(k, 255):.3f}) | "
          f"passes 'more than 4 distinct values': {(d > 4).mean():.0%}, fewest distinct {d.min()}")
# hashing cannot add starting points
keys = {formula[i * 32:i * 32 + 32].tobytes() for i in range(65536)}
print("starting points", len(keys), "-> after SHA-256", len({hashlib.sha256(k).digest() for k in keys}))
