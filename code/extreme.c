int min_ints(const int *a, int n) {
    assert(n > 0);
    int p = 0;
    for (int i = 1; i < n; ++i)
        if (a[i] < a[p]) p = i;
    return a[p];
}

int max_ints(const int *a, int n) {
    assert(n > 0);
    int p = 0;
    for (int i = 1; i < n; ++i)
        if (a[i] > a[p]) p = i;
    return a[p];
}

int argmin_ints(const int *a, int n) {
    assert(n > 0);
    int p = 0;
    for (int i = 1; i < n; ++i)
        if (a[i] < a[p]) p = i;
    return p;
}

int argmax_ints(const int *a, int n) {
    assert(n > 0);
    int p = 0;
    for (int i = 1; i < n; ++i)
        if (a[i] > a[p]) p = i;
    return p;
}

long long min_lls(const long long *a, int n) {
    assert(n > 0);
    int p = 0;
    for (int i = 1; i < n; ++i)
        if (a[i] < a[p]) p = i;
    return a[p];
}

long long max_lls(const long long *a, int n) {
    assert(n > 0);
    int p = 0;
    for (int i = 1; i < n; ++i)
        if (a[i] > a[p]) p = i;
    return a[p];
}

int argmin_lls(const long long *a, int n) {
    assert(n > 0);
    int p = 0;
    for (int i = 1; i < n; ++i)
        if (a[i] < a[p]) p = i;
    return p;
}

int argmax_lls(const long long *a, int n) {
    assert(n > 0);
    int p = 0;
    for (int i = 1; i < n; ++i)
        if (a[i] > a[p]) p = i;
    return p;
}

double min_doubles(const double *a, int n) {
    assert(n > 0);
    for (int i = 0; i < n; ++i) assert(isfinite(a[i]));
    int p = 0;
    for (int i = 1; i < n; ++i)
        if (a[i] < a[p]) p = i;
    return a[p];
}

double max_doubles(const double *a, int n) {
    assert(n > 0);
    for (int i = 0; i < n; ++i) assert(isfinite(a[i]));
    int p = 0;
    for (int i = 1; i < n; ++i)
        if (a[i] > a[p]) p = i;
    return a[p];
}

int argmin_doubles(const double *a, int n) {
    assert(n > 0);
    for (int i = 0; i < n; ++i) assert(isfinite(a[i]));
    int p = 0;
    for (int i = 1; i < n; ++i)
        if (a[i] < a[p]) p = i;
    return p;
}

int argmax_doubles(const double *a, int n) {
    assert(n > 0);
    for (int i = 0; i < n; ++i) assert(isfinite(a[i]));
    int p = 0;
    for (int i = 1; i < n; ++i)
        if (a[i] > a[p]) p = i;
    return p;
}
