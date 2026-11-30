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
        if (n + 1 >= capacity || c == 0)
            io_fail("invalid or oversized word");
        s[n++] = (char)c;
        c = getchar();
    }
    if (c != EOF) ungetc(c, stdin);
    s[n] = '\0';
    partial_line = true;
}

long long read_ll(void) {
    char s[128], *end;
    read_word(s, sizeof s);
    errno = 0;
    long long x = strtoll(s, &end, 10);
    if (*end || errno == ERANGE) io_fail("invalid long long");
    return x;
}

int read_int(void) {
    long long x = read_ll();
    if (x < INT_MIN || x > INT_MAX) io_fail("int out of range");
    return (int)x;
}

double read_double(void) {
    char s[128], *end;
    read_word(s, sizeof s);
    errno = 0;
    double x = strtod(s, &end);
    if (*end || errno == ERANGE || !isfinite(x))
        io_fail("invalid double");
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
    assert(n >= 0 && digits >= 0 && digits <= 100);
    for (int i = 0; i < n; ++i)
        printf("%s%.*f", i ? separator : "", digits, a[i]);
    fputs(end, stdout);
}

int main(void) {
    return 0;
}
