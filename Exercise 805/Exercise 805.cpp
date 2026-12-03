#include <stdio.h>
#include <math.h>
#include <unordered_map>

using namespace std;

const int N = 200;
const int M = 1000000007;

int pw(long long n, int e, int m) {
    long long p = 1;
    while (e) {
    if (e&1) p = p*n%m;
      e >>= 1;
      n = n*n%m;
    }
    return p;
}

int phi(int n) {
  int d, t = 1;
  for (d = 2; d*d <= n; d++)
    if (n%d == 0) {
      n /= d;
      t *= d - 1;
      while (n%d == 0) n /= d, t *= d;
    }
  if (n > 1) t *= n - 1;
  return t;
}

int gcd(int a, int b) {
  while (a) {
    int r = b%a;
    b = a;
    a = r;
  }
  return b;
}

/*
  solve() function and some ideas are borrowed from here:
  https://cp-algorithms.com/algebra/discrete-log.html#improved-implementation
  It is C++. The rest is plain C.
*/

int solve(int a, int b, int m) {
  a %= m, b %= m;
  int n = sqrt(m) + 1;
  int an = 1;
  for (int i = 0; i < n; ++i)
    an = (an * 1ll * a) % m;
  unordered_map<int, int> vals;
  for (int q = 0, cur = b; q <= n; ++q) {
    vals[cur] = q;
    cur = (cur * 1ll * a) % m;
  }
  for (int p = 1, cur = 1; p <= n; ++p) {
    cur = (cur * 1ll * an) % m;
    if (vals.count(cur)) {
      int ans = n * p - vals[cur];
      return ans;
    }
  }
  return -1;
}

int n(int r, int q) {
  int d, b, l = 1e9, min = 0;
  if (r == 1) {
    for (b = 1; b <= q; b *= 10) ;
    if (b == q) return b;
  }
  if (10*q > r)
    for (d = 1; d < 10 && d <= (10*q - r)/r; d++) {
      int m = (10*q - r);
      m /= gcd(m, d);
      int c = q;
      int g = gcd(m, 10);
      if (c%g != 0) continue;
      c /= g;
      m /= g;
      c = 1LL*c*pw(r, phi(m) - 1, m)%m;
      if (g > 1) c = 1LL*c*pw(10/g, phi(m) - 1, m)%m;
      if (c == 0) continue;
      int e = solve(10, c, m);
      if (g > 1) e++;
      int P = pw(10, e, M);
      if (e < l) {
        l = e;
        min =(1LL*d*P%M + (1LL*r*P%M - q)*d%M*pw(10*q - r, M - 2, M)%M)%M;
      }
    }
  return min;
}

int main() {
  int u, v, t = 0;
  for (u = 1; u <= N; u++)
    for (v = 1; v <= N; v++)
      if (gcd(u, v) == 1)
        t = (t + n(u*u*u, v*v*v))%M;
  printf("%d\n", t);
}
