bool has_token(void) {
    int c;
    do c = getchar(); while (isspace(c));
    if (c == EOF) {
        if (ferror(stdin)) io_fail("input error");
        return false;
    }
    ungetc(c, stdin);
    return true;
}

bool try_read_int(int *out) {
    if (!has_token()) return false;
    *out = read_int();
    return true;
}

bool try_read_ll(long long *out) {
    if (!has_token()) return false;
    *out = read_ll();
    return true;
}

bool try_read_double(double *out) {
    if (!has_token()) return false;
    *out = read_double();
    return true;
}

bool try_read_char(char *out) {
    if (!has_token()) return false;
    *out = read_char();
    return true;
}

bool try_read_word(char *s, size_t capacity) {
    if (!has_token()) return false;
    read_word(s, capacity);
    return true;
}
