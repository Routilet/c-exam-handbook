void bubble_sort_ints(int *a, int n) {
    assert(n >= 0);
    for (int end = n; end > 1; --end) {
        bool changed = false;
        for (int j = 1; j < end; ++j) if (a[j-1] > a[j]) {
            int temp = a[j-1]; a[j-1] = a[j]; a[j] = temp;
            changed = true;
        }
        if (!changed) break;
    }
}

int unique_sorted_ints(int *a, int n) {
    assert(n >= 0);
    if (!n) return 0;
    int write = 1;
    for (int i = 1; i < n; ++i)
        if (a[i] != a[write-1]) a[write++] = a[i];
    return write;
}

int unique_ints(int *a, int n) {
    assert(n >= 0);
    int write = 0;
    for (int i = 0; i < n; ++i) {
        bool found = false;
        for (int j = 0; j < write; ++j)
            if (a[j] == a[i]) { found = true; break; }
        if (!found) a[write++] = a[i];
    }
    return write;
}

int unique_sorted_lls(long long *a, int n) {
    assert(n >= 0);
    if (n == 0) return 0;
    int count = 1;
    for (int i = 1; i < n; ++i)
        if (a[i] != a[count - 1]) a[count++] = a[i];
    return count;
}

int unique_lls(long long *a, int n) {
    assert(n >= 0);
    int count = 0;
    for (int i = 0; i < n; ++i) {
        int j = 0;
        while (j < count && a[j] != a[i]) ++j;
        if (j == count) a[count++] = a[i];
    }
    return count;
}

int unique_sorted_doubles(double *a, int n) {
    assert(n >= 0);
    for (int i = 0; i < n; ++i) assert(isfinite(a[i]));
    if (n == 0) return 0;
    int count = 1;
    for (int i = 1; i < n; ++i)
        if (a[i] != a[count - 1]) a[count++] = a[i];
    return count;
}

int unique_doubles(double *a, int n) {
    assert(n >= 0);
    for (int i = 0; i < n; ++i) assert(isfinite(a[i]));
    int count = 0;
    for (int i = 0; i < n; ++i) {
        int j = 0;
        while (j < count && a[j] != a[i]) ++j;
        if (j == count) a[count++] = a[i];
    }
    return count;
}
