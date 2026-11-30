#include <limits.h>
#include <float.h>

long long sum_ints(const int *a, int n) {
    assert(n >= 0);
    long long total = 0;
    for (int i = 0; i < n; ++i) {
        total += a[i];
    }
    return total;
}

long long sum_lls(const long long *a, int n) {
    assert(n >= 0);
    long long total = 0;
    for (int i = 0; i < n; ++i) {
        assert(!((a[i] > 0 && total > LLONG_MAX - a[i]) ||
                 (a[i] < 0 && total < LLONG_MIN - a[i])));
        total += a[i];
    }
    return total;
}

double sum_doubles(const double *a, int n) {
    assert(n >= 0);
    long double total = 0;
    for (int i = 0; i < n; ++i) {
        assert(isfinite(a[i]));
        total += a[i];
    }
    assert(fabsl(total) <= DBL_MAX);
    return total;
}
