void sieve_primes(unsigned char *flags, int limit,
                                     size_t capacity) {
    if (limit < 0 || (size_t)limit >= capacity || !flags)
        abort();
    for (int i = 0; i <= limit; ++i) flags[i] = (i >= 2);
    for (int p = 2; p <= limit / p; ++p) if (flags[p]) {
        for (int j = p * p; j <= limit;) {
            flags[j] = 0;
            if (j > limit - p) break;
            j += p;
        }
    }
}
