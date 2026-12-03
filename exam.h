/* C Exam Handbook — 临时静态考试资料
 * 单个 C99 源文件引用；编写完成后删除引用，按 IDE 报错搜索函数/类型/宏并复制定义。
 * 各组按原 PDF 手册顺序排列；GROUP:<id> 为定位标记。
 * 结构体、DFS、BFS 可修改框架见 REFERENCE.md（不引入通用全局状态）。
 */
#ifndef C_EXAM_H_INCLUDED
#define C_EXAM_H_INCLUDED

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdbool.h>
#include <ctype.h>
#include <assert.h>

// ===== 基础 IO =====
// ---- GROUP:template | 整数与文本 IO ----
int read_int(void) {
    int x;
    if (scanf("%d", &x) != 1) exit(1);
    return x;
}

void print_int(int value, const char *end) { printf("%d%s", value, end); }
void print_text(const char *value, const char *end) { printf("%s%s", value, end); }

// ===== 标量与字符串 IO =====

// ---- GROUP:ll_io | 长整数 IO ----
long long read_ll(void) {
    long long x;
    if (scanf("%lld", &x) != 1) exit(1);
    return x;
}

void print_ll(long long value, const char *end) { printf("%lld%s", value, end); }

// ---- GROUP:double_io | 浮点数 IO ----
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

// ---- GROUP:char_io | 字符 IO ----
char read_char(void) {
    char c;
    if (scanf(" %c", &c) != 1) exit(1);
    return c;
}

void print_char(char value, const char *end) { printf("%c%s", value, end); }

// ---- GROUP:string_io | 字符串输入 ----
void read_word(char *s, size_t capacity) {
    int c;
    do c = getchar(); while (isspace(c));
    if (c == EOF) exit(1);
    size_t n = 0;
    while (c != EOF && !isspace(c)) {
        if (n + 1 >= capacity) exit(1);
        s[n++] = (char)c;
        c = getchar();
    }
    if (c != EOF) ungetc(c, stdin);
    s[n] = '\0';
}

void read_line(char *s, size_t capacity) {
    int c;
    do c = getchar(); while (isspace(c));
    if (c == EOF) exit(1);
    size_t n = 0;
    while (c != EOF && c != '\n' && c != '\r') {
        if (n + 1 >= capacity) exit(1);
        s[n++] = (char)c;
        c = getchar();
    }
    s[n] = '\0';
}

// ===== 批量与流式 IO =====

// ---- GROUP:read_arrays | 数组输入 ----
void read_ints(int *a, int n, size_t capacity) {
    assert(n >= 0 && (size_t)n <= capacity);
    for (int i = 0; i < n; ++i) if (scanf("%d", &a[i]) != 1) exit(1);
}

void read_lls(long long *a, int n, size_t capacity) {
    assert(n >= 0 && (size_t)n <= capacity);
    for (int i = 0; i < n; ++i) if (scanf("%lld", &a[i]) != 1) exit(1);
}

void read_doubles(double *a, int n, size_t capacity) {
    assert(n >= 0 && (size_t)n <= capacity);
    for (int i = 0; i < n; ++i) if (scanf("%lf", &a[i]) != 1) exit(1);
}

// ---- GROUP:print_arrays | 数组输出 ----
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
    for (int i = 0; i < n; ++i) {
        if (i) print_text(separator, "");
        print_double(a[i], digits, "");
    }
    fputs(end, stdout);
}

// ---- GROUP:has_token | EOF 判断 ----
bool has_token(void) {
    int c;
    do c = getchar(); while (isspace(c));
    if (c == EOF) {
        if (ferror(stdin)) exit(1);
        return false;
    }
    ungetc(c, stdin);
    return true;
}

// ---- GROUP:eof | 尝试读取 ----
bool try_read_int(int *out) {
    int r = scanf("%d", out);
    if (r == EOF && !ferror(stdin)) return false;
    if (r != 1) exit(1);
    return true;
}

bool try_read_ll(long long *out) {
    int r = scanf("%lld", out);
    if (r == EOF && !ferror(stdin)) return false;
    if (r != 1) exit(1);
    return true;
}

bool try_read_double(double *out) {
    int r = scanf("%lf", out);
    if (r == EOF && !ferror(stdin)) return false;
    if (r != 1) exit(1);
    return true;
}

bool try_read_char(char *out) {
    int r = scanf(" %c", out);
    if (r == EOF && !ferror(stdin)) return false;
    if (r != 1) exit(1);
    return true;
}

bool try_read_word(char *s, size_t capacity) {
    int c;
    do c = getchar(); while (isspace(c));
    if (c == EOF) {
        if (ferror(stdin)) exit(1);
        return false;
    }
    size_t n = 0;
    while (c != EOF && !isspace(c)) {
        if (n + 1 >= capacity) exit(1);
        s[n++] = (char)c;
        c = getchar();
    }
    if (c != EOF) ungetc(c, stdin);
    s[n] = '\0';
    return true;
}

// ---- GROUP:line | 整行与原始字符 ----
void skip_line(void) {
    int c;
    do { c = getchar(); } while (c != EOF && c != '\n' && c != '\r');
    if (c == '\r') {
        int next = getchar();
        if (next != '\n' && next != EOF) ungetc(next, stdin);
    }

}

bool try_read_rest(char *s, size_t capacity) {
    if (!capacity) exit(1);
    int c = getchar();
    if (c == EOF) return false;
    size_t n = 0;
    while (c != EOF && c != '\n' && c != '\r') {
        if (n == capacity - 1) exit(1);
        s[n++] = (char)c;
        c = getchar();
    }
    if (c == '\r') {
        int next = getchar();
        if (next != '\n' && next != EOF) ungetc(next, stdin);
    }
    s[n] = '\0';

    return true;
}

void read_rest(char *s, size_t capacity) {
    if (!try_read_rest(s, capacity)) exit(1);
}

bool try_read_line(char *s, size_t capacity) {
    int c;
    do c = getchar(); while (isspace(c));
    if (c == EOF) return false;
    ungetc(c, stdin);
    return try_read_rest(s, capacity);
}

bool try_read_char_raw(char *out) {
    assert(out);
    int c = getchar();
    if (c == EOF) return false;
    *out = (char)c;

    return true;
}

char read_char_raw(void) {
    char c;
    if (!try_read_char_raw(&c)) exit(1);
    return c;
}

// ===== 数组构造与修改 =====

// ---- GROUP:construct | 数组构造 ----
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

int range_doubles(double *destination, double first, double stop,
                  double step, size_t capacity) {
    if (!isfinite(first) || !isfinite(stop) || !isfinite(step) || step == 0) abort();
    int n = 0;
    for (double x = first; step > 0 ? x < stop : x > stop; ) {
        if ((size_t)n >= capacity || n == INT_MAX) abort();
        destination[n++] = x;
        double next = x + step;
        if (next == x) abort();
        x = next;
    }
    return n;
}

// ---- GROUP:fill | 数组填充与复制 ----
void fill_ints(int *a, int n, int value, size_t capacity) {
    if (n < 0 || (size_t)n > capacity) abort();
    for (int i = 0; i < n; ++i) a[i] = value;
}

void copy_ints(int *dest, const int *src, int n, size_t capacity) {
    if (n < 0 || (size_t)n > capacity) abort();
    if (n) memmove(dest, src, (size_t)n * sizeof(*dest));
}

void fill_lls(long long *a, int n, long long value, size_t capacity) {
    if (n < 0 || (size_t)n > capacity) abort();
    for (int i = 0; i < n; ++i) a[i] = value;
}

void copy_lls(long long *dest, const long long *src, int n, size_t capacity) {
    if (n < 0 || (size_t)n > capacity) abort();
    if (n) memmove(dest, src, (size_t)n * sizeof(*dest));
}

void fill_doubles(double *a, int n, double value, size_t capacity) {
    if (n < 0 || (size_t)n > capacity) abort();
    for (int i = 0; i < n; ++i) a[i] = value;
}

void copy_doubles(double *dest, const double *src, int n, size_t capacity) {
    if (n < 0 || (size_t)n > capacity) abort();
    if (n) memmove(dest, src, (size_t)n * sizeof(*dest));
}

// ---- GROUP:reverse | 交换与反转 ----
void swap_ints(int *array, int i, int j) {
    assert(i >= 0 && j >= 0);
    int temp = array[i]; array[i] = array[j]; array[j] = temp;
}

void reverse_ints(int *array, int n) {
    assert(n >= 0);
    for (int i = 0; i < n / 2; ++i) {
        int temp = array[i];
        array[i] = array[n-1-i];
        array[n-1-i] = temp;
    }
}

void reverse_lls(long long *a,int n) {
    assert(n >= 0);
    for(int i=0;i<n/2;++i) {
        long long t=a[i];a[i]=a[n-1-i];a[n-1-i]=t;
    }
}

void reverse_doubles(double *a,int n) {
    assert(n >= 0);
    for(int i=0;i<n/2;++i) {
        double t=a[i];a[i]=a[n-1-i];a[n-1-i]=t;
    }
}

void swap_lls(long long *a, int i, int j) {
    assert(i >= 0 && j >= 0);
    long long temp = a[i]; a[i] = a[j]; a[j] = temp;
}

void swap_doubles(double *a, int i, int j) {
    assert(i >= 0 && j >= 0);
    double temp = a[i]; a[i] = a[j]; a[j] = temp;
}

// ===== 数组统计 =====

// ---- GROUP:sum | 数组求和 ----
#include <limits.h>
#include <float.h>

long long sum_ints(const int *a, int n) {
    assert(n >= 0);
    long long total = 0;
    for (int i = 0; i < n; ++i) {
        total += a[i];
    }
    return total;
}

long long sum_lls(const long long *a, int n) {
    assert(n >= 0);
    long long total = 0;
    for (int i = 0; i < n; ++i) {
        assert(!((a[i] > 0 && total > LLONG_MAX - a[i]) ||
                 (a[i] < 0 && total < LLONG_MIN - a[i])));
        total += a[i];
    }
    return total;
}

double sum_doubles(const double *a, int n) {
    assert(n >= 0);
    long double total = 0;
    for (int i = 0; i < n; ++i) {
        assert(isfinite(a[i]));
        total += a[i];
    }
    assert(fabsl(total) <= DBL_MAX);
    return total;
}

// ---- GROUP:extreme | 数组极值与下标 ----
int min_ints(const int *a, int n) {
    assert(n > 0);
    int p = 0;
    for (int i = 1; i < n; ++i)
        if (a[i] < a[p]) p = i;
    return a[p];
}

int max_ints(const int *a, int n) {
    assert(n > 0);
    int p = 0;
    for (int i = 1; i < n; ++i)
        if (a[i] > a[p]) p = i;
    return a[p];
}

int argmin_ints(const int *a, int n) {
    assert(n > 0);
    int p = 0;
    for (int i = 1; i < n; ++i)
        if (a[i] < a[p]) p = i;
    return p;
}

int argmax_ints(const int *a, int n) {
    assert(n > 0);
    int p = 0;
    for (int i = 1; i < n; ++i)
        if (a[i] > a[p]) p = i;
    return p;
}

long long min_lls(const long long *a, int n) {
    assert(n > 0);
    int p = 0;
    for (int i = 1; i < n; ++i)
        if (a[i] < a[p]) p = i;
    return a[p];
}

long long max_lls(const long long *a, int n) {
    assert(n > 0);
    int p = 0;
    for (int i = 1; i < n; ++i)
        if (a[i] > a[p]) p = i;
    return a[p];
}

int argmin_lls(const long long *a, int n) {
    assert(n > 0);
    int p = 0;
    for (int i = 1; i < n; ++i)
        if (a[i] < a[p]) p = i;
    return p;
}

int argmax_lls(const long long *a, int n) {
    assert(n > 0);
    int p = 0;
    for (int i = 1; i < n; ++i)
        if (a[i] > a[p]) p = i;
    return p;
}

double min_doubles(const double *a, int n) {
    assert(n > 0);
    for (int i = 0; i < n; ++i) assert(isfinite(a[i]));
    int p = 0;
    for (int i = 1; i < n; ++i)
        if (a[i] < a[p]) p = i;
    return a[p];
}

double max_doubles(const double *a, int n) {
    assert(n > 0);
    for (int i = 0; i < n; ++i) assert(isfinite(a[i]));
    int p = 0;
    for (int i = 1; i < n; ++i)
        if (a[i] > a[p]) p = i;
    return a[p];
}

