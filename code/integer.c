#include <limits.h>

unsigned long long abs_ull(long long a) {
    return a >= 0 ? (unsigned long long)a : 0ULL - (unsigned long long)a;
}

unsigned long long gcd(long long a, long long b) {
    unsigned long long x = abs_ull(a), y = abs_ull(b);
    while (y) { unsigned long long r = x % y; x = y; y = r; }
    return x;
}

unsigned long long lcm(long long a, long long b) {
    unsigned long long x = abs_ull(a), y = abs_ull(b);
    if (!x || !y) return 0;
    unsigned long long k = x / gcd(a, b);
    if (k > ULLONG_MAX / y) abort();
    return k * y;
}

long long int_pow(long long base, unsigned int exponent) {
    long long result = 1;
    while (exponent) {
        if (exponent & 1U) result = result * base;
        exponent >>= 1U;
        if (exponent) base = base * base;
    }
    return result;
}

long long factorial_basic(int n) {
    assert(n >= 0 && n <= 20);
    long long result = 1;
    for (int i = 2; i <= n; ++i) result *= i;
    return result;
}

bool is_prime(long long n) {
    if (n < 2) return false;
    if (n % 2 == 0) return n == 2;
    for (long long d = 3; d <= n / d; d += 2)
        if (n % d == 0) return false;
    return true;
}

unsigned long long mod_add(unsigned long long a,
                                              unsigned long long b,
                                              unsigned long long mod) {
    return a >= mod - b ? a - (mod - b) : a + b;
}

unsigned long long mod_mul(unsigned long long a,
                                              unsigned long long b,
                                              unsigned long long mod) {
    unsigned long long result = 0;
    while (b) {
        if (b & 1ULL) result = mod_add(result, a, mod);
        b >>= 1U;
        if (b) a = mod_add(a, a, mod);
    }
    return result;
}

long long mod_pow(long long base, unsigned long long exponent,
                                long long modulus) {
    assert(modulus > 0);
    unsigned long long mod = (unsigned long long)modulus;
    long long reduced = base % modulus;
    if (reduced < 0) reduced += modulus;
    unsigned long long x = (unsigned long long)reduced, result = 1ULL % mod;
    while (exponent) {
        if (exponent & 1ULL) result = mod_mul(result, x, mod);
        exponent >>= 1U;
        if (exponent) x = mod_mul(x, x, mod);
    }
    return (long long)result;
}
