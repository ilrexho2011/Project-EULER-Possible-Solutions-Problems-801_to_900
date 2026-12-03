def f(u, v): 
    # (10*a+b)*u=(10**n*b+a)*v
    # (10*u-v)*a=(10**n*v-u)*b
    if(10*v-u<0): 
        # for i in range(1000): 
        #     a, b = v-10**i*u, u-10*v
        #     if(a<0): 
        #         return 0
        #     a, b = a//gcd(a, b), b//gcd(a, b)
        #     if(0<=b<10 and 0<=a<10**i): 
        #         return 10**i*b+a
        return 0
    curmin = set()
    for k in range(1, 10): 
        if((10*v-u)%k==0): 
            x = (10*v-u)//k
            if(u>x): 
                for i in range(1000): 
                    if((10**(i+1)-1)*v%x==0): 
                        if((10**i*u-v)//x<10**i): 
                            curmin.add((i+1, v, x))
                            break
                        else: 
                            break
            else: 
                den = x//gcd(v, x)
                if(gcd(den, 10)==1): 
                    curmin.add((ord(den), v, x))
    if(len(curmin)==0): 
        return 0
    k, v, x = min(curmin, key=lambda a: a[0]+log10(a[1]/a[2]))
    return ((pow(10, k, mod)-1)*v*pow(x, -1, mod))%mod
mod = 10**9+7
def g(n): 
    counter = 0
    for i in range(1, n+1): 
        for j in range(1, n+1): 
            if(gcd(i, j)==1): 
                counter+=f(i**3, j**3)
                counter%=mod
    return counter%(10**9+7)
print(g(200))
