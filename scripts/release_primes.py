#!/usr/bin/env python3
"""Generate fresh primes for the release PDF's Prime_Table.cpp."""

import random
from pathlib import Path

TABLE = Path(__file__).resolve().parents[1] / "templates" / "08-杂项" / "Prime_Table.cpp"
HEAD = "随机质数（每次发新 release 时由 GitHub Action 随机生成）："
# Deterministic for n < 3.18e23.
BASES = (2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37)


def is_prime(n):
    if n < 2:
        return False
    for p in BASES:
        if n % p == 0:
            return n == p
    d = n - 1
    s = 0
    while d % 2 == 0:
        d //= 2
        s += 1
    for a in BASES:
        x = pow(a, d, n)
        if x in (1, n - 1):
            continue
        for _ in range(s - 1):
            x = x * x % n
            if x == n - 1:
                break
        else:
            return False
    return True


def pick(lo, hi, count, rng):
    res = set()
    while len(res) < count:
        n = rng.randrange(lo | 1, hi + 1, 2)
        if n not in res and is_prime(n):
            res.add(n)
    return sorted(res)


def make_block(rng):
    a = pick(1000, 2000, 10, rng)
    b = pick(10**9 - 10**6, 10**9 + 10**6, 4, rng)
    c = [pick(10**e, 10**e + 10**6, 1, rng)[0] for e in (16, 17, 18)]
    rows = [a, b, c[:2], c[2:]]
    lines = [", ".join(map(str, rows[0]))]
    lines += [", ".join(f"{n:,}".replace(",", "'") for n in row) for row in rows[1:]]
    return HEAD + "\n\n" + "\n\n".join(line + "。" for line in lines) + "\n\n"


def main():
    text = TABLE.read_text(encoding="utf-8")
    a = text.index("随机质数")
    b = text.index("1000 以内的质数：", a)
    block = make_block(random.SystemRandom())
    TABLE.write_text(text[:a] + block + text[b:], encoding="utf-8", newline="\n")
    print(block, end="")


if __name__ == "__main__":
    main()
