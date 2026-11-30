#include <limits.h>

int values_ints(int *destination, const int *values,
                                   size_t count, size_t capacity) {
    if (count > capacity || count > INT_MAX)
        abort();
    if (count) memmove(destination, values, count * sizeof(int));
    return (int)count;
}

int range_ints(int *destination, int first, int stop,
                                  int step, size_t capacity) {
    if (!step) abort();
    int count = 0;
    long long current = first;
    while ((step > 0 && current < stop) ||
           (step < 0 && current > stop)) {
        if ((size_t)count >= capacity || count == INT_MAX)
            abort();
        destination[count++] = (int)current;
        current += step;
    }
    return count;
}

int values_lls(long long *destination,
                                  const long long *items, size_t count,
                                  size_t capacity) {
    if (count > (size_t)INT_MAX || count > capacity ||
        (count && (!destination || !items)))
        abort();
    if (count) memmove(destination, items, count * sizeof(long long));
    return (int)count;
}

int range_lls(long long *destination,
                                 long long first, long long stop,
                                 long long step, size_t capacity) {
    if (!step) abort();
    int n = 0;
    long long current = first;
    while ((step > 0 && current < stop) ||
           (step < 0 && current > stop)) {
        if ((size_t)n >= capacity || n == INT_MAX || !destination)
            abort();
        destination[n++] = current;
        if (step > 0 && current > LLONG_MAX - step) break;
        if (step < 0 && current < LLONG_MIN - step) break;
        current += step;
    }
    return n;
}

int values_doubles(double *destination,
                                      const double *items, size_t count,
                                      size_t capacity) {
    if (count > (size_t)INT_MAX || count > capacity ||
        (count && (!destination || !items)))
        abort();
    if (count) memmove(destination, items, count * sizeof(double));
    return (int)count;
}
