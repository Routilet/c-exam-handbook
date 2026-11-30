#include <stdint.h>

int median_cmp_int(const void *a, const void *b) {
    int x = *(const int *)a, y = *(const int *)b;
    return (x > y) - (x < y);
}

double median_ints(const int *a, int n) {
    assert(n > 0);
    if ((size_t)n > SIZE_MAX / sizeof(int))
        abort();
    int *copy = (int *)malloc((size_t)n*sizeof(int));
    if (!copy) abort();
    memcpy(copy, a, (size_t)n*sizeof(int));
    qsort(copy, (size_t)n, sizeof(int), median_cmp_int);
    double result;
    if (n & 1) result = copy[n/2];
    else result = ((double)copy[n/2-1] + (double)copy[n/2])/2.0;
    free(copy);
    return result;
}

int median_cmp_ll(const void *pa,const void *pb) {
    long long a=*(const long long *)pa,b=*(const long long *)pb;
    return (a>b)-(a<b);
}

double median_lls(const long long *a, int n) {
    assert(n > 0);
    if ((size_t)n > SIZE_MAX / sizeof(long long))
        abort();
    long long *temp = (long long *)malloc((size_t)n * sizeof(*temp));
    if (!temp) abort();
    memcpy(temp, a, (size_t)n * sizeof(*temp));
    qsort(temp, (size_t)n, sizeof(*temp), median_cmp_ll);
    double result = (n & 1) ? (double)temp[n / 2]
        : (double)(((long double)temp[n / 2 - 1] +
                    (long double)temp[n / 2]) / 2);
    free(temp);
    return result;
}

int median_cmp_double(const void *pa,const void *pb) {
    double a=*(const double *)pa,b=*(const double *)pb;
    return (a>b)-(a<b);
}

double median_doubles(const double *a, int n) {
    assert(n > 0);
    for (int i = 0; i < n; ++i) assert(isfinite(a[i]));
    if ((size_t)n > SIZE_MAX / sizeof(double))
        abort();
    double *temp = (double *)malloc((size_t)n * sizeof(*temp));
    if (!temp) abort();
    memcpy(temp, a, (size_t)n * sizeof(*temp));
    qsort(temp, (size_t)n, sizeof(*temp), median_cmp_double);
    double result = (n & 1) ? temp[n / 2]
        : (double)(((long double)temp[n / 2 - 1] +
                    (long double)temp[n / 2]) / 2);
    free(temp);
    return result;
}
