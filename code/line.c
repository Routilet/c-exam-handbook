void skip_line(void) {
    int c;
    do { c = getchar(); } while (c != EOF && c != '\n' && c != '\r');
    if (c == '\r') {
        int next = getchar();
        if (next != '\n' && next != EOF) ungetc(next, stdin);
    }

}

bool try_read_rest(char *s, size_t capacity) {
    if (!capacity) exit(1);
    int c = getchar();
    if (c == EOF) return false;
    size_t n = 0;
    while (c != EOF && c != '\n' && c != '\r') {
        if (n == capacity - 1) exit(1);
        s[n++] = (char)c;
        c = getchar();
    }
    if (c == '\r') {
        int next = getchar();
        if (next != '\n' && next != EOF) ungetc(next, stdin);
    }
    s[n] = '\0';

    return true;
}

void read_rest(char *s, size_t capacity) {
    if (!try_read_rest(s, capacity)) exit(1);
}

bool try_read_line(char *s, size_t capacity) {
    int c;
    do c = getchar(); while (isspace(c));
    if (c == EOF) return false;
    ungetc(c, stdin);
    return try_read_rest(s, capacity);
}

bool try_read_char_raw(char *out) {
    assert(out);
    int c = getchar();
    if (c == EOF) return false;
    *out = (char)c;

    return true;
}

char read_char_raw(void) {
    char c;
    if (!try_read_char_raw(&c)) exit(1);
    return c;
}
