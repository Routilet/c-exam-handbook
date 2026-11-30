#include <stdint.h>

typedef struct { int value, index; } IntIndexPair;

int int_index_compare(const void *left, const void *right) {
    const IntIndexPair *a = (const IntIndexPair *)left;
    const IntIndexPair *b = (const IntIndexPair *)right;
    if (a->value != b->value)
        return (a->value > b->value) - (a->value < b->value);
    return (a->index > b->index) - (a->index < b->index);
}

void argsort_ints(const int *a, int n, int *order,
                                     size_t capacity) {
    if (n < 0 || (size_t)n > capacity)
        abort();
    if (n == 0) return;
    if (!a || !order) abort();
    if ((size_t)n > SIZE_MAX / sizeof(IntIndexPair))
        abort();
    IntIndexPair *pairs = (IntIndexPair *)malloc(
        (size_t)n * sizeof(*pairs));
    if (!pairs) abort();
    for (int i = 0; i < n; ++i) {
        pairs[i].value = a[i];
        pairs[i].index = i;
    }
    qsort(pairs, (size_t)n, sizeof(*pairs), int_index_compare);
    for (int i = 0; i < n; ++i) order[i] = pairs[i].index;
    free(pairs);
}
