from sympy import primitive_root, sieve, totient
from tqdm import tqdm

from lib.utils import increment


# https://cp-algorithms.com/algebra/fft.html
def ntt(a, invert, root, mod, msize: int):
    n = len(a)
    assert msize&(msize-1) == 0
    assert n&(n-1) == 0 and n <= msize
    j = 0
    for i in range(1, n):
        b = n >> 1
        while j & b != 0:
            j ^= b
            b >>= 1
        j ^= b

        if i < j:
            a[i], a[j] = a[j], a[i]

    le = 2
    e = 1
    lsize = msize.bit_length() - 1
    while le <= n:
        if invert:
            wl = pow(root, -1, M)
        else:
            wl = root

        for _ in range(lsize - e):
            wl = (wl*wl) % M

        h = le//2

        for i in range(0, n, le):
            w = 1
            for j in range(h):
                u, v = a[i+j], (a[i+j+h] * w) % mod
                a[i+j] = (u+v) % mod
                a[i+j+h] = (u-v) % mod

                w *= wl
                w %= mod

        # print(f"Now we {a}")

        e += 1
        le *= 2

    if invert:
        n1 = pow(n, -1, mod)
        for i in range(len(a)):
            a[i] = (a[i] * n1) % mod

M = 998244353
L = 2**23
assert (M-1) % L == 0
c = (M-1)//L
r = pow(3, c, M)

N = 10000
p = list(sieve.primerange(1,2*N+2))[1:]
A = dict()

# (n, totient(n), i)
to_process = [(1, 1, 0)]

while len(to_process) > 0:
    z = to_process.pop()
    n, tn, i = z
    curp = p[i]

    if i < len(p) - 1:
        if tn*(curp-1) <= 2*N:
            to_process.append((n,tn,i+1))
        else:
            to_process.append((n,tn,len(p)-1))
    else:
        if n != 1:
            increment(A, tn//2, 1)
            # A.append((n,tn//2))
        # print(z)
    
    if n % curp == 0 and tn*curp <= 2*N:
        to_process.append((n*curp,tn*curp,i))
    elif n % curp != 0 and tn*(curp-1) <= 2*N:
        to_process.append((n*curp,tn*(curp-1),i))

# 1/0
# print(A)
#  3, 5, 7, 9, 11, 15
D = dict()
for t, v in A.items():
    increment(D, t, v)
    while t*2 <= N:
        t *= 2
        increment(D, t, v)

increment(D,1,1)
increment(D,2,1)
# print(D)

# print(N)
z = 2**(N.bit_length()+1)
# print(z)

a = [0 for _ in range(z)]
a[0] = 1
# print(a)

# modifies a
def mult(a, b):
    l = len(a)
    assert len(b) == l
    ntt(a, False, r, M, L)
    ntt(b, False, r, M, L)

    c = [a[i]*b[i] % M for i in range(l)]

    ntt(a, True, r, M, L)
    ntt(b, True, r, M, L)
    ntt(c, True, r, M, L)
    return c

for k, p in tqdm(D.items()):

    if p > 5:
        b = [0 for _ in range(z)]
        t = 0
        q = 1
        i = 0
        while t <= N:
            b[t] = q
            t += k
            q = (q * (p+i) * pow(i+1, -1, M)) % M
            i += 1

        # print(f"{a} times {b} = ")

        a = mult(a, b)
        for i in range(N+1, len(a)):
            a[i] = 0
    else:
        for _ in range(p):
            for i in range(N+1-k):
                a[i+k] += a[i]

    # print(a)

w = [a[:(N+1)], [0 for i in range(N+1)]]
q = 2
# print(w)
while q <= N:
    for i in range(N-q+1):
        w[1][i+q] += w[0][i]
        w[0][i+q] += w[1][i]

    q *= 2

print((w[0][N] + w[1][N-1]) % M)
