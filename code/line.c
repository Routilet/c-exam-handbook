void skip_line(void) {
    int c;
    do { c = getchar(); } while (c != EOF && c != '\n' && c != '\r');
    if (c == '\r') {
        int next = getchar();
        if (next != '\n' && next != EOF) ungetc(next, stdin);
    }
    partial_line = 0;
}

bool try_read_rest(char *s, size_t capacity) {
    if (!capacity) io_fail("invalid capacity");
    int c = getchar();
    if (c == EOF) return false;
    size_t n = 0;
    while (c != EOF && c != '\n' && c != '\r') {
        if (n == capacity - 1) io_fail("line exceeds capacity");
        s[n++] = (char)c;
        c = getchar();
    }
    if (c == '\r') {
        int next = getchar();
        if (next != '\n' && next != EOF) ungetc(next, stdin);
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
    assert(out);
    int c = getchar();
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
