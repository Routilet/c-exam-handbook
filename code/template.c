#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdbool.h>
#include <ctype.h>
#include <limits.h>
#include <stdint.h>
#include <stddef.h>
#include <errno.h>
#include <float.h>
#include <assert.h>

bool partial_line = false;

void io_fail(const char *message) {
    fprintf(stderr, "%s\n", message);
    exit(EXIT_FAILURE);
}

void read_word(char *s, size_t capacity) {
    int c;
    do c = getchar(); while (isspace(c));
    if (c == EOF) io_fail("unexpected EOF");
    size_t n = 0;
    while (c != EOF && !isspace(c)) {
        if (n + 1 >= capacity)
            io_fail("word exceeds capacity");
        s[n++] = (char)c;
        c = getchar();
    }
    if (c != EOF) ungetc(c, stdin);
    s[n] = '\0';
    partial_line = true;
}

int read_int(void) {
    int x;
    if (scanf("%d", &x) != 1) io_fail("expected int");
    partial_line = true;
    return x;
}

long long read_ll(void) {
    long long x;
    if (scanf("%lld", &x) != 1) io_fail("expected long long");
    partial_line = true;
    return x;
}

double read_double(void) {
    double x;
    if (scanf("%lf", &x) != 1) io_fail("expected double");
    partial_line = true;
    return x;
}

char read_char(void) {
    char c;
    if (scanf(" %c", &c) != 1) io_fail("unexpected EOF");
    partial_line = true;
    return c;
}

void read_ints(int *a, int n, size_t capacity) {
    if (n < 0 || (size_t)n > capacity) io_fail("invalid capacity");
    for (int i = 0; i < n; ++i) a[i] = read_int();
}

void read_lls(long long *a, int n, size_t capacity) {
    if (n < 0 || (size_t)n > capacity) io_fail("invalid capacity");
    for (int i = 0; i < n; ++i) a[i] = read_ll();
}

void read_doubles(double *a, int n, size_t capacity) {
    if (n < 0 || (size_t)n > capacity) io_fail("invalid capacity");
    for (int i = 0; i < n; ++i) a[i] = read_double();
}

void print_ints(const int *a, int n,
                 const char *separator, const char *end) {
    assert(n >= 0);
    for (int i = 0; i < n; ++i)
        printf("%s%d", i ? separator : "", a[i]);
    fputs(end, stdout);
}

void print_lls(const long long *a, int n,
                 const char *separator, const char *end) {
    assert(n >= 0);
    for (int i = 0; i < n; ++i)
        printf("%s%lld", i ? separator : "", a[i]);
    fputs(end, stdout);
}

void print_doubles(const double *a, int n, int digits,
                 const char *separator, const char *end) {
    assert(n >= 0 && digits >= 0);
    for (int i = 0; i < n; ++i)
        printf("%s%.*f", i ? separator : "", digits, a[i]);
    fputs(end, stdout);
}

int main(void) {
    return 0;
}