int argmin_doubles(const double *a, int n) {
    assert(n > 0);
    for (int i = 0; i < n; ++i) assert(isfinite(a[i]));
    int p = 0;
    for (int i = 1; i < n; ++i)
        if (a[i] < a[p]) p = i;
    return p;
}

int argmax_doubles(const double *a, int n) {
    assert(n > 0);
    for (int i = 0; i < n; ++i) assert(isfinite(a[i]));
    int p = 0;
    for (int i = 1; i < n; ++i)
        if (a[i] > a[p]) p = i;
    return p;
}

// ---- GROUP:statistics | 均值、方差与标准差 ----
double mean_ints(const int *a, int n) {
    assert(n > 0);
    long double total = 0;
    for (int i = 0; i < n; ++i) total += a[i];
    return (double)(total / n);
}

double variance_ints(const int *a, int n) {
    assert(n > 0);
    long double total = 0;
    for (int i = 0; i < n; ++i) total += a[i];
    long double mean = total / n;
    long double sum = 0;
    for (int i = 0; i < n; ++i) {
        long double d = (long double)a[i] - mean;
        sum += d*d;
    }
    return (double)(sum/n);
}

double stddev_ints(const int *a, int n) {
    return sqrt(variance_ints(a, n));
}

double mean_lls(const long long *a, int n) {
    assert(n > 0);
    long double total = 0;
    for (int i = 0; i < n; ++i) total += (long double)a[i];
    return (double)(total / n);
}

double variance_lls(const long long *a, int n) {
    assert(n > 0);
    long double total = 0;
    for (int i = 0; i < n; ++i) total += (long double)a[i];
    long double mean = total / n, squared = 0;
    for (int i = 0; i < n; ++i) {
        long double d = (long double)a[i] - mean;
        squared += d * d;
    }
    return (double)(squared / n);
}

double stddev_lls(const long long *a, int n) {
    return sqrt(variance_lls(a, n));
}

double mean_doubles(const double *a,int n) {
    assert(n > 0);
    for (int i = 0; i < n; ++i) assert(isfinite(a[i]));
    long double total=0;
    for(int i=0;i<n;++i)total+=(long double)a[i];
    return (double)(total/n);
}

double variance_doubles(const double *a, int n) {
    assert(n > 0);
    for (int i = 0; i < n; ++i) assert(isfinite(a[i]));
    long double total = 0;
    for (int i = 0; i < n; ++i) total += (long double)a[i];
    long double mean = total / n, squared = 0;
    for (int i = 0; i < n; ++i) {
        long double delta = (long double)a[i] - mean;
        squared += delta * delta;
    }
    double result = (double)(squared / n);
    if (!isfinite(result)) abort();
    return result;
}

double stddev_doubles(const double *a, int n) {
    return sqrt(variance_doubles(a, n));
}

// ---- GROUP:median | 中位数 ----
#include <stdint.h>

int median_cmp_int(const void *a, const void *b) {
    int x = *(const int *)a, y = *(const int *)b;
    return (x > y) - (x < y);
}

double median_ints(const int *a, int n) {
    assert(n > 0);
    if ((size_t)n > SIZE_MAX / sizeof(int))
        abort();
    int *copy = (int *)malloc((size_t)n*sizeof(int));
    if (!copy) abort();
    memcpy(copy, a, (size_t)n*sizeof(int));
    qsort(copy, (size_t)n, sizeof(int), median_cmp_int);
    double result;
    if (n & 1) result = copy[n/2];
    else result = ((double)copy[n/2-1] + (double)copy[n/2])/2.0;
    free(copy);
    return result;
}

int median_cmp_ll(const void *pa,const void *pb) {
    long long a=*(const long long *)pa,b=*(const long long *)pb;
    return (a>b)-(a<b);
}

double median_lls(const long long *a, int n) {
    assert(n > 0);
    if ((size_t)n > SIZE_MAX / sizeof(long long))
        abort();
    long long *temp = (long long *)malloc((size_t)n * sizeof(*temp));
    if (!temp) abort();
    memcpy(temp, a, (size_t)n * sizeof(*temp));
    qsort(temp, (size_t)n, sizeof(*temp), median_cmp_ll);
    double result = (n & 1) ? (double)temp[n / 2]
        : (double)(((long double)temp[n / 2 - 1] +
                    (long double)temp[n / 2]) / 2);
    free(temp);
    return result;
}

int median_cmp_double(const void *pa,const void *pb) {
    double a=*(const double *)pa,b=*(const double *)pb;
    return (a>b)-(a<b);
}

double median_doubles(const double *a, int n) {
    assert(n > 0);
    for (int i = 0; i < n; ++i) assert(isfinite(a[i]));
    if ((size_t)n > SIZE_MAX / sizeof(double))
        abort();
    double *temp = (double *)malloc((size_t)n * sizeof(*temp));
    if (!temp) abort();
    memcpy(temp, a, (size_t)n * sizeof(*temp));
    qsort(temp, (size_t)n, sizeof(*temp), median_cmp_double);
    double result = (n & 1) ? temp[n / 2]
        : (double)(((long double)temp[n / 2 - 1] +
                    (long double)temp[n / 2]) / 2);
    free(temp);
    return result;
}

double median_sorted_ints(const int *a, int n) {
    assert(n > 0);
    return n % 2 ? (double)a[n / 2] : (double)a[n / 2 - 1] / 2.0 + (double)a[n / 2] / 2.0;
}

double median_sorted_lls(const long long *a, int n) {
    assert(n > 0);
    return n % 2 ? (double)a[n / 2] : (double)a[n / 2 - 1] / 2.0 + (double)a[n / 2] / 2.0;
}

double median_sorted_doubles(const double *a, int n) {
    assert(n > 0);
    return n % 2 ? (double)a[n / 2] : (double)a[n / 2 - 1] / 2.0 + (double)a[n / 2] / 2.0;
}

// ---- GROUP:frequency | 频数统计 ----
void frequency_ints(const int *values, int n,
                                       int *frequency, int max_value,
                                       size_t capacity) {
    if(n<0 || max_value<0 || (size_t)max_value>=capacity)
        abort();
    for(int x=0;x<=max_value;++x)frequency[x]=0;
    for(int i=0;i<n;++i) {
        int x=values[i];
        if(x<0 || x>max_value)
            abort();
        
        ++frequency[x];
    }
}

// ===== 数组排序与查找 =====

// ---- GROUP:sort | 数组排序 ----
int cmp_int_asc(const void *pa, const void *pb) {
    int a = *(const int *)pa, b = *(const int *)pb;
    return (a > b) - (a < b);
}

void sort_ints(int *a, int n) {
    assert(n >= 0);
    if (n > 1) qsort(a, (size_t)n, sizeof(*a), cmp_int_asc);
}

int cmp_int_desc(const void *pa, const void *pb) {
    int a = *(const int *)pa, b = *(const int *)pb;
    return (a < b) - (a > b);
}

void sort_ints_desc(int *a, int n) {
    assert(n >= 0);
    if (n > 1) qsort(a, (size_t)n, sizeof(*a), cmp_int_desc);
}

int cmp_ll_asc(const void *pa, const void *pb) {
    long long a = *(const long long *)pa, b = *(const long long *)pb;
    return (a > b) - (a < b);
}

void sort_lls(long long *a, int n) {
    assert(n >= 0);
    if (n > 1) qsort(a, (size_t)n, sizeof(*a), cmp_ll_asc);
}

int cmp_ll_desc(const void *pa, const void *pb) {
    long long a = *(const long long *)pa, b = *(const long long *)pb;
    return (a < b) - (a > b);
}

void sort_lls_desc(long long *a, int n) {
    assert(n >= 0);
    if (n > 1) qsort(a, (size_t)n, sizeof(*a), cmp_ll_desc);
}

int cmp_double_asc(const void *pa, const void *pb) {
    double a = *(const double *)pa, b = *(const double *)pb;
    return (a > b) - (a < b);
}

void sort_doubles(double *a, int n) {
    assert(n >= 0);
    for (int i = 0; i < n; ++i) assert(isfinite(a[i]));
    if (n > 1) qsort(a, (size_t)n, sizeof(*a), cmp_double_asc);
}

int cmp_double_desc(const void *pa, const void *pb) {
    double a = *(const double *)pa, b = *(const double *)pb;
    return (a < b) - (a > b);
}

void sort_doubles_desc(double *a, int n) {
    assert(n >= 0);
    for (int i = 0; i < n; ++i) assert(isfinite(a[i]));
    if (n > 1) qsort(a, (size_t)n, sizeof(*a), cmp_double_desc);
}

// ---- GROUP:unique | 冒泡排序与去重 ----
void bubble_sort_ints(int *a, int n) {
    assert(n >= 0);
    for (int end = n; end > 1; --end) {
        bool changed = false;
        for (int j = 1; j < end; ++j) if (a[j-1] > a[j]) {
            int temp = a[j-1]; a[j-1] = a[j]; a[j] = temp;
            changed = true;
        }
        if (!changed) break;
    }
}

int unique_sorted_ints(int *a, int n) {
    assert(n >= 0);
    if (!n) return 0;
    int write = 1;
    for (int i = 1; i < n; ++i)
        if (a[i] != a[write-1]) a[write++] = a[i];
    return write;
}

int unique_ints(int *a, int n) {
    assert(n >= 0);
    int write = 0;
    for (int i = 0; i < n; ++i) {
        bool found = false;
        for (int j = 0; j < write; ++j)
            if (a[j] == a[i]) { found = true; break; }
        if (!found) a[write++] = a[i];
    }
    return write;
}

int unique_sorted_lls(long long *a, int n) {
    assert(n >= 0);
    if (n == 0) return 0;
    int count = 1;
    for (int i = 1; i < n; ++i)
        if (a[i] != a[count - 1]) a[count++] = a[i];
    return count;
}

int unique_lls(long long *a, int n) {
    assert(n >= 0);
    int count = 0;
    for (int i = 0; i < n; ++i) {
        int j = 0;
        while (j < count && a[j] != a[i]) ++j;
        if (j == count) a[count++] = a[i];
    }
    return count;
}

int unique_sorted_doubles(double *a, int n) {
    assert(n >= 0);
    for (int i = 0; i < n; ++i) assert(isfinite(a[i]));
    if (n == 0) return 0;
    int count = 1;
    for (int i = 1; i < n; ++i)
        if (a[i] != a[count - 1]) a[count++] = a[i];
    return count;
}

int unique_doubles(double *a, int n) {
    assert(n >= 0);
    for (int i = 0; i < n; ++i) assert(isfinite(a[i]));
    int count = 0;
    for (int i = 0; i < n; ++i) {
        int j = 0;
        while (j < count && a[j] != a[i]) ++j;
        if (j == count) a[count++] = a[i];
    }
    return count;
}

void bubble_sort_lls(long long *a, int n) {
    assert(n >= 0);
    for (int end = n; end > 1; --end) {
        bool changed = false;
        for (int j = 1; j < end; ++j) if (a[j-1] > a[j]) {
            long long temp = a[j-1]; a[j-1] = a[j]; a[j] = temp;
            changed = true;
        }
        if (!changed) break;
    }
}

void bubble_sort_doubles(double *a, int n) {
    assert(n >= 0);
    for (int end = n; end > 1; --end) {
        bool changed = false;
        for (int j = 1; j < end; ++j) if (a[j-1] > a[j]) {
            double temp = a[j-1]; a[j-1] = a[j]; a[j] = temp;
            changed = true;
        }
        if (!changed) break;
    }
}

// ---- GROUP:argsort | 间接排序 ----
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

typedef struct { long long value; int index; } LLIndexPair;

int ll_index_compare(const void *left, const void *right) {
    const LLIndexPair *a = (const LLIndexPair *)left;
    const LLIndexPair *b = (const LLIndexPair *)right;
    if (a->value != b->value)
        return (a->value > b->value) - (a->value < b->value);
    return (a->index > b->index) - (a->index < b->index);
}

void argsort_lls(const long long *a, int n, int *order,
                                     size_t capacity) {
    if (n < 0 || (size_t)n > capacity)
        abort();
    if (n == 0) return;
    if (!a || !order) abort();
    if ((size_t)n > SIZE_MAX / sizeof(LLIndexPair))
        abort();
    LLIndexPair *pairs = (LLIndexPair *)malloc(
        (size_t)n * sizeof(*pairs));
    if (!pairs) abort();
    for (int i = 0; i < n; ++i) {
        pairs[i].value = a[i];
        pairs[i].index = i;
    }
    qsort(pairs, (size_t)n, sizeof(*pairs), ll_index_compare);
    for (int i = 0; i < n; ++i) order[i] = pairs[i].index;
    free(pairs);
}

