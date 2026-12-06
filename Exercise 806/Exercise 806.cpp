#include <cstdint>
#include <map>
#include <vector>
#include <tuple>
#include <iostream>

using namespace std;

// ********** START COMMON BOILERPLATE **********
// (parts of my personal euler.h file that are needed for the code to compile)

typedef uint64_t uxint;
typedef int64_t xint;

#define DECLARE_MOD(X)                          \
  const int MOD = X;                            \
  typedef ModGen<MOD> Mod;                      \
  template <class T> Mod mod(T i) { return mod<MOD, T>(i); }      \
  Mod nomod(int i) { return nomod<Mod>(i); }

template<int P>
class ModGen {
public:
  ModGen(const ModGen& mod) : value_(mod.value_) {}
  ModGen() : value_(0) {}

  inline ModGen& operator+=(ModGen other) {
    if (value_ >= P - other.value_) value_ -= P;  // to avoid overflow when P = 2 * 10^9
    value_ += other.value_;
    return *this;
  }
  inline ModGen& operator-=(ModGen other) {
    value_ -= other.value_;
    int value_mod = value_ + P;
    if (value_ < 0) value_ = value_mod;
    return *this;
  }
  inline ModGen& operator*=(ModGen other) {
    value_ = static_cast<int>(static_cast<uxint>(unsigned(value_)) * unsigned(other.value_) % P);
    return *this;
  }
  inline int value() const { return value_; };

  inline ModGen operator-() const {
    ModGen result(-value_);
    result.clip();
    return result;
  }

  inline ModGen& operator=(ModGen other) {
    this->value_ = other.value_;
    return *this;
  }

private:
  inline explicit ModGen(int value) : value_(value) {}

  inline void clip() {
    if (value_ < 0) value_ += P;
    if (value_ >= P) value_ -= P;
  }

  int value_;

  template<int Q, class T>
  friend ModGen<Q> mod(T x, ModGen<Q> unused);
  template<int Q>
  friend ModGen<Q> nmod(int value);
  template<typename T>
  friend T nomod(int x);
};

template<int P>
std::ostream& operator<<(std::ostream& os, ModGen<P> mod) {
  return os << mod.value();
}

template<int P>
inline bool operator==(ModGen<P> a, ModGen<P> b) {
  return a.value() == b.value();
}
template<int P>
inline ModGen<P> operator+(ModGen<P> a, ModGen<P> b) {
  a += b;
  return a;
}
template<int P>
inline ModGen<P> operator-(ModGen<P> a, ModGen<P> b) {
  a -= b;
  return a;
}
template<int P>
inline ModGen<P> operator*(ModGen<P> a, ModGen<P> b) {
  a *= b;
  return a;
}

template<typename T>
inline T nomod(int x) {
  return T(x);
}

template<int P>
inline ModGen<P> nmod(int value) {
  return ModGen<P>(value >= 0 ? value : value + P);
}

// The unused parameter is to facilitate type deduction
template<int P, class T>
inline ModGen<P> mod(T x, ModGen<P> unused = ModGen<P>(0)) {
  return nmod<P>(int(x % P));
}

template<typename T>
T poweriter(const T& m, xint n) {
  if (n == 0) return nomod<T>(1);
  T mm = m;
  T product = n & 1 ? m : nomod<T>(1);
  for (uxint mask = 2; mask <= n; mask <<= 1) {
    // The second multiplication in this loop iteration and the first
    // in the next iteration do not share a data dependency, so the
    // CPU can execute them in parallel.
    mm *= mm;
    if (n & mask) product *= mm;
  }
  return product;
}

template<int P>
ModGen<P> inversep(ModGen<P> n) {
  return poweriter(n, P-2);
}

template<int T>
vector<ModGen<T>> GetFactorials(int n) {
  ModGen<T> value = nomod<ModGen<T>>(1);
  vector<ModGen<T>> result;
  result.reserve(n+1);
  result.push_back(value);
  for (int i = 1; i <= n; ++i) {
    value *= nomod<ModGen<T>>(i);
    result.push_back(value);
  }
  return result;
}

template<int T>
vector<ModGen<T>> GetInverseFactorials(const vector<ModGen<T>>& factorials) {
  vector<ModGen<T>> result = { inversep(factorials.back()) };
  for (int i = int(factorials.size()-1); i > 0; --i) {
    result.push_back(result.back() * mod<T>(i));
  }
  reverse(result.begin(), result.end());
  return result;
}

// ********** END COMMON BOILERPLATE **********

DECLARE_MOD(1'000'000'007)

constexpr int N = 100'000;

// All triples (a, b, c) such that:
// 1. a  +  b  +  c = N
// 2. a xor b xor c = 0
// 3. a  or b  or c = N/2
map<std::array<int, 3>, int> GetStates() {
  vector<std::array<int, 3>> states = {{0, 0, 0}}, newstates;
  for (int i = 1; i < 30; ++i)
    if (N & (1 << i)) {
      newstates.clear();
      int bit = 1 << (i-1);
      for (auto [a, b, c] : states) {
        newstates.push_back({a, b | bit, c | bit});
        newstates.push_back({a | bit, b, c | bit});
        newstates.push_back({a | bit, b | bit, c});
      }
      states.swap(newstates);
    }
  map<std::array<int, 3>, int> result;
  for (auto state : states) {
    std::sort(state.begin(), state.end());
    ++result[state];
  }
  return result;
}

auto facts = GetFactorials<MOD>(N);
auto invfacts = GetInverseFactorials(facts);

// Computes [x^A y^B z^C] 1/(1 - [x^2 + y^2 + z^2 + 2xyz])
Mod ComputeDElement(int A, int B, int C) {
  if (A < 0 || B < 0 || C < 0) return nomod(0);
  int parity = A & 1;
  if ((B & 1) != parity) return nomod(0);
  if ((C & 1) != parity) return nomod(0);
  Mod sum = nomod(0);
  Mod p2 = nomod(1 << parity);
  for (int m = parity; m <= A && m <= B && m <= C; m += 2, p2 *= nomod(4)) {
    int a = (A - m) / 2;
    int b = (B - m) / 2;
    int c = (C - m) / 2;
    sum += facts[m + a + b + c] * invfacts[m] * invfacts[a] * invfacts[b] * invfacts[c] * p2;
  }
  return sum;
}

// Computes [x^A y^B z^C] 2(x+1)(y+1)(z+1)/(1 - [x^2 + y^2 + z^2 + 2xyz])
Mod ABCFromCompute(int a, int b, int c) {
  Mod sum = nomod(0);
  for (int da = 0; da <= 1; ++da)
    for (int db = 0; db <= 1; ++db)
      for (int dc = 0; dc <= 1; ++dc)
        sum += ComputeDElement(a - da, b - db, c - dc);
  return sum * nomod(2);
}

int main() {
  Mod count3 = nomod(0);
  for (const auto& [state, count] : GetStates()) {
    auto [a, b, c] = state;
    count3 += ABCFromCompute(a, b, c) * nomod(count);
  }
  Mod sum = count3 * (poweriter(nomod(2), N) - nomod(1)) * inversep(nomod(6));
  cout << sum << endl;

  return 0;
}
