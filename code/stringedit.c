#include <limits.h>

void str_insert(char *s, int pos, const char *text, size_t capacity) {
    size_t n = strlen(s), add = strlen(text);
    assert(pos >= 0 && (size_t)pos <= n);
    if (n >= capacity || add > capacity - n - 1) abort();
    memmove(s + pos + add, s + pos, n - pos + 1);
    memcpy(s + pos, text, add);
}

void str_erase(char *s, int pos, int count) {
    size_t n = strlen(s);
    if (pos < 0 || count < 0 || (size_t)pos > n ||
        (size_t)count > n - (size_t)pos)
        abort();
    memmove(s + pos, s + pos + count, n - (size_t)pos - (size_t)count + 1);
}

int str_replace_char(char *s, char old_char, char new_char) {
    if (!old_char || !new_char) abort();
    int count = 0;
    for (size_t i = 0; s[i]; ++i) if (s[i] == old_char) {
        s[i] = new_char; ++count;
    }
    return count;
}

int str_remove_char(char *s, char key) {
    if (!key) abort();
    size_t write = 0;
    int removed = 0;
    for (size_t read = 0; s[read]; ++read) {
        if (s[read] == key) ++removed;
        else s[write++] = s[read];
    }
    s[write] = '\0';
    return removed;
}

int str_replace_all(char *s, const char *needle,
                                       const char *replacement,
                                       size_t capacity) {
    if (!s || !needle || !replacement || capacity == 0)
        abort();
    size_t old_len = strlen(needle), new_len = strlen(replacement);
    if (!old_len) abort();
    char *out = (char *)malloc(capacity);
    assert(out);
    size_t written = 0;
    int count = 0;
    const char *src = s, *match;
    while ((match = strstr(src, needle)) != NULL) {
        size_t prefix = (size_t)(match - src);
        if (prefix > capacity - 1 - written ||
            new_len > capacity - 1 - written - prefix)
            { free(out); abort(); }
        memcpy(out + written, src, prefix);
        written += prefix;
        memcpy(out + written, replacement, new_len);
        written += new_len;
        src = match + old_len;
        if (count == INT_MAX) { free(out); abort(); }
        ++count;
    }
    size_t tail = strlen(src);
    if (tail > capacity - 1 - written) {
        free(out); abort();
    }
    memcpy(out+written, src, tail+1);
    memcpy(s, out, written+tail+1);
    free(out);
    return count;
}