typedef struct { double value; int index; } DoubleIndexPair;

int double_index_compare(const void *left, const void *right) {
    const DoubleIndexPair *a = (const DoubleIndexPair *)left;
    const DoubleIndexPair *b = (const DoubleIndexPair *)right;
    if (a->value != b->value)
        return (a->value > b->value) - (a->value < b->value);
    return (a->index > b->index) - (a->index < b->index);
}

void argsort_doubles(const double *a, int n, int *order,
                                     size_t capacity) {
    if (n < 0 || (size_t)n > capacity)
        abort();
    if (n == 0) return;
    if (!a || !order) abort();
    if ((size_t)n > SIZE_MAX / sizeof(DoubleIndexPair))
        abort();
    DoubleIndexPair *pairs = (DoubleIndexPair *)malloc(
        (size_t)n * sizeof(*pairs));
    if (!pairs) abort();
    for (int i = 0; i < n; ++i) {
        pairs[i].value = a[i];
        pairs[i].index = i;
    }
    qsort(pairs, (size_t)n, sizeof(*pairs), double_index_compare);
    for (int i = 0; i < n; ++i) order[i] = pairs[i].index;
    free(pairs);
}

// ---- GROUP:linear | 线性查找与计数 ----
int find_ints(const int *a, int n, int key) {
    assert(n >= 0);
    for (int i = 0; i < n; ++i) if (a[i] == key) return i;
    return -1;
}

int find_range_ints(const int *a, int begin, int end, int key) {
    assert(begin >= 0 && end >= begin);
    for (int i = begin; i < end; ++i) if (a[i] == key) return i;
    return -1;
}

int find_last_ints(const int *a, int n, int key) {
    assert(n >= 0);
    for (int i = n; i > 0; ) if (a[--i] == key) return i;
    return -1;
}

int find_last_range_ints(const int *a, int begin, int end, int key) {
    assert(begin >= 0 && end >= begin);
    for (int i = end; i > begin; ) if (a[--i] == key) return i;
    return -1;
}

int count_ints(const int *a, int n, int key) {
    assert(n >= 0);
    int count = 0;
    for (int i = 0; i < n; ++i) if (a[i] == key) ++count;
    return count;
}

int count_range_ints(const int *a, int begin, int end, int key) {
    assert(begin >= 0 && end >= begin);
    int count = 0;
    for (int i = begin; i < end; ++i) if (a[i] == key) ++count;
    return count;
}

int find_lls(const long long *a, int n, long long key) {
    assert(n >= 0);
    for (int i = 0; i < n; ++i) if (a[i] == key) return i;
    return -1;
}

int find_range_lls(const long long *a, int begin, int end, long long key) {
    assert(begin >= 0 && end >= begin);
    for (int i = begin; i < end; ++i) if (a[i] == key) return i;
    return -1;
}

int find_last_lls(const long long *a, int n, long long key) {
    assert(n >= 0);
    for (int i = n; i > 0; ) if (a[--i] == key) return i;
    return -1;
}

int find_last_range_lls(const long long *a, int begin, int end, long long key) {
    assert(begin >= 0 && end >= begin);
    for (int i = end; i > begin; ) if (a[--i] == key) return i;
    return -1;
}

int count_lls(const long long *a, int n, long long key) {
    assert(n >= 0);
    int count = 0;
    for (int i = 0; i < n; ++i) if (a[i] == key) ++count;
    return count;
}

int count_range_lls(const long long *a, int begin, int end, long long key) {
    assert(begin >= 0 && end >= begin);
    int count = 0;
    for (int i = begin; i < end; ++i) if (a[i] == key) ++count;
    return count;
}

int find_doubles(const double *a, int n, double key) {
    assert(n >= 0);
    for (int i = 0; i < n; ++i) if (a[i] == key) return i;
    return -1;
}

int find_range_doubles(const double *a, int begin, int end, double key) {
    assert(begin >= 0 && end >= begin);
    for (int i = begin; i < end; ++i) if (a[i] == key) return i;
    return -1;
}

int find_last_doubles(const double *a, int n, double key) {
    assert(n >= 0);
    for (int i = n; i > 0; ) if (a[--i] == key) return i;
    return -1;
}

int find_last_range_doubles(const double *a, int begin, int end, double key) {
    assert(begin >= 0 && end >= begin);
    for (int i = end; i > begin; ) if (a[--i] == key) return i;
    return -1;
}

int count_doubles(const double *a, int n, double key) {
    assert(n >= 0);
    int count = 0;
    for (int i = 0; i < n; ++i) if (a[i] == key) ++count;
    return count;
}

int count_range_doubles(const double *a, int begin, int end, double key) {
    assert(begin >= 0 && end >= begin);
    int count = 0;
    for (int i = begin; i < end; ++i) if (a[i] == key) ++count;
    return count;
}

int find_uints(const unsigned int *a, int n, unsigned int key) {
    assert(n >= 0);
    for (int i = 0; i < n; ++i) if (a[i] == key) return i;
    return -1;
}

int find_range_uints(const unsigned int *a, int begin, int end, unsigned int key) {
    assert(begin >= 0 && end >= begin);
    for (int i = begin; i < end; ++i) if (a[i] == key) return i;
    return -1;
}

int find_last_uints(const unsigned int *a, int n, unsigned int key) {
    assert(n >= 0);
    for (int i = n; i > 0; ) if (a[--i] == key) return i;
    return -1;
}

int find_last_range_uints(const unsigned int *a, int begin, int end, unsigned int key) {
    assert(begin >= 0 && end >= begin);
    for (int i = end; i > begin; ) if (a[--i] == key) return i;
    return -1;
}

int count_uints(const unsigned int *a, int n, unsigned int key) {
    assert(n >= 0);
    int count = 0;
    for (int i = 0; i < n; ++i) if (a[i] == key) ++count;
    return count;
}

int count_range_uints(const unsigned int *a, int begin, int end, unsigned int key) {
    assert(begin >= 0 && end >= begin);
    int count = 0;
    for (int i = begin; i < end; ++i) if (a[i] == key) ++count;
    return count;
}

int find_ulls(const unsigned long long *a, int n, unsigned long long key) {
    assert(n >= 0);
    for (int i = 0; i < n; ++i) if (a[i] == key) return i;
    return -1;
}

int find_range_ulls(const unsigned long long *a, int begin, int end, unsigned long long key) {
    assert(begin >= 0 && end >= begin);
    for (int i = begin; i < end; ++i) if (a[i] == key) return i;
    return -1;
}

int find_last_ulls(const unsigned long long *a, int n, unsigned long long key) {
    assert(n >= 0);
    for (int i = n; i > 0; ) if (a[--i] == key) return i;
    return -1;
}

int find_last_range_ulls(const unsigned long long *a, int begin, int end, unsigned long long key) {
    assert(begin >= 0 && end >= begin);
    for (int i = end; i > begin; ) if (a[--i] == key) return i;
    return -1;
}

int count_ulls(const unsigned long long *a, int n, unsigned long long key) {
    assert(n >= 0);
    int count = 0;
    for (int i = 0; i < n; ++i) if (a[i] == key) ++count;
    return count;
}

int count_range_ulls(const unsigned long long *a, int begin, int end, unsigned long long key) {
    assert(begin >= 0 && end >= begin);
    int count = 0;
    for (int i = begin; i < end; ++i) if (a[i] == key) ++count;
    return count;
}

int find_chars(const char *a, int n, char key) {
    assert(n >= 0);
    for (int i = 0; i < n; ++i) if (a[i] == key) return i;
    return -1;
}

int find_range_chars(const char *a, int begin, int end, char key) {
    assert(begin >= 0 && end >= begin);
    for (int i = begin; i < end; ++i) if (a[i] == key) return i;
    return -1;
}

int find_last_chars(const char *a, int n, char key) {
    assert(n >= 0);
    for (int i = n; i > 0; ) if (a[--i] == key) return i;
    return -1;
}

int find_last_range_chars(const char *a, int begin, int end, char key) {
    assert(begin >= 0 && end >= begin);
    for (int i = end; i > begin; ) if (a[--i] == key) return i;
    return -1;
}

int count_chars(const char *a, int n, char key) {
    assert(n >= 0);
    int count = 0;
    for (int i = 0; i < n; ++i) if (a[i] == key) ++count;
    return count;
}

int count_range_chars(const char *a, int begin, int end, char key) {
    assert(begin >= 0 && end >= begin);
    int count = 0;
    for (int i = begin; i < end; ++i) if (a[i] == key) ++count;
    return count;
}

// ---- GROUP:search | 有序数组查找 ----
int lower_bound_ints(const int *a, int n, int key) {
    assert(n >= 0);
    int l = 0, r = n;
    while (l < r) {
        int m = l + (r - l) / 2;
        if (a[m] < key) l = m + 1;
        else r = m;
    }
    return l;
}

int upper_bound_ints(const int *a, int n, int key) {
    assert(n >= 0);
    int l = 0, r = n;
    while (l < r) {
        int m = l + (r - l) / 2;
        if (a[m] <= key) l = m + 1;
        else r = m;
    }
    return l;
}

int lower_bound_range_ints(const int *a, int begin, int end, int key) {
    assert(begin >= 0 && end >= begin);
    int l = begin, r = end;
    while (l < r) {
        int m = l + (r - l) / 2;
        if (a[m] < key) l = m + 1;
        else r = m;
    }
    return l;
}

int upper_bound_range_ints(const int *a, int begin, int end, int key) {
    assert(begin >= 0 && end >= begin);
    int l = begin, r = end;
    while (l < r) {
        int m = l + (r - l) / 2;
        if (a[m] <= key) l = m + 1;
        else r = m;
    }
    return l;
}

int find_sorted_ints(const int *a, int n, int key) {
    assert(n >= 0);
    int l = 0, r = n;
    while (l < r) {
        int m = l + (r - l) / 2;
        if (a[m] < key) l = m + 1;
        else r = m;
    }
    return l < n && a[l] == key ? l : -1;
}

int find_sorted_range_ints(const int *a, int begin, int end, int key) {
    assert(begin >= 0 && end >= begin);
    int l = begin, r = end;
    while (l < r) {
        int m = l + (r - l) / 2;
        if (a[m] < key) l = m + 1;
        else r = m;
    }
    return l < end && a[l] == key ? l : -1;
}

int find_last_sorted_ints(const int *a, int n, int key) {
    assert(n >= 0);
    int l = 0, r = n;
    while (l < r) {
        int m = l + (r - l) / 2;
        if (a[m] <= key) l = m + 1;
        else r = m;
    }
    return l > 0 && a[l - 1] == key ? l - 1 : -1;
}

int find_last_sorted_range_ints(const int *a, int begin, int end, int key) {
    assert(begin >= 0 && end >= begin);
    int l = begin, r = end;
    while (l < r) {
        int m = l + (r - l) / 2;
        if (a[m] <= key) l = m + 1;
        else r = m;
    }
    return l > begin && a[l - 1] == key ? l - 1 : -1;
}

int count_sorted_ints(const int *a, int n, int key) {
    assert(n >= 0);
    int l = 0, r = n;
    while (l < r) {
        int m = l + (r - l) / 2;
        if (a[m] < key) l = m + 1;
        else r = m;
    }
    int first = l;
    r = n;
    while (l < r) {
        int m = l + (r - l) / 2;
        if (a[m] <= key) l = m + 1;
        else r = m;
    }
    return l - first;
}

int count_sorted_range_ints(const int *a, int begin, int end, int key) {
    assert(begin >= 0 && end >= begin);
    int l = begin, r = end;
    while (l < r) {
        int m = l + (r - l) / 2;
        if (a[m] < key) l = m + 1;
        else r = m;
    }
    int first = l;
    r = end;
    while (l < r) {
        int m = l + (r - l) / 2;
        if (a[m] <= key) l = m + 1;
        else r = m;
    }
    return l - first;
}

int lower_bound_lls(const long long *a, int n, long long key) {
    assert(n >= 0);
    int l = 0, r = n;
    while (l < r) {
        int m = l + (r - l) / 2;
        if (a[m] < key) l = m + 1;
        else r = m;
    }
    return l;
}

int upper_bound_lls(const long long *a, int n, long long key) {
    assert(n >= 0);
    int l = 0, r = n;
    while (l < r) {
        int m = l + (r - l) / 2;
        if (a[m] <= key) l = m + 1;
        else r = m;
    }
    return l;
}

