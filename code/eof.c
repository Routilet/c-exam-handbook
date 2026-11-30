bool try_read_int(int *out) {
    return scan_int(out);
}

bool try_read_ll(long long *out) {
    return scan_ll(out);
}

bool try_read_double(double *out) {
    return scan_double(out);
}

bool try_read_char(char *out) {
    if (!out) io_fail("null destination");
    int c;
    do { c = get_char(); } while (c != EOF && isspace((unsigned char)c));
    if (c == EOF) return false;
    *out = (char)c;
    partial_line = 1;
    return true;
}

bool try_read_word(char *s, size_t capacity) {
    return read_token(s, capacity);
}
