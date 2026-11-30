char read_char(void) {
    char c;
    if (scanf(" %c", &c) != 1) exit(1);
    return c;
}

void print_char(char value, const char *end) { printf("%c%s", value, end); }
