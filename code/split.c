#include <limits.h>

void split_store(char *out_rows, size_t capacity_rows,
                                    size_t width, int row,
                                    const char *begin, size_t length) {
    if (row < 0 || (size_t)row >= capacity_rows || width == 0 ||
        length >= width || !out_rows)
        abort();
    char *destination = out_rows + (size_t)row * width;
    memcpy(destination, begin, length);
    destination[length] = '\0';
}

int str_split(const char *text, const char *delimiter,
                                 char *out_rows, size_t rows, size_t width) {
    if (!text || !delimiter || !delimiter[0])
        abort();
    size_t delimiter_length = strlen(delimiter);
    int count = 0;
    const char *begin = text;
    const char *match;
    while ((match = strstr(begin, delimiter)) != NULL) {
        if (count == INT_MAX) abort();
        split_store(out_rows, rows, width, count++,
                         begin, (size_t)(match - begin));
        begin = match + delimiter_length;
    }
    if (count == INT_MAX) abort();
    split_store(out_rows, rows, width, count++, begin, strlen(begin));
    return count;
}

int str_split_whitespace(const char *text,
                                             char *out_rows,
                                             size_t rows, size_t width) {
    if (!text) abort();
    int count = 0;
    const char *p = text;
    while (*p) {
        while (*p && isspace((unsigned char)*p)) ++p;
        if (!*p) break;
        const char *begin = p;
        while (*p && !isspace((unsigned char)*p)) ++p;
        if (count == INT_MAX) abort();
        split_store(out_rows, rows, width, count++,
                         begin, (size_t)(p - begin));
    }
    return count;
}

void str_join(const char *rows, int n,
                                 size_t row_capacity, size_t width,
                                 const char *delimiter,
                                 char *output, size_t capacity) {
    if (n < 0 || (size_t)n > row_capacity || !delimiter || !output ||
        capacity == 0 || width == 0 || (n > 0 && !rows))
        abort();
    size_t separator_length = strlen(delimiter);
    size_t written = 0;
    for (int i = 0; i < n; ++i) {
        if (i) {
            if (separator_length > capacity - written - 1)
                abort();
            memcpy(output + written, delimiter, separator_length);
            written += separator_length;
        }
        const char *word = rows + (size_t)i * width;
        const char *end = (const char *)memchr(word, '\0', width);
        if (!end) abort();
        size_t length = (size_t)(end - word);
        if (length > capacity - written - 1)
            abort();
        memcpy(output + written, word, length);
        written += length;
    }
    output[written] = '\0';
}
