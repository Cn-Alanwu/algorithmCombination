#pragma once

#include <vector>
#include <algorithm>
#include <numeric>

namespace algo_combo {

// ============ 素数筛（埃氏筛） ============
inline std::vector<int> sieve(int n) {
    std::vector<bool> is_prime(n + 1, true);
    std::vector<int> primes;
    is_prime[0] = is_prime[1] = false;
    for (int i = 2; i <= n; ++i) {
        if (is_prime[i]) {
            primes.push_back(i);
            for (long long j = (long long)i * i; j <= n; j += i)
                is_prime[j] = false;
        }
    }
    return primes;
}

// ============ GCD 和 LCM ============
inline long long gcd(long long a, long long b) {
    return b == 0 ? a : gcd(b, a % b);
}
inline long long lcm(long long a, long long b) {
    return a / gcd(a, b) * b;
}

// ============ 快速幂取模 ============
inline long long modPow(long long a, long long b, long long mod) {
    long long res = 1;
    a %= mod;
    while (b) {
        if (b & 1) res = (res * a) % mod;
        a = (a * a) % mod;
        b >>= 1;
    }
    return res;
}

// ============ 模逆元（费马小定理，mod 为质数） ============
inline long long modInv(long long a, long long mod) {
    return modPow(a, mod - 2, mod);
}

// ============ 组合数取模（预处理阶乘 + 逆元） ============
class Combinatorics {
    std::vector<long long> fact, inv_fact;
    long long MOD;
public:
    Combinatorics(int n, long long mod) : MOD(mod) {
        fact.resize(n + 1);
        inv_fact.resize(n + 1);
        fact[0] = 1;
        for (int i = 1; i <= n; ++i)
            fact[i] = fact[i - 1] * i % MOD;
        inv_fact[n] = modPow(fact[n], MOD - 2, MOD);
        for (int i = n - 1; i >= 0; --i)
            inv_fact[i] = inv_fact[i + 1] * (i + 1) % MOD;
    }
    long long nCr(int n, int r) {
        if (r < 0 || r > n) return 0;
        return fact[n] * inv_fact[r] % MOD * inv_fact[n - r] % MOD;
    }
};

// ============ Lucas 定理（mod 为小质数时使用） ============
inline long long nCrLucas(long long n, long long r, long long mod) {
    if (r == 0) return 1;
    // 需要预处理小 mod 内的阶乘和逆元
    static std::vector<long long> fact, inv_fact;
    static long long cached_mod = 0;
    if (cached_mod != mod) {
        cached_mod = mod;
        fact.assign(mod, 1);
        inv_fact.assign(mod, 1);
        for (int i = 1; i < mod; ++i)
            fact[i] = fact[i - 1] * i % mod;
        inv_fact[mod - 1] = modPow(fact[mod - 1], mod - 2, mod);
        for (int i = (int)mod - 2; i >= 0; --i)
            inv_fact[i] = inv_fact[i + 1] * (i + 1) % mod;
    }
    auto C_mod = [&](long long n, long long r) -> long long {
        if (r > n) return 0;
        return fact[n] * inv_fact[r] % mod * inv_fact[n - r] % mod;
    };
    long long res = 1;
    while (n > 0 || r > 0) {
        long long ni = n % mod, ri = r % mod;
        if (ri > ni) return 0;
        res = res * C_mod(ni, ri) % mod;
        n /= mod; r /= mod;
    }
    return res;
}

} // namespace algo_combo