int lower_bound_range_lls(const long long *a, int begin, int end, long long key) {
    assert(begin >= 0 && end >= begin);
    int l = begin, r = end;
    while (l < r) {
        int m = l + (r - l) / 2;
        if (a[m] < key) l = m + 1;
        else r = m;
    }
    return l;
}

int upper_bound_range_lls(const long long *a, int begin, int end, long long key) {
    assert(begin >= 0 && end >= begin);
    int l = begin, r = end;
    while (l < r) {
        int m = l + (r - l) / 2;
        if (a[m] <= key) l = m + 1;
        else r = m;
    }
    return l;
}

int find_sorted_lls(const long long *a, int n, long long key) {
    assert(n >= 0);
    int l = 0, r = n;
    while (l < r) {
        int m = l + (r - l) / 2;
        if (a[m] < key) l = m + 1;
        else r = m;
    }
    return l < n && a[l] == key ? l : -1;
}

int find_sorted_range_lls(const long long *a, int begin, int end, long long key) {
    assert(begin >= 0 && end >= begin);
    int l = begin, r = end;
    while (l < r) {
        int m = l + (r - l) / 2;
        if (a[m] < key) l = m + 1;
        else r = m;
    }
    return l < end && a[l] == key ? l : -1;
}

int find_last_sorted_lls(const long long *a, int n, long long key) {
    assert(n >= 0);
    int l = 0, r = n;
    while (l < r) {
        int m = l + (r - l) / 2;
        if (a[m] <= key) l = m + 1;
        else r = m;
    }
    return l > 0 && a[l - 1] == key ? l - 1 : -1;
}

int find_last_sorted_range_lls(const long long *a, int begin, int end, long long key) {
    assert(begin >= 0 && end >= begin);
    int l = begin, r = end;
    while (l < r) {
        int m = l + (r - l) / 2;
        if (a[m] <= key) l = m + 1;
        else r = m;
    }
    return l > begin && a[l - 1] == key ? l - 1 : -1;
}

int count_sorted_lls(const long long *a, int n, long long key) {
    assert(n >= 0);
    int l = 0, r = n;
    while (l < r) {
        int m = l + (r - l) / 2;
        if (a[m] < key) l = m + 1;
        else r = m;
    }
    int first = l;
    r = n;
    while (l < r) {
        int m = l + (r - l) / 2;
        if (a[m] <= key) l = m + 1;
        else r = m;
    }
    return l - first;
}

int count_sorted_range_lls(const long long *a, int begin, int end, long long key) {
    assert(begin >= 0 && end >= begin);
    int l = begin, r = end;
    while (l < r) {
        int m = l + (r - l) / 2;
        if (a[m] < key) l = m + 1;
        else r = m;
    }
    int first = l;
    r = end;
    while (l < r) {
        int m = l + (r - l) / 2;
        if (a[m] <= key) l = m + 1;
        else r = m;
    }
    return l - first;
}

int lower_bound_doubles(const double *a, int n, double key) {
    assert(n >= 0);
    int l = 0, r = n;
    while (l < r) {
        int m = l + (r - l) / 2;
        if (a[m] < key) l = m + 1;
        else r = m;
    }
    return l;
}

int upper_bound_doubles(const double *a, int n, double key) {
    assert(n >= 0);
    int l = 0, r = n;
    while (l < r) {
        int m = l + (r - l) / 2;
        if (a[m] <= key) l = m + 1;
        else r = m;
    }
    return l;
}

int lower_bound_range_doubles(const double *a, int begin, int end, double key) {
    assert(begin >= 0 && end >= begin);
    int l = begin, r = end;
    while (l < r) {
        int m = l + (r - l) / 2;
        if (a[m] < key) l = m + 1;
        else r = m;
    }
    return l;
}

int upper_bound_range_doubles(const double *a, int begin, int end, double key) {
    assert(begin >= 0 && end >= begin);
    int l = begin, r = end;
    while (l < r) {
        int m = l + (r - l) / 2;
        if (a[m] <= key) l = m + 1;
        else r = m;
    }
    return l;
}

int find_sorted_doubles(const double *a, int n, double key) {
    assert(n >= 0);
    int l = 0, r = n;
    while (l < r) {
        int m = l + (r - l) / 2;
        if (a[m] < key) l = m + 1;
        else r = m;
    }
    return l < n && a[l] == key ? l : -1;
}

int find_sorted_range_doubles(const double *a, int begin, int end, double key) {
    assert(begin >= 0 && end >= begin);
    int l = begin, r = end;
    while (l < r) {
        int m = l + (r - l) / 2;
        if (a[m] < key) l = m + 1;
        else r = m;
    }
    return l < end && a[l] == key ? l : -1;
}

int find_last_sorted_doubles(const double *a, int n, double key) {
    assert(n >= 0);
    int l = 0, r = n;
    while (l < r) {
        int m = l + (r - l) / 2;
        if (a[m] <= key) l = m + 1;
        else r = m;
    }
    return l > 0 && a[l - 1] == key ? l - 1 : -1;
}

int find_last_sorted_range_doubles(const double *a, int begin, int end, double key) {
    assert(begin >= 0 && end >= begin);
    int l = begin, r = end;
    while (l < r) {
        int m = l + (r - l) / 2;
        if (a[m] <= key) l = m + 1;
        else r = m;
    }
    return l > begin && a[l - 1] == key ? l - 1 : -1;
}

int count_sorted_doubles(const double *a, int n, double key) {
    assert(n >= 0);
    int l = 0, r = n;
    while (l < r) {
        int m = l + (r - l) / 2;
        if (a[m] < key) l = m + 1;
        else r = m;
    }
    int first = l;
    r = n;
    while (l < r) {
        int m = l + (r - l) / 2;
        if (a[m] <= key) l = m + 1;
        else r = m;
    }
    return l - first;
}

int count_sorted_range_doubles(const double *a, int begin, int end, double key) {
    assert(begin >= 0 && end >= begin);
    int l = begin, r = end;
    while (l < r) {
        int m = l + (r - l) / 2;
        if (a[m] < key) l = m + 1;
        else r = m;
    }
    int first = l;
    r = end;
    while (l < r) {
        int m = l + (r - l) / 2;
        if (a[m] <= key) l = m + 1;
        else r = m;
    }
    return l - first;
}

int lower_bound_uints(const unsigned int *a, int n, unsigned int key) {
    assert(n >= 0);
    int l = 0, r = n;
    while (l < r) {
        int m = l + (r - l) / 2;
        if (a[m] < key) l = m + 1;
        else r = m;
    }
    return l;
}

int upper_bound_uints(const unsigned int *a, int n, unsigned int key) {
    assert(n >= 0);
    int l = 0, r = n;
    while (l < r) {
        int m = l + (r - l) / 2;
        if (a[m] <= key) l = m + 1;
        else r = m;
    }
    return l;
}

int lower_bound_range_uints(const unsigned int *a, int begin, int end, unsigned int key) {
    assert(begin >= 0 && end >= begin);
    int l = begin, r = end;
    while (l < r) {
        int m = l + (r - l) / 2;
        if (a[m] < key) l = m + 1;
        else r = m;
    }
    return l;
}

int upper_bound_range_uints(const unsigned int *a, int begin, int end, unsigned int key) {
    assert(begin >= 0 && end >= begin);
    int l = begin, r = end;
    while (l < r) {
        int m = l + (r - l) / 2;
        if (a[m] <= key) l = m + 1;
        else r = m;
    }
    return l;
}

int find_sorted_uints(const unsigned int *a, int n, unsigned int key) {
    assert(n >= 0);
    int l = 0, r = n;
    while (l < r) {
        int m = l + (r - l) / 2;
        if (a[m] < key) l = m + 1;
        else r = m;
    }
    return l < n && a[l] == key ? l : -1;
}

int find_sorted_range_uints(const unsigned int *a, int begin, int end, unsigned int key) {
    assert(begin >= 0 && end >= begin);
    int l = begin, r = end;
    while (l < r) {
        int m = l + (r - l) / 2;
        if (a[m] < key) l = m + 1;
        else r = m;
    }
    return l < end && a[l] == key ? l : -1;
}

int find_last_sorted_uints(const unsigned int *a, int n, unsigned int key) {
    assert(n >= 0);
    int l = 0, r = n;
    while (l < r) {
        int m = l + (r - l) / 2;
        if (a[m] <= key) l = m + 1;
        else r = m;
    }
    return l > 0 && a[l - 1] == key ? l - 1 : -1;
}

int find_last_sorted_range_uints(const unsigned int *a, int begin, int end, unsigned int key) {
    assert(begin >= 0 && end >= begin);
    int l = begin, r = end;
    while (l < r) {
        int m = l + (r - l) / 2;
        if (a[m] <= key) l = m + 1;
        else r = m;
    }
    return l > begin && a[l - 1] == key ? l - 1 : -1;
}

int count_sorted_uints(const unsigned int *a, int n, unsigned int key) {
    assert(n >= 0);
    int l = 0, r = n;
    while (l < r) {
        int m = l + (r - l) / 2;
        if (a[m] < key) l = m + 1;
        else r = m;
    }
    int first = l;
    r = n;
    while (l < r) {
        int m = l + (r - l) / 2;
        if (a[m] <= key) l = m + 1;
        else r = m;
    }
    return l - first;
}

int count_sorted_range_uints(const unsigned int *a, int begin, int end, unsigned int key) {
    assert(begin >= 0 && end >= begin);
    int l = begin, r = end;
    while (l < r) {
        int m = l + (r - l) / 2;
        if (a[m] < key) l = m + 1;
        else r = m;
    }
    int first = l;
    r = end;
    while (l < r) {
        int m = l + (r - l) / 2;
        if (a[m] <= key) l = m + 1;
        else r = m;
    }
    return l - first;
}

int lower_bound_ulls(const unsigned long long *a, int n, unsigned long long key) {
    assert(n >= 0);
    int l = 0, r = n;
    while (l < r) {
        int m = l + (r - l) / 2;
        if (a[m] < key) l = m + 1;
        else r = m;
    }
    return l;
}

int upper_bound_ulls(const unsigned long long *a, int n, unsigned long long key) {
    assert(n >= 0);
    int l = 0, r = n;
    while (l < r) {
        int m = l + (r - l) / 2;
        if (a[m] <= key) l = m + 1;
        else r = m;
    }
    return l;
}

int lower_bound_range_ulls(const unsigned long long *a, int begin, int end, unsigned long long key) {
    assert(begin >= 0 && end >= begin);
    int l = begin, r = end;
    while (l < r) {
        int m = l + (r - l) / 2;
        if (a[m] < key) l = m + 1;
        else r = m;
    }
    return l;
}

int upper_bound_range_ulls(const unsigned long long *a, int begin, int end, unsigned long long key) {
    assert(begin >= 0 && end >= begin);
    int l = begin, r = end;
    while (l < r) {
        int m = l + (r - l) / 2;
        if (a[m] <= key) l = m + 1;
        else r = m;
    }
    return l;
}

int find_sorted_ulls(const unsigned long long *a, int n, unsigned long long key) {
    assert(n >= 0);
    int l = 0, r = n;
    while (l < r) {
        int m = l + (r - l) / 2;
        if (a[m] < key) l = m + 1;
        else r = m;
    }
    return l < n && a[l] == key ? l : -1;
}

int find_sorted_range_ulls(const unsigned long long *a, int begin, int end, unsigned long long key) {
    assert(begin >= 0 && end >= begin);
    int l = begin, r = end;
    while (l < r) {
        int m = l + (r - l) / 2;
        if (a[m] < key) l = m + 1;
        else r = m;
    }
    return l < end && a[l] == key ? l : -1;
}

int find_last_sorted_ulls(const unsigned long long *a, int n, unsigned long long key) {
    assert(n >= 0);
    int l = 0, r = n;
    while (l < r) {
        int m = l + (r - l) / 2;
        if (a[m] <= key) l = m + 1;
        else r = m;
    }
    return l > 0 && a[l - 1] == key ? l - 1 : -1;
}

int find_last_sorted_range_ulls(const unsigned long long *a, int begin, int end, unsigned long long key) {
    assert(begin >= 0 && end >= begin);
    int l = begin, r = end;
    while (l < r) {
        int m = l + (r - l) / 2;
        if (a[m] <= key) l = m + 1;
        else r = m;
    }
    return l > begin && a[l - 1] == key ? l - 1 : -1;
}

int count_sorted_ulls(const unsigned long long *a, int n, unsigned long long key) {
    assert(n >= 0);
    int l = 0, r = n;
    while (l < r) {
        int m = l + (r - l) / 2;
        if (a[m] < key) l = m + 1;
        else r = m;
    }
    int first = l;
    r = n;
    while (l < r) {
        int m = l + (r - l) / 2;
        if (a[m] <= key) l = m + 1;
        else r = m;
    }
    return l - first;
}

