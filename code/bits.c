int bit_get(unsigned long long x, int bit) {
    assert(bit >= 0 && bit < 64);
    return (int)((x >> bit) & 1ULL);
}

unsigned long long bit_set(unsigned long long x, int bit) {
    assert(bit >= 0 && bit < 64);
    return x | (1ULL << bit);
}

unsigned long long bit_clear(unsigned long long x, int bit) {
    assert(bit >= 0 && bit < 64);
    return x & ~(1ULL << bit);
}

unsigned long long bit_toggle(unsigned long long x, int bit) {
    assert(bit >= 0 && bit < 64);
    return x ^ (1ULL << bit);
}

int bit_count(unsigned long long x) {
    int count = 0;
    while (x) { x &= x - 1ULL; ++count; }
    return count;
}

bool is_power_of_two(unsigned long long x) {
    return x && !(x & (x - 1ULL));
}

int bit_lowest_set_index(unsigned long long x) {
    if (!x) return -1;
    int k = 0;
    while (!(x & 1ULL)) { x >>= 1U; ++k; }
    return k;
}

int bit_highest_set_index(unsigned long long x) {
    if (!x) return -1;
    int k = 0;
    while (x >>= 1U) ++k;
    return k;
}

unsigned long long bit_rotate_left(unsigned long long x, int count) {
    unsigned int n = (unsigned int)((count % 64 + 64) % 64);
    if (n == 0) return x;
    return (x << n) | (x >> (64U - n));
}
