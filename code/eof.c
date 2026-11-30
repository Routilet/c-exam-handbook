bool try_read_int(int *out) {
    int r = scanf("%d", out);
    if (r == EOF && !ferror(stdin)) return false;
    if (r != 1) exit(1);
    return true;
}

bool try_read_ll(long long *out) {
    int r = scanf("%lld", out);
    if (r == EOF && !ferror(stdin)) return false;
    if (r != 1) exit(1);
    return true;
}

bool try_read_double(double *out) {
    int r = scanf("%lf", out);
    if (r == EOF && !ferror(stdin)) return false;
    if (r != 1) exit(1);
    return true;
}

bool try_read_char(char *out) {
    int r = scanf(" %c", out);
    if (r == EOF && !ferror(stdin)) return false;
    if (r != 1) exit(1);
    return true;
}

bool try_read_word(char *s, size_t capacity) {
    int c;
    do c = getchar(); while (isspace(c));
    if (c == EOF) {
        if (ferror(stdin)) exit(1);
        return false;
    }
    size_t n = 0;
    while (c != EOF && !isspace(c)) {
        if (n + 1 >= capacity) exit(1);
        s[n++] = (char)c;
        c = getchar();
    }
    if (c != EOF) ungetc(c, stdin);
    s[n] = '\0';
    return true;
}
