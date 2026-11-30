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

int partial_line = 0;

void io_fail(const char *message) {
    fprintf(stderr, "io: %s\n", message);
    exit(EXIT_FAILURE);
}

int get_char(void) {
    int c = getchar();
    if (c == EOF && ferror(stdin)) io_fail("input error");
    return c;
}

void put_back(int c) {
    if (c != EOF && ungetc(c, stdin) == EOF)
        io_fail("cannot restore delimiter");
}

bool read_token(char *s, size_t capacity) {
    if (!s || !capacity) io_fail("invalid buffer");
    int c;
    do { c = get_char(); } while (c != EOF && isspace((unsigned char)c));
    if (c == EOF) return false;
    size_t n = 0;
    do {
        if (n == capacity - 1 || c == 0)
            io_fail("invalid or oversized token");
        s[n++] = (char)c;
        c = get_char();
    } while (c != EOF && !isspace((unsigned char)c));
    put_back(c);
    s[n] = '\0';
    partial_line = 1;
    return true;
}

bool scan_int(int *out) {
    char s[128], *end;
    if (!out) io_fail("null destination");
    if (!read_token(s, sizeof s)) return false;
    errno = 0;
    long long x = strtoll(s, &end, 10);
    if (end == s || *end || errno == ERANGE || x < INT_MIN || x > INT_MAX)
        io_fail("invalid int or out of range");
    *out = (int)x;
    return true;
}

int read_int(void) {
    int x;
    if (!scan_int(&x)) io_fail("unexpected EOF");
    return x;
}

void read_ints(int *a, int n, size_t capacity) {
    if (n < 0 || (size_t)n > capacity || (n && !a))
        io_fail("invalid array or capacity");
    for (int i = 0; i < n; ++i) a[i] = read_int();
}

bool scan_ll(long long *out) {
    char s[128], *end;
    if (!out) io_fail("null destination");
    if (!read_token(s, sizeof s)) return false;
    errno = 0;
    long long x = strtoll(s, &end, 10);
    if (end == s || *end || errno == ERANGE)
        io_fail("invalid ll or out of range");
    *out = (long long)x;
    return true;
}

long long read_ll(void) {
    long long x;
    if (!scan_ll(&x)) io_fail("unexpected EOF");
    return x;
}

void read_lls(long long *a, int n, size_t capacity) {
    if (n < 0 || (size_t)n > capacity || (n && !a))
        io_fail("invalid array or capacity");
    for (int i = 0; i < n; ++i) a[i] = read_ll();
}

bool scan_double(double *out) {
    char s[128], *end;
    if (!out) io_fail("null destination");
    if (!read_token(s, sizeof s)) return false;
    errno = 0;
    double x = strtod(s, &end);
    if (end == s || *end || errno == ERANGE || !isfinite(x))
        io_fail("invalid double or out of range");
    *out = (double)x;
    return true;
}

double read_double(void) {
    double x;
    if (!scan_double(&x)) io_fail("unexpected EOF");
    return x;
}

void read_doubles(double *a, int n, size_t capacity) {
    if (n < 0 || (size_t)n > capacity || (n && !a))
        io_fail("invalid array or capacity");
    for (int i = 0; i < n; ++i) a[i] = read_double();
}

char read_char(void) {
    int c;
    do { c = get_char(); } while (c != EOF && isspace((unsigned char)c));
    if (c == EOF) io_fail("unexpected EOF");
    partial_line = 1;
    return (char)c;
}

void read_word(char *s, size_t capacity) {
    if (!read_token(s, capacity)) io_fail("unexpected EOF");
}

void print_ints(const int *a, int n,
                 const char *separator, const char *end) {
    assert(n >= 0 && (!n || a) && separator && end);
    for (int i = 0; i < n; ++i) {
        if (i && fputs(separator, stdout) == EOF) io_fail("output error");
        if (printf("%d", a[i]) < 0)
            io_fail("output error");
    }
    if (fputs(end, stdout) == EOF) io_fail("output error");
}

void print_lls(const long long *a, int n,
                 const char *separator, const char *end) {
    assert(n >= 0 && (!n || a) && separator && end);
    for (int i = 0; i < n; ++i) {
        if (i && fputs(separator, stdout) == EOF) io_fail("output error");
        if (printf("%lld", a[i]) < 0)
            io_fail("output error");
    }
    if (fputs(end, stdout) == EOF) io_fail("output error");
}

void print_doubles(const double *a, int n, int digits,
                 const char *separator, const char *end) {
    assert(n >= 0 && (!n || a) && separator && end);
    if (digits < 0 || digits > 100) io_fail("invalid precision");
    for (int i = 0; i < n; ++i) {
        if (i && fputs(separator, stdout) == EOF) io_fail("output error");
        if (printf("%.*f", digits, a[i]) < 0)
            io_fail("output error");
    }
    if (fputs(end, stdout) == EOF) io_fail("output error");
}

int main(void) {
    return 0;
}
