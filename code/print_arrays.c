void print_ints(const int *a, int n,
                 const char *separator, const char *end) {
    assert(n >= 0);
    for (int i = 0; i < n; ++i)
        printf("%s%d", i ? separator : "", a[i]);
    fputs(end, stdout);
}

void print_lls(const long long *a, int n,
                 const char *separator, const char *end) {
    assert(n >= 0);
    for (int i = 0; i < n; ++i)
        printf("%s%lld", i ? separator : "", a[i]);
    fputs(end, stdout);
}

void print_doubles(const double *a, int n, int digits,
                 const char *separator, const char *end) {
    assert(n >= 0 && digits >= 0);
    for (int i = 0; i < n; ++i) {
        if (i) print_text(separator, "");
        print_double(a[i], digits, "");
    }
    fputs(end, stdout);
}
