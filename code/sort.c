int cmp_int_asc(const void *pa, const void *pb) {
    int a = *(const int *)pa, b = *(const int *)pb;
    return (a > b) - (a < b);
}

void sort_ints(int *a, int n) {
    assert(n >= 0);
    if (n > 1) qsort(a, (size_t)n, sizeof(*a), cmp_int_asc);
}

int cmp_int_desc(const void *pa, const void *pb) {
    int a = *(const int *)pa, b = *(const int *)pb;
    return (a < b) - (a > b);
}

void sort_ints_desc(int *a, int n) {
    assert(n >= 0);
    if (n > 1) qsort(a, (size_t)n, sizeof(*a), cmp_int_desc);
}

int cmp_ll_asc(const void *pa, const void *pb) {
    long long a = *(const long long *)pa, b = *(const long long *)pb;
    return (a > b) - (a < b);
}

void sort_lls(long long *a, int n) {
    assert(n >= 0);
    if (n > 1) qsort(a, (size_t)n, sizeof(*a), cmp_ll_asc);
}

int cmp_ll_desc(const void *pa, const void *pb) {
    long long a = *(const long long *)pa, b = *(const long long *)pb;
    return (a < b) - (a > b);
}

void sort_lls_desc(long long *a, int n) {
    assert(n >= 0);
    if (n > 1) qsort(a, (size_t)n, sizeof(*a), cmp_ll_desc);
}

int cmp_double_asc(const void *pa, const void *pb) {
    double a = *(const double *)pa, b = *(const double *)pb;
    return (a > b) - (a < b);
}

void sort_doubles(double *a, int n) {
    assert(n >= 0);
    for (int i = 0; i < n; ++i) assert(isfinite(a[i]));
    if (n > 1) qsort(a, (size_t)n, sizeof(*a), cmp_double_asc);
}

int cmp_double_desc(const void *pa, const void *pb) {
    double a = *(const double *)pa, b = *(const double *)pb;
    return (a < b) - (a > b);
}

void sort_doubles_desc(double *a, int n) {
    assert(n >= 0);
    for (int i = 0; i < n; ++i) assert(isfinite(a[i]));
    if (n > 1) qsort(a, (size_t)n, sizeof(*a), cmp_double_desc);
}
