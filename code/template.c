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

void print_int(int value, const char *end) { printf("%d%s", value, end); }
void print_text(const char *value, const char *end) { printf("%s%s", value, end); }

int main(void) {
    // TODO
    return 0;
}
