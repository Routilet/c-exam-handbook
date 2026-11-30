void read_word(char *s, size_t capacity) {
    int c;
    do c = getchar(); while (isspace(c));
    if (c == EOF) exit(1);
    size_t n = 0;
    while (c != EOF && !isspace(c)) {
        if (n + 1 >= capacity) exit(1);
        s[n++] = (char)c;
        c = getchar();
    }
    if (c != EOF) ungetc(c, stdin);
    s[n] = '\0';
}

void read_line(char *s, size_t capacity) {
    int c;
    do c = getchar(); while (isspace(c));
    if (c == EOF) exit(1);
    size_t n = 0;
    while (c != EOF && c != '\n' && c != '\r') {
        if (n + 1 >= capacity) exit(1);
        s[n++] = (char)c;
        c = getchar();
    }
    s[n] = '\0';
}
