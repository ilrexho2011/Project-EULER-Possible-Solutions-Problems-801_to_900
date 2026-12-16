import timeit
from sympy import factorint

def totient(n):
    fm = factorint(n)
    phi = n
    for p in fm: phi = (phi//p)*(p-1)
    return phi

def eval_two_power_tower(M, depth):
    if depth==1: return 2
    if M <= 2: return 0
    phi = totient(M)
    fm = factorint(phi)
    a = pow(2, fm[2])
    phi2 = phi//a
    r = eval_two_power_tower(phi2, max(-1, depth-1))
    if depth == 1: r2 = 2
    elif depth == 2: r2 = 4
    elif depth == 3: r2 = 16
    elif depth == 4: r2 = 65536
    else: r2 = 0

    x = (phi2*r2*pow(phi2,-1,a)+a*r*pow(a,-1,phi2))%phi
    return pow(2, x, M)

start_time = timeit.default_timer()
print(eval_two_power_tower(10**15, -1)-3)
print(timeit.default_timer() - start_time)
