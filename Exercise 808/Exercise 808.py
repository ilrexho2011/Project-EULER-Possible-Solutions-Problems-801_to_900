import time
import math

from sympy import sieve


def reversed_int(n):
    """
    >>> reversed_int( 12345 )
    54321
    >>> reversed_int( 12300 )
    321
    """
    return int( "".join( reversed( str(n) ) ) )


def solution( n, debug=0 ):
    cnt = 0
    result = 0
    for p in sieve:
        pp = p**2
        qq = reversed_int( pp )
        if qq == pp: continue
        q = math.isqrt(qq)
        if q**2 == qq:
           if q in sieve:
              cnt += 1
              result += pp  # also counting qq here would require bookkeeping and sorting
              if debug: print( cnt, p, pp, result )
              if cnt == n: break
    return result


if __name__ == "__main__":

   # run the doctest cases:
   print( ">>> doctest >>>" )
   import doctest
   doctest.testmod()
   print( "<<< doctest <<<" )

   start = time.perf_counter()
   result = solution( 50 )
   print( result, time.perf_counter() - start )  # 3807504276997394 12.788

   # keep the window open:
   input( "..." )  # activate/deactivate at will
