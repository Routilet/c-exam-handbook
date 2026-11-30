int lower_bound_ints(const int *a, int n, int key) {
    assert(n >= 0);
    int l = 0, r = n;
    while (l < r) {
        int m = l + (r - l) / 2;
        if (a[m] < key) l = m + 1;
        else r = m;
    }
    return l;
}

int upper_bound_ints(const int *a, int n, int key) {
    assert(n >= 0);
    int l = 0, r = n;
    while (l < r) {
        int m = l + (r - l) / 2;
        if (a[m] <= key) l = m + 1;
        else r = m;
    }
    return l;
}

int binary_search_ints(const int *a, int n, int key) {
    int p = lower_bound_ints(a, n, key);
    return p < n && a[p] == key ? p : -1;
}

int lower_bound_lls(const long long *a, int n, long long key) {
    assert(n >= 0);
    int l = 0, r = n;
    while (l < r) {
        int m = l + (r - l) / 2;
        if (a[m] < key) l = m + 1;
        else r = m;
    }
    return l;
}

int upper_bound_lls(const long long *a, int n, long long key) {
    assert(n >= 0);
    int l = 0, r = n;
    while (l < r) {
        int m = l + (r - l) / 2;
        if (a[m] <= key) l = m + 1;
        else r = m;
    }
    return l;
}

int binary_search_lls(const long long *a, int n, long long key) {
    int p = lower_bound_lls(a, n, key);
    return p < n && a[p] == key ? p : -1;
}

int lower_bound_doubles(const double *a, int n, double key) {
    assert(n >= 0);
    int l = 0, r = n;
    while (l < r) {
        int m = l + (r - l) / 2;
        if (a[m] < key) l = m + 1;
        else r = m;
    }
    return l;
}

int upper_bound_doubles(const double *a, int n, double key) {
    assert(n >= 0);
    int l = 0, r = n;
    while (l < r) {
        int m = l + (r - l) / 2;
        if (a[m] <= key) l = m + 1;
        else r = m;
    }
    return l;
}

int binary_search_doubles(const double *a, int n, double key) {
    int p = lower_bound_doubles(a, n, key);
    return p < n && a[p] == key ? p : -1;
}