int count_sorted_range_ulls(const unsigned long long *a, int begin, int end, unsigned long long key) {
    assert(begin >= 0 && end >= begin);
    int l = begin, r = end;
    while (l < r) {
        int m = l + (r - l) / 2;
        if (a[m] < key) l = m + 1;
        else r = m;
    }
    int first = l;
    r = end;
    while (l < r) {
        int m = l + (r - l) / 2;
        if (a[m] <= key) l = m + 1;
        else r = m;
    }
    return l - first;
}

int lower_bound_chars(const char *a, int n, char key) {
    assert(n >= 0);
    int l = 0, r = n;
    while (l < r) {
        int m = l + (r - l) / 2;
        if (a[m] < key) l = m + 1;
        else r = m;
    }
    return l;
}

int upper_bound_chars(const char *a, int n, char key) {
    assert(n >= 0);
    int l = 0, r = n;
    while (l < r) {
        int m = l + (r - l) / 2;
        if (a[m] <= key) l = m + 1;
        else r = m;
    }
    return l;
}

int lower_bound_range_chars(const char *a, int begin, int end, char key) {
    assert(begin >= 0 && end >= begin);
    int l = begin, r = end;
    while (l < r) {
        int m = l + (r - l) / 2;
        if (a[m] < key) l = m + 1;
        else r = m;
    }
    return l;
}

int upper_bound_range_chars(const char *a, int begin, int end, char key) {
    assert(begin >= 0 && end >= begin);
    int l = begin, r = end;
    while (l < r) {
        int m = l + (r - l) / 2;
        if (a[m] <= key) l = m + 1;
        else r = m;
    }
    return l;
}

int find_sorted_chars(const char *a, int n, char key) {
    assert(n >= 0);
    int l = 0, r = n;
    while (l < r) {
        int m = l + (r - l) / 2;
        if (a[m] < key) l = m + 1;
        else r = m;
    }
    return l < n && a[l] == key ? l : -1;
}

int find_sorted_range_chars(const char *a, int begin, int end, char key) {
    assert(begin >= 0 && end >= begin);
    int l = begin, r = end;
    while (l < r) {
        int m = l + (r - l) / 2;
        if (a[m] < key) l = m + 1;
        else r = m;
    }
    return l < end && a[l] == key ? l : -1;
}

int find_last_sorted_chars(const char *a, int n, char key) {
    assert(n >= 0);
    int l = 0, r = n;
    while (l < r) {
        int m = l + (r - l) / 2;
        if (a[m] <= key) l = m + 1;
        else r = m;
    }
    return l > 0 && a[l - 1] == key ? l - 1 : -1;
}

int find_last_sorted_range_chars(const char *a, int begin, int end, char key) {
    assert(begin >= 0 && end >= begin);
    int l = begin, r = end;
    while (l < r) {
        int m = l + (r - l) / 2;
        if (a[m] <= key) l = m + 1;
        else r = m;
    }
    return l > begin && a[l - 1] == key ? l - 1 : -1;
}

int count_sorted_chars(const char *a, int n, char key) {
    assert(n >= 0);
    int l = 0, r = n;
    while (l < r) {
        int m = l + (r - l) / 2;
        if (a[m] < key) l = m + 1;
        else r = m;
    }
    int first = l;
    r = n;
    while (l < r) {
        int m = l + (r - l) / 2;
        if (a[m] <= key) l = m + 1;
        else r = m;
    }
    return l - first;
}

int count_sorted_range_chars(const char *a, int begin, int end, char key) {
    assert(begin >= 0 && end >= begin);
    int l = begin, r = end;
    while (l < r) {
        int m = l + (r - l) / 2;
        if (a[m] < key) l = m + 1;
        else r = m;
    }
    int first = l;
    r = end;
    while (l < r) {
        int m = l + (r - l) / 2;
        if (a[m] <= key) l = m + 1;
        else r = m;
    }
    return l - first;
}

// ===== 数组区间与序列 =====

// ---- GROUP:sequence | 连续子段与序列 ----
long long max_subarray_sum_ints(const int *a, int n) {
    assert(n > 0);
    long long best = a[0], running = a[0];
    for (int i = 1; i < n; ++i) {
        running = running > 0 ? running + a[i] : a[i];
        if (running > best) best = running;
    }
    return best;
}

int longest_equal_run_ints(const int *a, int n) {
    assert(n >= 0);
    if (n == 0) return 0;
    int best = 1, run = 1;
    for (int i = 1; i < n; ++i) {
        run = a[i] == a[i-1] ? run+1 : 1;
        if (run > best) best = run;
    }
    return best;
}

int longest_plus_one_run_ints(const int *a, int n) {
    assert(n >= 0);
    if (n == 0) return 0;
    int best = 1, run = 1;
    for (int i = 1; i < n; ++i) {
        run = (long long)a[i] == (long long)a[i-1] + 1 ? run+1 : 1;
        if (run > best) best = run;
    }
    return best;
}

long long max_forward_diff_ints(const int *a, int n) {
    assert(n >= 2);
    int max_before = a[0];
    long long best = (long long)a[0] - a[1];
    for (int i = 1; i < n; ++i) {
        long long diff = (long long)max_before - a[i];
        if (diff > best) best = diff;
        if (a[i] > max_before) max_before = a[i];
    }
    return best;
}

#include <limits.h>

long long max_subarray_sum_lls(const long long *a, int n) {
    assert(n > 0);
    long long best = a[0], running = a[0];
    for (int i = 1; i < n; ++i) {
        running = running > 0 ? running + a[i] : a[i];
        if (running > best) best = running;
    }
    return best;
}

int longest_equal_run_lls(const long long *a, int n) {
    assert(n >= 0);
    if (n == 0) return 0;
    int best = 1, run = 1;
    for (int i = 1; i < n; ++i) {
        run = a[i] == a[i-1] ? run+1 : 1;
        if (run > best) best = run;
    }
    return best;
}

int longest_plus_one_run_lls(const long long *a, int n) {
    assert(n >= 0);
    if (n == 0) return 0;
    int best = 1, run = 1;
    for (int i = 1; i < n; ++i) {
        run = a[i-1] != LLONG_MAX && a[i] == a[i-1] + 1 ? run+1 : 1;
        if (run > best) best = run;
    }
    return best;
}

long long max_forward_diff_lls(const long long *a, int n) {
    assert(n >= 2);
    long long max_before = a[0];
    long long best = (long long)a[0] - a[1];
    for (int i = 1; i < n; ++i) {
        long long diff = (long long)max_before - a[i];
        if (diff > best) best = diff;
        if (a[i] > max_before) max_before = a[i];
    }
    return best;
}

double max_subarray_sum_doubles(const double *a, int n) {
    assert(n > 0);
    double best = a[0], running = a[0];
    for (int i = 1; i < n; ++i) {
        running = running > 0 ? running + a[i] : a[i];
        if (running > best) best = running;
    }
    return best;
}

int longest_equal_run_doubles(const double *a, int n) {
    assert(n >= 0);
    if (n == 0) return 0;
    int best = 1, run = 1;
    for (int i = 1; i < n; ++i) {
        run = a[i] == a[i-1] ? run+1 : 1;
        if (run > best) best = run;
    }
    return best;
}

double max_forward_diff_doubles(const double *a, int n) {
    assert(n >= 2);
    double max_before = a[0];
    double best = (double)a[0] - a[1];
    for (int i = 1; i < n; ++i) {
        double diff = (double)max_before - a[i];
        if (diff > best) best = diff;
        if (a[i] > max_before) max_before = a[i];
    }
    return best;
}

// ---- GROUP:prefix | 前缀和 ----
void build_prefix_ints(const int *a, int n, long long *prefix,
                       size_t capacity) {
    if (n < 0 || (size_t)n >= capacity || !prefix || (n && !a))
        abort();
    prefix[0] = 0;
    for (int i = 0; i < n; ++i)
        prefix[i + 1] = prefix[i] + a[i];
}

long long prefix_range_sum(const long long *prefix, int begin, int end) {
    assert(begin >= 0 && end >= begin);
    return prefix[end] - prefix[begin];
}

void build_prefix_lls(const long long *a, int n, long long *prefix,
                       size_t capacity) {
    if (n < 0 || (size_t)n >= capacity || !prefix || (n && !a))
        abort();
    prefix[0] = 0;
    for (int i = 0; i < n; ++i)
        prefix[i + 1] = prefix[i] + a[i];
}

void build_prefix_doubles(const double *a, int n, double *prefix,
                       size_t capacity) {
    if (n < 0 || (size_t)n >= capacity || !prefix || (n && !a))
        abort();
    prefix[0] = 0;
    for (int i = 0; i < n; ++i)
        prefix[i + 1] = prefix[i] + a[i];
}

double prefix_range_sum_doubles(const double *prefix, int begin, int end) {
    assert(begin >= 0 && end >= begin);
    return prefix[end] - prefix[begin];
}

// ---- GROUP:difference | 差分数组 ----
void build_diff_ints(const int *a, int n,
                                        long long *difference, size_t capacity) {
    if (n < 0 || (size_t)n >= capacity)
        abort();
    for (int i = 0; i < n; ++i)
        difference[i] = (long long)a[i] - (i ? (long long)a[i-1] : 0);
    difference[n] = 0;
}

void diff_range_add(long long *difference, int n,
                                  int begin, int end, long long delta) {
    if (n < 0 || begin < 0 || begin > end || end > n)
        abort();
    if (begin == end) return;
    difference[begin] = difference[begin] + delta;
    difference[end] = difference[end] - delta;
}

void diff_to_lls(const long long *difference, int n,
                                    long long *out, size_t capacity) {
    if (n < 0 || (size_t)n > capacity)
        abort();
    long long current = 0;
    for (int i = 0; i < n; ++i) {
        current = current + difference[i];
        out[i] = current;
    }
}

void build_diff_lls(const long long *a, int n,
                                        long long *difference, size_t capacity) {
    if (n < 0 || (size_t)n >= capacity)
        abort();
    for (int i = 0; i < n; ++i)
        difference[i] = (long long)a[i] - (i ? (long long)a[i-1] : 0);
    difference[n] = 0;
}

void build_diff_doubles(const double *a, int n,
                                        double *difference, size_t capacity) {
    if (n < 0 || (size_t)n >= capacity)
        abort();
    for (int i = 0; i < n; ++i)
        difference[i] = (double)a[i] - (i ? (double)a[i-1] : 0);
    difference[n] = 0;
}

void diff_range_add_doubles(double *difference, int n,
                                  int begin, int end, double delta) {
    if (n < 0 || begin < 0 || begin > end || end > n)
        abort();
    if (begin == end) return;
    difference[begin] = difference[begin] + delta;
    difference[end] = difference[end] - delta;
}

void diff_to_doubles(const double *difference, int n,
                                    double *out, size_t capacity) {
    if (n < 0 || (size_t)n > capacity)
        abort();
    double current = 0;
    for (int i = 0; i < n; ++i) {
        current = current + difference[i];
        out[i] = current;
    }
}

// ===== 字符串操作 =====

// ---- GROUP:strings | 字符串基础操作 ----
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

// ---- GROUP:stringedit | 字符串编辑 ----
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

// ---- GROUP:split | 字符串拆分与连接 ----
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

// ===== 整数与数位 =====

// ---- GROUP:integer | 整数运算 ----
#include <limits.h>

unsigned long long abs_ull(long long a) {
    return a >= 0 ? (unsigned long long)a : 0ULL - (unsigned long long)a;
}

unsigned long long gcd(long long a, long long b) {
    unsigned long long x = abs_ull(a), y = abs_ull(b);
    while (y) { unsigned long long r = x % y; x = y; y = r; }
    return x;
}

unsigned long long lcm(long long a, long long b) {
    unsigned long long x = abs_ull(a), y = abs_ull(b);
    if (!x || !y) return 0;
    unsigned long long k = x / gcd(a, b);
    if (k > ULLONG_MAX / y) abort();
    return k * y;
}

long long int_pow(long long base, unsigned int exponent) {
    long long result = 1;
    while (exponent) {
        if (exponent & 1U) result = result * base;
        exponent >>= 1U;
        if (exponent) base = base * base;
    }
    return result;
}

long long factorial_basic(int n) {
    assert(n >= 0 && n <= 20);
    long long result = 1;
    for (int i = 2; i <= n; ++i) result *= i;
    return result;
}

