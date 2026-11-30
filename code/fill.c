void fill_ints(int *a, int n, int value, size_t capacity) {
    if (n < 0 || (size_t)n > capacity) abort();
    for (int i = 0; i < n; ++i) a[i] = value;
}

void copy_ints(int *dest, const int *src, int n, size_t capacity) {
    if (n < 0 || (size_t)n > capacity) abort();
    if (n) memmove(dest, src, (size_t)n * sizeof(*dest));
}

void fill_lls(long long *a, int n, long long value, size_t capacity) {
    if (n < 0 || (size_t)n > capacity) abort();
    for (int i = 0; i < n; ++i) a[i] = value;
}

void copy_lls(long long *dest, const long long *src, int n, size_t capacity) {
    if (n < 0 || (size_t)n > capacity) abort();
    if (n) memmove(dest, src, (size_t)n * sizeof(*dest));
}

void fill_doubles(double *a, int n, double value, size_t capacity) {
    if (n < 0 || (size_t)n > capacity) abort();
    for (int i = 0; i < n; ++i) a[i] = value;
}

void copy_doubles(double *dest, const double *src, int n, size_t capacity) {
    if (n < 0 || (size_t)n > capacity) abort();
    if (n) memmove(dest, src, (size_t)n * sizeof(*dest));
}
