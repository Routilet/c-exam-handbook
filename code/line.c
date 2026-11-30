void skip_line(void) {
    int c;
    do { c = get_char(); } while (c != EOF && c != '\n' && c != '\r');
    if (c == '\r') {
        int next = get_char();
        if (next != '\n') put_back(next);
    }
    partial_line = 0;
}

bool try_read_rest(char *s, size_t capacity) {
    if (!s || !capacity) io_fail("invalid buffer");
    int c = get_char();
    if (c == EOF) return false;
    size_t n = 0;
    while (c != EOF && c != '\n' && c != '\r') {
        if (n == capacity - 1 || c == 0) io_fail("invalid or oversized line");
        s[n++] = (char)c;
        c = get_char();
    }
    if (c == '\r') {
        int next = get_char();
        if (next != '\n') put_back(next);
    }
    s[n] = '\0';
    partial_line = 0;
    return true;
}

void read_rest(char *s, size_t capacity) {
    if (!try_read_rest(s, capacity)) io_fail("unexpected EOF");
}

bool try_read_line(char *s, size_t capacity) {
    if (partial_line) skip_line();
    return try_read_rest(s, capacity);
}

void read_line(char *s, size_t capacity) {
    if (!try_read_line(s, capacity)) io_fail("unexpected EOF");
}

bool try_read_char_raw(char *out) {
    if (!out) io_fail("null destination");
    int c = get_char();
    if (c == EOF) return false;
    *out = (char)c;
    partial_line = (c != '\n' && c != '\r');
    return true;
}

char read_char_raw(void) {
    char c;
    if (!try_read_char_raw(&c)) io_fail("unexpected EOF");
    return c;
}
