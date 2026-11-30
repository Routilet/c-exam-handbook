#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdbool.h>
#include <ctype.h>
#include <assert.h>

int read_int(void) {
    int x;
    if (scanf("%d", &x) != 1) exit(1);
    return x;
}

long long read_ll(void) {
    long long x;
    if (scanf("%lld", &x) != 1) exit(1);
    return x;
}

double read_double(void) {
    double x;
    if (scanf("%lf", &x) != 1) exit(1);
    return x;
}

char read_char(void) {
    char c;
    if (scanf(" %c", &c) != 1) exit(1);
    return c;
}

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

int main(void) {
    return 0;
}
