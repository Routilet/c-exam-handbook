#include <limits.h>

void str_reverse(char *s) {
    size_t n = strlen(s);
    for (size_t i = 0; i < n/2; ++i) {
        char c = s[i]; s[i] = s[n-1-i]; s[n-1-i] = c;
    }
}

void str_lower(char *s) {
    for (size_t i = 0; s[i]; ++i)
        s[i] = (char)tolower((unsigned char)s[i]);
}

void str_upper(char *s) {
    for (size_t i = 0; s[i]; ++i)
        s[i] = (char)toupper((unsigned char)s[i]);
}

void str_trim(char *s) {
    size_t n = strlen(s), left = 0, right = n;
    while (left < n && isspace((unsigned char)s[left])) ++left;
    while (right > left && isspace((unsigned char)s[right-1])) --right;
    memmove(s, s+left, right-left);
    s[right-left] = '\0';
}

bool str_is_palindrome(const char *s) {
    size_t n = strlen(s);
    for (size_t i = 0; i < n/2; ++i) if (s[i] != s[n-1-i]) return false;
    return true;
}

int str_count_char(const char *s, char key) {
    if (!key) abort();
    int count = 0;
    for (size_t i = 0; s[i]; ++i) if (s[i] == key) ++count;
    return count;
}

int str_count_substr(const char *s, const char *needle,
                                  bool overlapping) {
    if (!*needle) abort();
    int count = 0;
    size_t advance = overlapping ? 1 : strlen(needle);
    const char *pos = s;
    while ((pos = strstr(pos, needle)) != NULL) {
        if (count == INT_MAX) abort();
        ++count;
        pos += advance;
    }
    return count;
}

int str_longest_char_run(const char *s, char target) {
    if (!target) abort();
    int best = 0, run = 0;
    for (size_t i = 0; s[i]; ++i) {
        run = s[i] == target ? run + 1 : 0;
        if (run > best) best = run;
    }
    return best;
}

int cmp_unsigned_char(const void *x, const void *y) {
    unsigned char a = *(const unsigned char *)x;
    unsigned char b = *(const unsigned char *)y;
    return (a > b) - (a < b);
}

void str_sort_chars(char *s) {
    qsort(s, strlen(s), sizeof(char), cmp_unsigned_char);
}

int str_unique_chars(char *s) {
    bool seen[256] = {false};
    size_t write = 0, length = strlen(s);
    for (size_t i = 0; i < length; ++i) {
        unsigned char c = (unsigned char)s[i];
        if (!seen[c]) { seen[c] = true; s[write++] = s[i]; }
    }
    s[write] = '\0';
    return (int)write;
}
