bool has_token(void) {
    int c;
    do c = getchar(); while (isspace(c));
    if (c == EOF) {
        if (ferror(stdin)) exit(1);
        return false;
    }
    ungetc(c, stdin);
    return true;
}
