void read_ints(int *a, int n, size_t capacity) {
    assert(n >= 0 && (size_t)n <= capacity);
    for (int i = 0; i < n; ++i) if (scanf("%d", &a[i]) != 1) exit(1);
}

void read_lls(long long *a, int n, size_t capacity) {
    assert(n >= 0 && (size_t)n <= capacity);
    for (int i = 0; i < n; ++i) if (scanf("%lld", &a[i]) != 1) exit(1);
}

void read_doubles(double *a, int n, size_t capacity) {
    assert(n >= 0 && (size_t)n <= capacity);
    for (int i = 0; i < n; ++i) if (scanf("%lf", &a[i]) != 1) exit(1);
}
