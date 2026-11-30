double read_double(void) {
    double x;
    if (scanf("%lf", &x) != 1) exit(1);
    return x;
}

void print_double(double value, int digits, const char *end) {
    assert(digits >= 0);
    printf("%.*f%s", digits, value, end);
}
