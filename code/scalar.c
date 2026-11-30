void print_int(int value, const char *end) {
    if (printf("%d", value) < 0 ||
        fputs(end, stdout) == EOF) io_fail("output error");
}

void print_ll(long long value, const char *end) {
    if (printf("%lld", value) < 0 ||
        fputs(end, stdout) == EOF) io_fail("output error");
}

void print_double(double value, int digits, const char *end) {
    if (digits < 0 || digits > 100) io_fail("invalid precision");
    if (printf("%.*f", digits, value) < 0 ||
        fputs(end, stdout) == EOF) io_fail("output error");
}

void print_char(char value, const char *end) {
    if (putchar((unsigned char)value) == EOF ||
        fputs(end, stdout) == EOF) io_fail("output error");
}

void print_text(const char *value, const char *end) {
    if (fputs(value, stdout) == EOF ||
        fputs(end, stdout) == EOF) io_fail("output error");
}
