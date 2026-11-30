void build_diff_ints(const int *a, int n,
                                        long long *difference, size_t capacity) {
    if (n < 0 || (size_t)n >= capacity)
        abort();
    for (int i = 0; i < n; ++i)
        difference[i] = (long long)a[i] - (i ? (long long)a[i-1] : 0);
    difference[n] = 0;
}

void diff_range_add(long long *difference, int n,
                                  int begin, int end, long long delta) {
    if (n < 0 || begin < 0 || begin > end || end > n)
        abort();
    if (begin == end) return;
    difference[begin] = difference[begin] + delta;
    difference[end] = difference[end] - delta;
}

void diff_to_lls(const long long *difference, int n,
                                    long long *out, size_t capacity) {
    if (n < 0 || (size_t)n > capacity)
        abort();
    long long current = 0;
    for (int i = 0; i < n; ++i) {
        current = current + difference[i];
        out[i] = current;
    }
}
