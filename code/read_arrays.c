void read_ints(int *a, int n, size_t capacity) {
    if (n < 0 || (size_t)n > capacity) exit(1);
    for (int i = 0; i < n; ++i) a[i] = read_int();
}

void read_lls(long long *a, int n, size_t capacity) {
    if (n < 0 || (size_t)n > capacity) exit(1);
    for (int i = 0; i < n; ++i) a[i] = read_ll();
}

void read_doubles(double *a, int n, size_t capacity) {
    if (n < 0 || (size_t)n > capacity) exit(1);
    for (int i = 0; i < n; ++i) a[i] = read_double();
}
