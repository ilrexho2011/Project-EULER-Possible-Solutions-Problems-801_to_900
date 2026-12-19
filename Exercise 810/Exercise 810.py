def gen_odd_xor(L):
    if len(L) == 1:
        yield L[0]
    else:
        x = L[0]
        for y in gen_odd_xor(L[1:]):
            yield y
            yield x^y
            
def gen_trunc_multiples(n, maxdeg):
    maxpow = 1 << (maxdeg-1)
    npow = n
    L = []
    while npow < maxpow:
        L.append(npow)
        npow <<= 1
    L.append(n>>1)
    return gen_odd_xor(L)
        
def xor_primes_recursive(deg):
    sieve = [True] * (1<<(deg-1))
    for p in range(3, 1<<((deg+1)//2), 2):
        if sieve[p>>1]:
            for n in gen_trunc_multiples(p, deg):
                sieve[n] = False
            sieve[p>>1] = True
    return [2] + [2*n+1 for n in range(1, 1<<(deg-1)) if sieve[n]]

def xor_primes_gray(deg):
    sieve = [True] * (1<<(deg-1))
    for p in range(3, 1<<((deg+1)//2), 2):
        if sieve[p>>1]:
            n = p >> 1
            for i in range(1, 1<<(deg-p.bit_length())):
                n ^= (p<<((i&-i).bit_length()-1))
                sieve[n] = False
    return [2] + [2*n+1 for n in range(1, 1<<(deg-1)) if sieve[n]]