bool is_prime(long long n) {
    if (n < 2) return false;
    if (n % 2 == 0) return n == 2;
    for (long long d = 3; d <= n / d; d += 2)
        if (n % d == 0) return false;
    return true;
}

unsigned long long mod_add(unsigned long long a,
                                              unsigned long long b,
                                              unsigned long long mod) {
    return a >= mod - b ? a - (mod - b) : a + b;
}

unsigned long long mod_mul(unsigned long long a,
                                              unsigned long long b,
                                              unsigned long long mod) {
    unsigned long long result = 0;
    while (b) {
        if (b & 1ULL) result = mod_add(result, a, mod);
        b >>= 1U;
        if (b) a = mod_add(a, a, mod);
    }
    return result;
}

long long mod_pow(long long base, unsigned long long exponent,
                                long long modulus) {
    assert(modulus > 0);
    unsigned long long mod = (unsigned long long)modulus;
    long long reduced = base % modulus;
    if (reduced < 0) reduced += modulus;
    unsigned long long x = (unsigned long long)reduced, result = 1ULL % mod;
    while (exponent) {
        if (exponent & 1ULL) result = mod_mul(result, x, mod);
        exponent >>= 1U;
        if (exponent) x = mod_mul(x, x, mod);
    }
    return (long long)result;
}

// ---- GROUP:sieve | 埃氏筛 ----
void sieve_primes(unsigned char *flags, int limit,
                                     size_t capacity) {
    if (limit < 0 || (size_t)limit >= capacity || !flags)
        abort();
    for (int i = 0; i <= limit; ++i) flags[i] = (i >= 2);
    for (int p = 2; p <= limit / p; ++p) if (flags[p]) {
        for (int j = p * p; j <= limit;) {
            flags[j] = 0;
            if (j > limit - p) break;
            j += p;
        }
    }
}

// ---- GROUP:bits | 位运算 ----
int bit_get(unsigned long long x, int bit) {
    assert(bit >= 0 && bit < 64);
    return (int)((x >> bit) & 1ULL);
}

unsigned long long bit_set(unsigned long long x, int bit) {
    assert(bit >= 0 && bit < 64);
    return x | (1ULL << bit);
}

unsigned long long bit_clear(unsigned long long x, int bit) {
    assert(bit >= 0 && bit < 64);
    return x & ~(1ULL << bit);
}

unsigned long long bit_toggle(unsigned long long x, int bit) {
    assert(bit >= 0 && bit < 64);
    return x ^ (1ULL << bit);
}

int bit_count(unsigned long long x) {
    int count = 0;
    while (x) { x &= x - 1ULL; ++count; }
    return count;
}

bool is_power_of_two(unsigned long long x) {
    return x && !(x & (x - 1ULL));
}

int bit_lowest_set_index(unsigned long long x) {
    if (!x) return -1;
    int k = 0;
    while (!(x & 1ULL)) { x >>= 1U; ++k; }
    return k;
}

int bit_highest_set_index(unsigned long long x) {
    if (!x) return -1;
    int k = 0;
    while (x >>= 1U) ++k;
    return k;
}

unsigned long long bit_rotate_left(unsigned long long x, int count) {
    unsigned int n = (unsigned int)((count % 64 + 64) % 64);
    if (n == 0) return x;
    return (x << n) | (x >> (64U - n));
}

// ---- GROUP:base | 进制转换与数位 ----
#include <limits.h>

int digit_value(int c) {
    if (c >= '0' && c <= '9') return c-'0';
    if (c >= 'a' && c <= 'z') return c-'a'+10;
    if (c >= 'A' && c <= 'Z') return c-'A'+10;
    return -1;
}

long long base_to_int(const char *s, int base) {
    if (base < 2 || base > 36) abort();
    bool negative = false;
    if (*s == '+' || *s == '-') { negative = (*s == '-'); ++s; }
    if (!*s) abort();
    unsigned long long magnitude = 0;
    unsigned long long limit = (unsigned long long)LLONG_MAX + (negative ? 1ULL : 0ULL);
    for (; *s; ++s) {
        int digit = digit_value((unsigned char)*s);
        if (digit < 0 || digit >= base) abort();
        if (magnitude > (limit - (unsigned long long)digit)/(unsigned)base)
            abort();
        magnitude = magnitude*(unsigned)base + (unsigned)digit;
    }
    if (negative) {
        if (magnitude == (unsigned long long)LLONG_MAX+1ULL) return LLONG_MIN;
        return -(long long)magnitude;
    }
    return (long long)magnitude;
}

void int_to_base(long long value, int base,
                                    char *out, size_t capacity) {
    static const char digits[] = "0123456789abcdefghijklmnopqrstuvwxyz";
    if (base < 2 || base > 36 || !out || !capacity)
        abort();
    char reversed[70];
    size_t len = 0;
    bool negative = value < 0;
    unsigned long long magnitude = negative
        ? 0ULL - (unsigned long long)value : (unsigned long long)value;
    do {
        reversed[len++] = digits[magnitude % (unsigned)base];
        magnitude /= (unsigned)base;
    } while (magnitude);
    if (negative) reversed[len++] = '-';
    if (len >= capacity) abort();
    for (size_t i = 0; i < len; ++i) out[i] = reversed[len-1-i];
    out[len] = '\0';
}

int int_digit_count(long long n, int base) {
    if (base < 2 || base > 36) abort();
    unsigned long long x = n < 0 ? 0ULL-(unsigned long long)n : (unsigned long long)n;
    int count = 1;
    while (x >= (unsigned)base) { x /= (unsigned)base; ++count; }
    return count;
}

int int_digit_sum(long long n, int base) {
    if (base < 2 || base > 36) abort();
    unsigned long long x = n < 0 ? 0ULL-(unsigned long long)n : (unsigned long long)n;
    int total = 0;
    do { total += (int)(x % (unsigned)base); x /= (unsigned)base; } while (x);
    return total;
}

int int_digit_at(long long n, int base, int position) {
    if (base < 2 || base > 36 || position < 0)
        abort();
    unsigned long long x = n < 0 ? 0ULL-(unsigned long long)n : (unsigned long long)n;
    while (position-- && x) x /= (unsigned)base;
    return (int)(x % (unsigned)base);
}

int int_to_digits(long long value,int base,
                                      int *out,size_t capacity) {
    if(base<2 || base>36)abort();
    unsigned long long x=value<0?0ULL-(unsigned long long)value:(unsigned long
        long)value;
    int reversed[64],n=0;
    do {
        reversed[n++]=(int)(x%(unsigned)base);
        x/=(unsigned)base;
    }while(x);
    if((size_t)n>capacity)abort();
    for(int i=0;i<n;++i)out[i]=reversed[n-1-i];
    return n;
}

long long digits_to_int(const int *digits,int n,int base) {
    if(base<2 || base>36 || n<=0)abort();
    unsigned long long value=0;
    for(int i=0;i<n;++i) {
        if(digits[i]<0 || digits[i]>=base)
            abort();
        if(value>((unsigned long long)LLONG_MAX-(unsigned)digits[i])/(unsigned)base)
            abort();
        value=value*(unsigned)base+(unsigned)digits[i];
    }
    return (long long)value;
}

long long int_reverse_digits(long long n) {
    bool negative=n<0;
    unsigned long long x=negative?0ULL-(unsigned long long)n:(unsigned long long)n;
    unsigned long long limit=(unsigned long long)LLONG_MAX+(negative?1ULL:0ULL);
    unsigned long long result=0;
    do {
        unsigned long long digit=x%10ULL;
        if(result>(limit-digit)/10ULL)
            abort();
        result=result*10ULL+digit;
        x/=10ULL;
    }while(x);
    if(negative && result==(unsigned long long)LLONG_MAX+1ULL)return LLONG_MIN;
    return negative?-(long long)result:(long long)result;
}

// ===== 数值与高精度 =====

// ---- GROUP:numeric | 数值计算 ----
bool nearly_equal(double a, double b,
                                double absolute_tolerance,
                                double relative_tolerance) {
    if (!isfinite(a) || !isfinite(b) || absolute_tolerance < 0 ||
        relative_tolerance < 0 || !isfinite(absolute_tolerance) ||
        !isfinite(relative_tolerance))
        abort();
    double delta = fabs(a - b);
    double scale = fmax(fabs(a), fabs(b));
    return delta <= fmax(absolute_tolerance, relative_tolerance * scale);
}

double round_digits(double value, int digits) {
    if (!isfinite(value) || digits < -15 || digits > 15)
        abort();
    double scale = pow(10.0, (double)digits);
    double scaled = value * scale;
    if (!isfinite(scaled)) abort();
    return round(scaled) / scale;
}

double bisect_root(double (*f)(double), double left,
                                 double right, double tolerance, int iterations) {
    if(!f || !isfinite(left) || !isfinite(right) || left>=right ||
       !isfinite(tolerance) || tolerance<=0 || iterations<=0)
        abort();
    double a=f(left), b=f(right);
    if(!isfinite(a) || !isfinite(b))
        abort();
    if(a==0) return left;
    if(b==0) return right;
    if((a<0)==(b<0))
        abort();
    for(int i=0;i<iterations && right-left>tolerance;++i) {
        double mid=left+(right-left)/2;
        if(mid==left || mid==right)break;
        double value=f(mid);
        if(!isfinite(value))abort();
        if(value==0)return mid;
        if((value<0)==(a<0)) { left=mid; a=value; }
        else { right=mid; b=value; }
    }
    return left+(right-left)/2;
}

int first_true_int(int begin, int end,
                                  bool (*predicate)(int)) {
    if (begin > end || !predicate)
        abort();
    int left = begin, right = end;
    while (left < right) {
        int middle = (int)((long long)left +
                           ((long long)right - left) / 2LL);
        if (predicate(middle)) right = middle;
        else left = middle + 1;
    }
    return left;
}

long long poly_eval_lls(const long long *coefficients,
                                      int count, long long x) {
    if(count<=0)abort();
    long long result=coefficients[count-1];
    for(int i=count-2;i>=0;--i) {
        long long product=result*x;
        result=product+coefficients[i];
    }
    return result;
}

// ---- GROUP:complex | 复数运算 ----
typedef struct { double re, im; } Complex;

Complex complex_new(double real, double imaginary) {
    Complex z = {real, imaginary};
    return z;
}

Complex complex_add(Complex a, Complex b) {
    return complex_new(a.re + b.re, a.im + b.im);
}

Complex complex_sub(Complex a, Complex b) {
    return complex_new(a.re - b.re, a.im - b.im);
}

Complex complex_mul(Complex a, Complex b) {
    return complex_new(a.re*b.re - a.im*b.im, a.re*b.im + a.im*b.re);
}

Complex complex_div(Complex a, Complex b) {
    if (b.re == 0 && b.im == 0) abort();
    if (fabs(b.re) >= fabs(b.im)) {
        double r = b.im / b.re;
        double den = b.re + b.im * r;
        return complex_new((a.re + a.im*r)/den, (a.im - a.re*r)/den);
    }
    double r = b.re / b.im;
    double den = b.im + b.re * r;
    return complex_new((a.re*r + a.im)/den, (a.im*r - a.re)/den);
}

double complex_abs(Complex z) {
    return hypot(z.re, z.im);
}

void complex_print(Complex z, int digits, const char *end) {
    assert(digits >= 0);
    print_double(z.re, digits, " ");
    print_double(z.im, digits, end);
}

// ---- GROUP:bigint | 高精度整数 ----
#define EXAM_BIGINT_CAP 2048

typedef struct {
    int sign, len;
    unsigned char d[EXAM_BIGINT_CAP];
} BigInt;

void bigint_zero(BigInt *out) {
    assert(out);
    memset(out, 0, sizeof(*out));
    out->len = 1;
}

void bigint_normalize(BigInt *a) {
    while (a->len > 1 && !a->d[a->len-1]) --a->len;
    if (a->len == 1 && !a->d[0]) a->sign = 0;
    else if (!a->sign) a->sign = 1;
}

int bigint_cmp_abs(const BigInt *a, const BigInt *b) {
    if (a->len != b->len) return (a->len > b->len) ? 1 : -1;
    for (int i = a->len - 1; i >= 0; --i)
        if (a->d[i] != b->d[i]) return (a->d[i] > b->d[i]) ? 1 : -1;
    return 0;
}

