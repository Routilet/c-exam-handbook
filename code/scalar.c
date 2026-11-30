void print_int(int value, const char *end) {
    printf("%d%s", value, end);
}

void print_ll(long long value, const char *end) {
    printf("%lld%s", value, end);
}

void print_double(double value, int digits, const char *end) {
    assert(digits >= 0);
    printf("%.*f%s", digits, value, end);
}

void print_char(char value, const char *end) {
    printf("%c%s", value, end);
}

void print_text(const char *value, const char *end) {
    printf("%s%s", value, end);
}
