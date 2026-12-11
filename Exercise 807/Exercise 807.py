def parallel(a, b, c, d, l, n):
    if n % 2 == 0:
        return f(1, a+b-1, c+d-1, 1, l, n)
    else:
        return f(1, a+b+d-2, c, 1, l, n)

def cross(a, b, c, d, l, n):
    return parallel(1, a-1, b+c, d, l+1, n)

def antiparallel(a, b, c, d, l, n):
    return parallel(1, d-1, c, a+b, -l, n)

# These methods reconfigure the circle so that B0 is where R0 was.

def parallel_rot(a, b, c, d, l, n):
    return parallel(c, b, a, d, -l, n)

def cross_rot(a, b, c, d, l, n):
    return cross(c, b, a, d, -l, n)

def antiparallel_rot(a, b, c, d, l, n):
    return antiparallel(b, a, d, c, -l, n)

@cache
def f(a, b, c, d, l, n):
    if n == 2:
        return 1 if l == 0 else 0

    # If the linking number is not less than the number of segments
    # we have left to draw, the ropes will always be linked.
    if abs(l) >= n:
        return 0

    ret = 0

    # The next point can go in the a+b region and produce P,
    # or in the c region and produce C,
    # or in the d region and produce A.
    for k in range(1, a+b+1):
        ret += parallel_rot(k, a+b+1-k, c, d, l, n-1)

    for k in range(1, c+1):
        ret += cross_rot(a+b, k, c+1-k, d, l-1, n-1)

    for k in range(1, d+1):
        ret += antiparallel_rot(a+b, c, k, d+1-k, l, n-1)

    return ret


def solve(n):
    # After 2 arrows are drawn there are 6 cases:
    # 1 where the arrows are crossed, 1 where they run parallel,
    # 1 where they run antiparallel, and the other 3 which are
    # mirror images.
    (a, b, c, d) = (1, 1, 1, 1)
    unlinked = 2*(cross(a, b, c, d, 1, 2*n-2) +
                  parallel(a, b, c, d, 0, 2*n-2) +
                  antiparallel(a, b, c, d, 0, 2*n-2))

    # With R0 fixed at 0, there are (2n-1)! ways for the other
    # points to be arranged around the circle.
    total = math.factorial(2*n-1)
    pUnlinked = round(unlinked / total, 10)
    print(f"{unlinked} / {total} = {pUnlinked}")


solve(80)