void bigint_add_abs(BigInt *out, const BigInt *a,
                                       const BigInt *b) {
    bigint_zero(out);
    int n = a->len > b->len ? a->len : b->len;
    int carry = 0;
    for (int i = 0; i < n; ++i) {
        int value = (i < a->len ? a->d[i] : 0) +
                    (i < b->len ? b->d[i] : 0) + carry;
        out->d[i] = (unsigned char)(value % 10);
        carry = value / 10;
    }
    out->len = n;
    if (carry) {
        if (n >= EXAM_BIGINT_CAP) abort();
        out->d[out->len++] = (unsigned char)carry;
    }
    out->sign = 1;
    bigint_normalize(out);
}

void bigint_sub_abs(BigInt *out, const BigInt *a,
                                       const BigInt *b) {
    bigint_zero(out);
    out->len = a->len;
    int borrow = 0;
    for (int i = 0; i < a->len; ++i) {
        int value = a->d[i] - (i < b->len ? b->d[i] : 0) - borrow;
        borrow = value < 0;
        if (borrow) value += 10;
        out->d[i] = (unsigned char)value;
    }
    out->sign = 1;
    bigint_normalize(out);
}

void bigint_sub_abs_inplace(BigInt *a, const BigInt *b) {
    int borrow = 0;
    for (int i = 0; i < a->len; ++i) {
        int value = a->d[i] - (i < b->len ? b->d[i] : 0) - borrow;
        borrow = value < 0;
        if (borrow) value += 10;
        a->d[i] = (unsigned char)value;
    }
    bigint_normalize(a);
}

void bigint_from_str(BigInt *out, const char *text) {
    if (!text || !out) abort();
    bool negative = false;
    if (*text == '+' || *text == '-') { negative = *text == '-'; ++text; }
    if (!*text) abort();
    size_t len = strlen(text);
    if (len > EXAM_BIGINT_CAP) abort();
    BigInt temp;
    bigint_zero(&temp);
    temp.len = (int)len;
    temp.sign = negative ? -1 : 1;
    for (size_t i = 0; i < len; ++i) {
        char c = text[len-1-i];
        if (c < '0' || c > '9') abort();
        temp.d[i] = (unsigned char)(c-'0');
    }
    bigint_normalize(&temp);
    *out = temp;
}

void bigint_from_ll(BigInt *out, long long value) {
    assert(out);
    BigInt temp;
    bigint_zero(&temp);
    unsigned long long x = value < 0 ? 0ULL-(unsigned long long)value :
                                              (unsigned long long)value;
    int n = 0;
    do {
        if (n >= EXAM_BIGINT_CAP) abort();
        temp.d[n++] = (unsigned char)(x % 10ULL);
        x /= 10ULL;
    } while (x);
    temp.len = n;
    temp.sign = value == 0 ? 0 : (value < 0 ? -1 : 1);
    *out = temp;
}

void bigint_to_str(const BigInt *a, char *out,
                                      size_t capacity) {
    if (!a || !out) abort();
    size_t required = (size_t)a->len + (a->sign < 0 ? 1U : 0U) + 1U;
    if (required > capacity) abort();
    size_t pos = 0;
    if (a->sign < 0) out[pos++] = '-';
    for (int i = a->len - 1; i >= 0; --i) out[pos++] = (char)('0'+a->d[i]);
    out[pos] = '\0';
}

void bigint_print(const BigInt *a, const char *end) {
    if (!a || !end) abort();
    if (a->sign < 0) putchar('-');
    for (int i = a->len - 1; i >= 0; --i)
        putchar('0' + a->d[i]);
    fputs(end, stdout);
}

int bigint_compare(const BigInt *a, const BigInt *b) {
    if (a->sign != b->sign) return (a->sign > b->sign) ? 1 : -1;
    if (!a->sign) return 0;
    int cmp = bigint_cmp_abs(a, b);
    return a->sign > 0 ? cmp : -cmp;
}

void bigint_add(BigInt *out, const BigInt *a,
                               const BigInt *b) {
    assert(out && a && b);
    BigInt result;
    if (!a->sign) result = *b;
    else if (!b->sign) result = *a;
    else if (a->sign == b->sign) {
        bigint_add_abs(&result, a, b);
        if (result.sign) result.sign = a->sign;
    } else {
        int cmp = bigint_cmp_abs(a, b);
        if (cmp == 0) bigint_zero(&result);
        else if (cmp > 0) {
            bigint_sub_abs(&result, a, b);
            result.sign = a->sign;
        } else {
            bigint_sub_abs(&result, b, a);
            result.sign = b->sign;
        }
    }
    *out = result;
}

void bigint_sub(BigInt *out, const BigInt *a,
                               const BigInt *b) {
    assert(out && a && b);
    BigInt inverted = *b;
    inverted.sign = -inverted.sign;
    bigint_add(out, a, &inverted);
}

void bigint_mul(BigInt *out, const BigInt *a,
                               const BigInt *b) {
    assert(out && a && b);
    BigInt result;
    bigint_zero(&result);
    if (!a->sign || !b->sign) { *out = result; return; }
    if (a->len + b->len - 1 > EXAM_BIGINT_CAP)
        abort();
    for (int i = 0; i < a->len; ++i) {
        int carry = 0, j = 0;
        for (; j < b->len || carry; ++j) {
            int position = i+j;
            if (position >= EXAM_BIGINT_CAP) abort();
            int value = result.d[position] + carry +
                (j < b->len ? a->d[i] * b->d[j] : 0);
            result.d[position] = (unsigned char)(value % 10);
            carry = value / 10;
        }
    }
    int size = a->len+b->len;
    result.len = size <= EXAM_BIGINT_CAP ? size : EXAM_BIGINT_CAP;
    result.sign = a->sign*b->sign;
    bigint_normalize(&result);
    *out = result;
}

void bigint_mul_small(BigInt *out, const BigInt *a, int factor) {
    if (!out || !a) abort();
    if (factor == 0 || !a->sign) { bigint_zero(out); return; }
    unsigned long long x = factor < 0 ? 0ULL-(unsigned long long)factor :
        (unsigned)factor;
    BigInt result;
    bigint_zero(&result);
    unsigned long long carry = 0;
    int i = 0;
    for (; i < a->len || carry; ++i) {
        if (i >= EXAM_BIGINT_CAP) abort();
        unsigned long long value = carry +
            (i < a->len ? (unsigned long long)a->d[i]*x : 0ULL);
        result.d[i] = (unsigned char)(value%10ULL);
        carry = value/10ULL;
    }
    result.len = i;
    result.sign = a->sign * (factor < 0 ? -1 : 1);
    bigint_normalize(&result);
    *out = result;
}

void bigint_div_small(BigInt *quotient, int *remainder,
                                    const BigInt *a, int divisor) {
    if (!quotient || !remainder || !a || divisor == 0)
        abort();
    unsigned long long x = divisor < 0 ? 0ULL-(unsigned long long)divisor :
        (unsigned)divisor;
    BigInt result;
    bigint_zero(&result);
    result.len = a->len;
    unsigned long long carry = 0;
    for (int i = a->len-1; i >= 0; --i) {
        unsigned long long current = carry*10ULL + a->d[i];
        result.d[i] = (unsigned char)(current/x);
        carry = current%x;
    }
    result.sign = a->sign*(divisor < 0 ? -1 : 1);
    bigint_normalize(&result);
    *quotient = result;
    *remainder = (int)carry*(a->sign < 0 ? -1 : 1);
}

void bigint_divmod(BigInt *quotient, BigInt *remainder,
                                 const BigInt *a, const BigInt *b) {
    if (!quotient || !remainder || !a || !b || quotient == remainder)
        abort();
    if (!b->sign) abort();
    BigInt q, r;
    bigint_zero(&q);
    bigint_zero(&r);
    q.len = a->len;
    for (int i = a->len-1; i >= 0; --i) {
        if (r.len == EXAM_BIGINT_CAP && r.sign)
            abort();
        if (r.sign) {
            for (int j = r.len; j > 0; --j) r.d[j] = r.d[j-1];
            ++r.len;
        }
        r.d[0] = a->d[i];
        r.sign = 1;
        bigint_normalize(&r);
        int digit = 0;
        while (bigint_cmp_abs(&r, b) >= 0) {
            bigint_sub_abs_inplace(&r, b);
            ++digit;
            if (digit > 9) abort();
        }
        q.d[i] = (unsigned char)digit;
    }
    q.sign = a->sign * b->sign;
    r.sign = a->sign;
    bigint_normalize(&q);
    bigint_normalize(&r);
    *quotient = q;
    *remainder = r;
}

void bigint_factorial(BigInt *out, int n) {
    if (!out || n < 0) abort();
    BigInt result;
    bigint_zero(&result);
    result.d[0] = 1;
    result.sign = 1;
    for (int i = 2; i <= n; ++i)
        bigint_mul_small(&result, &result, i);
    *out = result;
}

bool try_read_bigint(BigInt *out) {
    int c;
    do c = getchar(); while (isspace(c));
    if (c == EOF) return false;
    ungetc(c, stdin);
    char s[EXAM_BIGINT_CAP + 2];
    read_word(s, sizeof s);
    bigint_from_str(out, s);
    return true;
}

void read_bigint(BigInt *out) {
    char s[EXAM_BIGINT_CAP + 2];
    read_word(s, sizeof s);
    bigint_from_str(out, s);
}

// ===== 日期与时刻 =====

// ---- GROUP:date | 日期计算 ----
typedef struct { int year, month, day; } Date;

bool date_is_leap(int year) {
    return year % 4 == 0 && (year % 100 != 0 || year % 400 == 0);
}

int date_days_in_month(int year, int month) {
    const int days[] = {0,31,28,31,30,31,30,31,31,30,31,30,31};
    if (year < 1 || year > 9999 || month < 1 || month > 12) return 0;
    return days[month] + (month == 2 && date_is_leap(year));
}

bool date_valid(Date x) {
    int days = date_days_in_month(x.year, x.month);
    return days && x.day >= 1 && x.day <= days;
}

Date date_new(int year, int month, int day) {
    Date x = {year, month, day};
    assert(date_valid(x));
    return x;
}

Date date_read(void) {
    int y = read_int(), m = read_int(), d = read_int();
    return date_new(y, m, d);
}

int date_day_of_year(Date x) {
    assert(date_valid(x));
    int n = x.day;
    for (int m = 1; m < x.month; ++m) n += date_days_in_month(x.year, m);
    return n;
}

int start_of_year(int year) {
    int y = year - 1;
    return 365*y + y/4 - y/100 + y/400;
}

int date_to_serial(Date x) {
    return start_of_year(x.year) + date_day_of_year(x) - 1;
}

Date date_from_serial(int serial) {
    if (serial < 0 || serial >= start_of_year(10000)) abort();
    int l = 1, r = 10000;
    while (l + 1 < r) {
        int m = l + (r - l) / 2;
        if (start_of_year(m) <= serial) l = m;
        else r = m;
    }
    int d = serial - start_of_year(l), m = 1;
    while (d >= date_days_in_month(l, m))
        d -= date_days_in_month(l, m++);
    return (Date){l, m, d + 1};
}

Date date_add_days(Date x, int delta) {
    long long s = (long long)date_to_serial(x) + delta;
    if (s < 0 || s >= start_of_year(10000)) abort();
    return date_from_serial((int)s);
}

int date_diff(Date a, Date b) {
    return date_to_serial(b) - date_to_serial(a);
}

int date_compare(Date a, Date b) {
    int x = date_to_serial(a), y = date_to_serial(b);
    return (x > y) - (x < y);
}

void date_print(Date x, const char *format, const char *end) {
    assert(date_valid(x));
    for (int i = 0; format[i]; ++i) {
        if (format[i] != '%') { putchar(format[i]); continue; }
        bool raw = format[++i] == '-';
        if (raw) ++i;
        switch (format[i]) {
        case 'Y': printf("%0*d", raw ? 0 : 4, x.year); break;
        case 'm': printf("%0*d", raw ? 0 : 2, x.month); break;
        case 'd': printf("%0*d", raw ? 0 : 2, x.day); break;
        case '%': putchar('%'); break;
        default: abort();
        }
    }
    fputs(end, stdout);
}

// ---- GROUP:time | 时刻计算 ----
typedef struct { int hour, minute, second; } Time;

bool time_valid(Time t) {
    return t.hour >= 0 && t.hour < 24 && t.minute >= 0 &&
           t.minute < 60 && t.second >= 0 && t.second < 60;
}

Time time_new(int h, int m, int s) {
    Time t = {h, m, s};
    assert(time_valid(t));
    return t;
}

Time time_read(void) {
    int h = read_int(), m = read_int(), s = read_int();
    return time_new(h, m, s);
}

int time_to_seconds(Time t) {
    assert(time_valid(t));
    return 3600*t.hour + 60*t.minute + t.second;
}

