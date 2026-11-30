#include <float.h>

double read_double(void) {
    double x;
    if (scanf("%lf", &x) != 1) exit(1);
    return x;
}

void print_double(double value, int digits, const char *end) {
    assert(digits >= 0);
    char s[DBL_MAX_10_EXP + (size_t)digits + 5];
    if (snprintf(s, sizeof s, "%.*f", digits, value) < 0) exit(1);
    const char *p = s;
    if (*p == '-' && strspn(p + 1, "0.") == strlen(p + 1)) ++p;
    print_text(p, end);
}
