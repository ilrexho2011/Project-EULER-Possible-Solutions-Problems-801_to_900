#include <algorithm>
#include <chrono>
#include <cstdint>
#include <iostream>
#include <stdexcept>

using i64 = std::int64_t;
using i128 = __int128_t;

// __int128 shmang tejmbushjen ne shumezimet modulare.
i64 mul_mod(i64 a, i64 b, i64 mod) {
    return static_cast<i64>((static_cast<i128>(a) * b) % mod);
}

i64 pow_mod(i64 base, i64 exponent, i64 mod) {
    if (mod == 1) return 0;
    i64 result = 1;
    base %= mod;
    while (exponent > 0) {
        if (exponent & 1) result = mul_mod(result, base, mod);
        base = mul_mod(base, base, mod);
        exponent >>= 1;
    }
    return result;
}

i64 totient(i64 n) {
    i64 phi = n;
    i64 remaining = n;
    for (i64 p = 2; p <= remaining / p; p += (p == 2 ? 1 : 2)) {
        if (remaining % p == 0) {
            phi = (phi / p) * (p - 1);
            do {
                remaining /= p;
            } while (remaining % p == 0);
        }
    }
    if (remaining > 1) phi = (phi / remaining) * (remaining - 1);
    return phi;
}

i64 inverse_mod(i64 value, i64 mod) {
    // Per modulin 1, Python pow(value, -1, 1) kthen 0.
    if (mod == 1) return 0;
    i128 r = mod, next_r = value % mod;
    i128 t = 0, next_t = 1;
    while (next_r != 0) {
        i128 quotient = r / next_r;
        i128 temp = r - quotient * next_r;
        r = next_r;
        next_r = temp;
        temp = t - quotient * next_t;
        t = next_t;
        next_t = temp;
    }
    if (r != 1) throw std::runtime_error("Inversi modular nuk ekziston.");
    t %= mod;
    if (t < 0) t += mod;
    return static_cast<i64>(t);
}

i64 eval_two_power_tower(i64 M, int depth) {
    if (depth == 1) return 2;
    if (M <= 2) return 0;

    const i64 phi = totient(M);
    i64 a = 1;
    i64 phi2 = phi;
    // a = 2 ne fuqine e eksponentit te faktorit 2 ne phi.
    while (phi2 % 2 == 0) {
        a *= 2;
        phi2 /= 2;
    }

    const i64 r = eval_two_power_tower(phi2, std::max(-1, depth - 1));
    i64 r2;
    if (depth == 1) r2 = 2;
    else if (depth == 2) r2 = 4;
    else if (depth == 3) r2 = 16;
    else if (depth == 4) r2 = 65536;
    else r2 = 0;

    const i64 term1 = mul_mod(mul_mod(phi2, r2, phi), inverse_mod(phi2, a), phi);
    const i64 term2 = mul_mod(mul_mod(a, r, phi), inverse_mod(a, phi2), phi);
    const i64 x = static_cast<i64>((static_cast<i128>(term1) + term2) % phi);
    return pow_mod(2, x, M);
}

int main() {
    const auto start_time = std::chrono::steady_clock::now();
    std::cout << eval_two_power_tower(1000000000000000LL, -1) - 3 << '\n';
    const auto end_time = std::chrono::steady_clock::now();
    std::cout << std::chrono::duration<double>(end_time - start_time).count() << '\n';
    return 0;
}