Time time_from_seconds(int seconds) {
    assert(seconds >= 0 && seconds < 86400);
    return (Time){seconds/3600, seconds/60%60, seconds%60};
}

int time_diff(Time a, Time b) {
    return time_to_seconds(b) - time_to_seconds(a);
}

Time time_add_seconds(Time t, int delta) {
    long long s = (long long)time_to_seconds(t) + delta;
    return time_from_seconds((int)((s % 86400 + 86400) % 86400));
}

Time time_next_second(Time t) {
    return time_add_seconds(t, 1);
}

Time time_next_minute(Time t) {
    return time_add_seconds(t, 60);
}

void time_print(Time t, const char *format, const char *end) {
    assert(time_valid(t));
    for (int i = 0; format[i]; ++i) {
        if (format[i] != '%') { putchar(format[i]); continue; }
        bool raw = format[++i] == '-';
        if (raw) ++i;
        switch (format[i]) {
        case 'H': printf("%0*d", raw ? 0 : 2, t.hour); break;
        case 'M': printf("%0*d", raw ? 0 : 2, t.minute); break;
        case 'S': printf("%0*d", raw ? 0 : 2, t.second); break;
        case '%': putchar('%'); break;
        default: abort();
        }
    }
    fputs(end, stdout);
}

// ===== 枚举、结构体与算法框架 =====

// ---- GROUP:enumeration | 排列与组合迭代 ----
#define EXAM_ENUM_CAP 64

typedef struct {
    int n, r, started, finished;
    int indices[EXAM_ENUM_CAP];
} Combination;

Combination combination_new(int n, int r) {
    if (n < 0 || n > EXAM_ENUM_CAP || r < 0 || r > n)
        abort();
    Combination it = {0};
    it.n = n; it.r = r;
    for (int i = 0; i < r; ++i) it.indices[i] = i;
    return it;
}

bool combination_next(Combination *it) {
    assert(it);
    if (it->finished) return false;
    if (!it->started) { it->started = 1; return true; }
    int i = it->r - 1;
    while (i >= 0 && it->indices[i] == it->n - it->r + i) --i;
    if (i < 0) { it->finished = 1; return false; }
    ++it->indices[i];
    for (int j = i + 1; j < it->r; ++j)
        it->indices[j] = it->indices[j-1] + 1;
    return true;
}

typedef struct {
    int n, r, started, finished;
    int indices[EXAM_ENUM_CAP];
    int pool[EXAM_ENUM_CAP], cycles[EXAM_ENUM_CAP];
} Permutation;

Permutation permutation_new(int n, int r) {
    if (n < 0 || n > EXAM_ENUM_CAP || r < 0 || r > n)
        abort();
    Permutation it = {0};
    it.n = n; it.r = r;
    for (int i = 0; i < n; ++i) it.pool[i] = i;
    for (int i = 0; i < r; ++i) it.cycles[i] = n - i;
    return it;
}

bool permutation_next(Permutation *it) {
    assert(it);
    if (it->finished) return false;
    if (!it->started) {
        it->started = 1;
        for (int i = 0; i < it->r; ++i) it->indices[i] = it->pool[i];
        return true;
    }
    for (int i = it->r - 1; i >= 0; --i) {
        --it->cycles[i];
        if (it->cycles[i] == 0) {
            int first = it->pool[i];
            for (int j = i; j < it->n - 1; ++j) it->pool[j] = it->pool[j+1];
            it->pool[it->n-1] = first;
            it->cycles[i] = it->n - i;
        } else {
            int j = it->n - it->cycles[i];
            int tmp = it->pool[i]; it->pool[i] = it->pool[j]; it->pool[j] = tmp;
            for (int k = 0; k < it->r; ++k) it->indices[k] = it->pool[k];
            return true;
        }
    }
    it->finished = 1;
    return false;
}

// ===== 映射与数据结构 =====

// ---- GROUP:map_int | 整数 Map ----
#define INT_MAP_CAP 10000
#define INT_MAP_SLOTS (2 * INT_MAP_CAP + 1)

typedef struct {
    int keys[INT_MAP_CAP];
    int slots[INT_MAP_SLOTS];
    int size;
} IntMap;

int int_map_slot(const IntMap *m, int key) {
    unsigned long long h = (unsigned long long)key;
    h ^= h >> 33;
    h *= 0xff51afd7ed558ccdULL;
    h ^= h >> 33;
    int p = (int)(h % INT_MAP_SLOTS);
    while (m->slots[p] && m->keys[m->slots[p] - 1] != key)
        p = (p + 1) % INT_MAP_SLOTS;
    return p;
}

int int_map_find(const IntMap *m, int key) {
    return m->slots[int_map_slot(m, key)] - 1;
}

int int_map_get_or_add(IntMap *m, int key) {
    int p = int_map_slot(m, key);
    if (m->slots[p]) return m->slots[p] - 1;
    if (m->size >= INT_MAP_CAP) abort();
    int id = m->size++;
    m->keys[id] = key;
    m->slots[p] = id + 1;
    return id;
}

// ---- GROUP:map_ll | 长整数 Map ----
#define LL_MAP_CAP 10000
#define LL_MAP_SLOTS (2 * LL_MAP_CAP + 1)

typedef struct {
    long long keys[LL_MAP_CAP];
    int slots[LL_MAP_SLOTS];
    int size;
} LLMap;

int ll_map_slot(const LLMap *m, long long key) {
    unsigned long long h = (unsigned long long)key;
    h ^= h >> 33;
    h *= 0xff51afd7ed558ccdULL;
    h ^= h >> 33;
    int p = (int)(h % LL_MAP_SLOTS);
    while (m->slots[p] && m->keys[m->slots[p] - 1] != key)
        p = (p + 1) % LL_MAP_SLOTS;
    return p;
}

int ll_map_find(const LLMap *m, long long key) {
    return m->slots[ll_map_slot(m, key)] - 1;
}

int ll_map_get_or_add(LLMap *m, long long key) {
    int p = ll_map_slot(m, key);
    if (m->slots[p]) return m->slots[p] - 1;
    if (m->size >= LL_MAP_CAP) abort();
    int id = m->size++;
    m->keys[id] = key;
    m->slots[p] = id + 1;
    return id;
}

// ---- GROUP:map_uint | 无符号整数 Map ----
#define UINT_MAP_CAP 10000
#define UINT_MAP_SLOTS (2 * UINT_MAP_CAP + 1)

typedef struct {
    unsigned int keys[UINT_MAP_CAP];
    int slots[UINT_MAP_SLOTS];
    int size;
} UIntMap;

int uint_map_slot(const UIntMap *m, unsigned int key) {
    unsigned long long h = (unsigned long long)key;
    h ^= h >> 33;
    h *= 0xff51afd7ed558ccdULL;
    h ^= h >> 33;
    int p = (int)(h % UINT_MAP_SLOTS);
    while (m->slots[p] && m->keys[m->slots[p] - 1] != key)
        p = (p + 1) % UINT_MAP_SLOTS;
    return p;
}

int uint_map_find(const UIntMap *m, unsigned int key) {
    return m->slots[uint_map_slot(m, key)] - 1;
}

int uint_map_get_or_add(UIntMap *m, unsigned int key) {
    int p = uint_map_slot(m, key);
    if (m->slots[p]) return m->slots[p] - 1;
    if (m->size >= UINT_MAP_CAP) abort();
    int id = m->size++;
    m->keys[id] = key;
    m->slots[p] = id + 1;
    return id;
}

// ---- GROUP:map_ull | 无符号长整数 Map ----
#define ULL_MAP_CAP 10000
#define ULL_MAP_SLOTS (2 * ULL_MAP_CAP + 1)

typedef struct {
    unsigned long long keys[ULL_MAP_CAP];
    int slots[ULL_MAP_SLOTS];
    int size;
} ULLMap;

int ull_map_slot(const ULLMap *m, unsigned long long key) {
    unsigned long long h = (unsigned long long)key;
    h ^= h >> 33;
    h *= 0xff51afd7ed558ccdULL;
    h ^= h >> 33;
    int p = (int)(h % ULL_MAP_SLOTS);
    while (m->slots[p] && m->keys[m->slots[p] - 1] != key)
        p = (p + 1) % ULL_MAP_SLOTS;
    return p;
}

int ull_map_find(const ULLMap *m, unsigned long long key) {
    return m->slots[ull_map_slot(m, key)] - 1;
}

int ull_map_get_or_add(ULLMap *m, unsigned long long key) {
    int p = ull_map_slot(m, key);
    if (m->slots[p]) return m->slots[p] - 1;
    if (m->size >= ULL_MAP_CAP) abort();
    int id = m->size++;
    m->keys[id] = key;
    m->slots[p] = id + 1;
    return id;
}

// ---- GROUP:map_double | 浮点 Map ----
#define DOUBLE_MAP_CAP 10000
#define DOUBLE_MAP_SLOTS (2 * DOUBLE_MAP_CAP + 1)

typedef struct {
    double keys[DOUBLE_MAP_CAP];
    int slots[DOUBLE_MAP_SLOTS];
    int size;
} DoubleMap;

int double_map_slot(const DoubleMap *m, double key) {
    if (!isfinite(key)) abort();
    int exponent = 0;
    double fraction = frexp(fabs(key), &exponent);
    unsigned long long h = (unsigned long long)ldexp(fraction, 53);
    h ^= (unsigned long long)exponent * 0x9e3779b97f4a7c15ULL;
    if (key < 0) h ^= 0x8000000000000000ULL;
    h ^= h >> 33;
    h *= 0xff51afd7ed558ccdULL;
    h ^= h >> 33;
    int p = (int)(h % DOUBLE_MAP_SLOTS);
    while (m->slots[p] && m->keys[m->slots[p] - 1] != key)
        p = (p + 1) % DOUBLE_MAP_SLOTS;
    return p;
}

int double_map_find(const DoubleMap *m, double key) {
    return m->slots[double_map_slot(m, key)] - 1;
}

int double_map_get_or_add(DoubleMap *m, double key) {
    int p = double_map_slot(m, key);
    if (m->slots[p]) return m->slots[p] - 1;
    if (m->size >= DOUBLE_MAP_CAP) abort();
    int id = m->size++;
    m->keys[id] = key;
    m->slots[p] = id + 1;
    return id;
}

// ---- GROUP:map_char | 字符 Map ----
#include <limits.h>

#define CHAR_MAP_CAP (UCHAR_MAX + 1u)
typedef struct {
    char keys[CHAR_MAP_CAP];
    int slots[CHAR_MAP_CAP];
    int size;
} CharMap;

int char_map_find(const CharMap *m, char key) {
    return m->slots[(unsigned char)key] - 1;
}

int char_map_get_or_add(CharMap *m, char key) {
    unsigned char p = (unsigned char)key;
    if (m->slots[p]) return m->slots[p] - 1;
    int id = m->size++;
    m->keys[id] = key;
    m->slots[p] = id + 1;
    return id;
}

// ---- GROUP:map_string | 字符串 Map ----
#define STRING_MAP_CAP 10000
#define STRING_MAP_SLOTS (2 * STRING_MAP_CAP + 1)
#define STRING_MAP_WIDTH 100

typedef struct {
    char keys[STRING_MAP_CAP][STRING_MAP_WIDTH];
    int slots[STRING_MAP_SLOTS];
    int size;
} StringMap;

int string_map_slot(const StringMap *m, const char *key) {
    if (strlen(key) >= STRING_MAP_WIDTH) abort();
    unsigned long long h = 14695981039346656037ULL;
    for (const unsigned char *s = (const unsigned char *)key; *s; ++s)
        h = (h ^ *s) * 1099511628211ULL;
    h ^= h >> 33;
    h *= 0xff51afd7ed558ccdULL;
    h ^= h >> 33;
    int p = (int)(h % STRING_MAP_SLOTS);
    while (m->slots[p] && strcmp(m->keys[m->slots[p] - 1], key) != 0)
        p = (p + 1) % STRING_MAP_SLOTS;
    return p;
}

int string_map_find(const StringMap *m, const char *key) {
    return m->slots[string_map_slot(m, key)] - 1;
}

int string_map_get_or_add(StringMap *m, const char *key) {
    int p = string_map_slot(m, key);
    if (m->slots[p]) return m->slots[p] - 1;
    if (m->size >= STRING_MAP_CAP) abort();
    int id = m->size++;
    strcpy(m->keys[id], key);
    m->slots[p] = id + 1;
    return id;
}

#endif /* C_EXAM_H_INCLUDED */
