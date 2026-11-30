long long read_ll(void) {
    long long x;
    if (scanf("%lld", &x) != 1) exit(1);
    return x;
}

void print_ll(long long value, const char *end) { printf("%lld%s", value, end); }
