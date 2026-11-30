double mean_ints(const int *a, int n) {
    assert(n > 0);
    long double total = 0;
    for (int i = 0; i < n; ++i) total += a[i];
    return (double)(total / n);
}

double variance_ints(const int *a, int n) {
    assert(n > 0);
    long double total = 0;
    for (int i = 0; i < n; ++i) total += a[i];
    long double mean = total / n;
    long double sum = 0;
    for (int i = 0; i < n; ++i) {
        long double d = (long double)a[i] - mean;
        sum += d*d;
    }
    return (double)(sum/n);
}

double stddev_ints(const int *a, int n) {
    return sqrt(variance_ints(a, n));
}

double mean_lls(const long long *a, int n) {
    assert(n > 0);
    long double total = 0;
    for (int i = 0; i < n; ++i) total += (long double)a[i];
    return (double)(total / n);
}

double variance_lls(const long long *a, int n) {
    assert(n > 0);
    long double total = 0;
    for (int i = 0; i < n; ++i) total += (long double)a[i];
    long double mean = total / n, squared = 0;
    for (int i = 0; i < n; ++i) {
        long double d = (long double)a[i] - mean;
        squared += d * d;
    }
    return (double)(squared / n);
}

double stddev_lls(const long long *a, int n) {
    return sqrt(variance_lls(a, n));
}

double mean_doubles(const double *a,int n) {
    assert(n > 0);
    for (int i = 0; i < n; ++i) assert(isfinite(a[i]));
    long double total=0;
    for(int i=0;i<n;++i)total+=(long double)a[i];
    return (double)(total/n);
}

double variance_doubles(const double *a, int n) {
    assert(n > 0);
    for (int i = 0; i < n; ++i) assert(isfinite(a[i]));
    long double total = 0;
    for (int i = 0; i < n; ++i) total += (long double)a[i];
    long double mean = total / n, squared = 0;
    for (int i = 0; i < n; ++i) {
        long double delta = (long double)a[i] - mean;
        squared += delta * delta;
    }
    double result = (double)(squared / n);
    if (!isfinite(result)) abort();
    return result;
}

double stddev_doubles(const double *a, int n) {
    return sqrt(variance_doubles(a, n));
}
