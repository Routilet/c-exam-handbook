void build_prefix_ints(const int *a, int n, long long *prefix,
                       size_t capacity) {
    if (n < 0 || (size_t)n >= capacity || !prefix || (n && !a))
        abort();
    prefix[0] = 0;
    for (int i = 0; i < n; ++i)
        prefix[i + 1] = prefix[i] + a[i];
}

long long prefix_range_sum(const long long *prefix, int begin, int end) {
    assert(begin >= 0 && end >= begin);
    return prefix[end] - prefix[begin];
}
