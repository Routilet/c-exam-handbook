# C 语言考试速查手册

配套源码：[exam.c](exam.c) · C99 · 按需复制，不必引用整个文件。

## 快速开始

复制模板；按目录查找函数，在 `exam.c` 中搜索函数名，将完整定义、所需类型、宏、辅助函数和额外标准库头文件复制到 `main` 前，编译并检查。

```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>
#include <assert.h>
#include <limits.h>

int read_int(void) {
    int x;
    if (scanf("%d", &x) != 1) exit(1);
    return x;
}

void print_int(int value, const char *end) { printf("%d%s", value, end); }
void print_text(const char *value, const char *end) { printf("%s%s", value, end); }

int main(void) {

    return 0;
}
```

下方签名用于查阅，不是实现。`n` 为有效元素数，`capacity` 为数组总容量（字符串含 `\0`）；区间 `[begin, end)` 即 begin 到 end-1，须在有效范围内。`end` 为输出后缀，`separator` 为分隔符；浮点精确比较，整数中间结果不得溢出。`sorted` 要求升序，`last` 表示末次，`range` 表示区间。数值输入必须符合类型范围。

## 目录

**语言与标准库速查**：[数据类型与常量](#数据类型与常量) · [格式化输入输出](#格式化输入输出) · [数学函数](#数学函数) · [字符串函数](#字符串函数) · [文件与内存](#文件与内存)

**自定义函数速查**（每项第二个链接为源码）

- **[标量与字符串 IO](#标量与字符串-io)**：[整数与文本 IO](#整数与文本-io) [源码](exam.c#L15) · [长整数 IO](#长整数-io) [源码](exam.c#L27) · [浮点数 IO](#浮点数-io) [源码](exam.c#L36) · [字符 IO](#字符-io) [源码](exam.c#L54) · [字符串输入](#字符串输入) [源码](exam.c#L63)
- **[批量与流式 IO](#批量与流式-io)**：[数组输入](#数组输入) [源码](exam.c#L93) · [数组输出](#数组输出) [源码](exam.c#L109) · [EOF 判断](#eof-判断) [源码](exam.c#L136) · [尝试读取](#尝试读取) [源码](exam.c#L148) · [整行与原始字符](#整行与原始字符) [源码](exam.c#L195)
- **[数组构造与修改](#数组构造与修改)**：[数组构造](#数组构造) [源码](exam.c#L254) · [数组填充与复制](#数组填充与复制) [源码](exam.c#L332) · [交换与反转](#交换与反转) [源码](exam.c#L363)
- **[数组统计](#数组统计)**：[数组求和](#数组求和) [源码](exam.c#L404) · [数组极值与下标](#数组极值与下标) [源码](exam.c#L439) · [均值、方差与标准差](#均值方差与标准差) [源码](exam.c#L540) · [中位数](#中位数) [源码](exam.c#L615) · [频数统计](#频数统计) [源码](exam.c#L694)
- **[数组排序与查找](#数组排序与查找)**：[数组排序](#数组排序) [源码](exam.c#L712) · [冒泡排序与去重](#冒泡排序与去重) [源码](exam.c#L775) · [间接排序](#间接排序) [源码](exam.c#L875) · [线性查找与计数](#线性查找与计数) [源码](exam.c#L968) · [有序数组查找](#有序数组查找) [源码](exam.c#L1197)
- **[数组区间与序列](#数组区间与序列)**：[连续子段与序列](#连续子段与序列) [源码](exam.c#L1944) · [前缀和](#前缀和) [源码](exam.c#L2068) · [差分数组](#差分数组) [源码](exam.c#L2106)
- **[字符串操作](#字符串操作)**：[字符串基础操作](#字符串基础操作) [源码](exam.c#L2176) · [字符串编辑](#字符串编辑) [源码](exam.c#L2262) · [字符串拆分与连接](#字符串拆分与连接) [源码](exam.c#L2337)
- **[整数与数位](#整数与数位)**：[整数运算](#整数运算) [源码](exam.c#L2418) · [埃氏筛](#埃氏筛) [源码](exam.c#L2497) · [位运算](#位运算) [源码](exam.c#L2512) · [进制转换与数位](#进制转换与数位) [源码](exam.c#L2563)
- **[数值与高精度](#数值与高精度)**：[数值计算](#数值计算) [源码](exam.c#L2684) · [复数运算](#复数运算) [源码](exam.c#L2755) · [高精度整数](#高精度整数) [源码](exam.c#L2797)
- **[日期与时刻](#日期与时刻)**：[日期计算](#日期计算) [源码](exam.c#L3098) · [时刻计算](#时刻计算) [源码](exam.c#L3189)
- **[枚举、结构体与算法框架](#枚举结构体与算法框架)**：[排列与组合迭代](#排列与组合迭代) [源码](exam.c#L3254)
- **[映射与数据结构](#映射与数据结构)**：[整数 Map](#整数-map) [源码](exam.c#L3328) · [长整数 Map](#长整数-map) [源码](exam.c#L3363) · [无符号整数 Map](#无符号整数-map) [源码](exam.c#L3398) · [无符号长整数 Map](#无符号长整数-map) [源码](exam.c#L3433) · [浮点 Map](#浮点-map) [源码](exam.c#L3468) · [字符 Map](#字符-map) [源码](exam.c#L3508) · [字符串 Map](#字符串-map) [源码](exam.c#L3531)
- **算法框架**：[结构体排序与查找框架](#结构体排序与查找框架) · [算法框架：全排列](#算法框架全排列) · [算法框架：地图最短路](#算法框架地图最短路)

## 语言与标准库速查

### 数据类型与常量

#### 整数类型

| 类型 | 存储（常见） | 值范围 | 值范围（科学计数法，保守取整） |
| --- | --- | --- | --- |
| `char` | 1 字节 | -128 到 127 或 0 到 255 |  |
| `int` | 4 字节 | -2,147,483,648 到 2,147,483,647 | $\pm 2 \times 10^{9}$ |
| `unsigned int` | 4 字节 | 0 到 4,294,967,295 | $0$ 到 $4 \times 10^{9}$ |
| `long long` | 8 字节 | -9,223,372,036,854,775,808 到 9,223,372,036,854,775,807 | $\pm 9 \times 10^{18}$ |
| `unsigned long long` | 8 字节 | 0 到 18,446,744,073,709,551,615 | $0$ 到 $1.8 \times 10^{19}$ |

#### 浮点类型

| 类型 | 存储大小 | 值范围（科学计数法，保守取整） | 精度 |
| --- | --- | --- | --- |
| `double` | 8 字节 | $2 \times 10^{-308}$ 到 $1 \times 10^{308}$ | 15 位有效位 |
| `long double` | 依实现而定 | 范围与精度至少不低于 double | 依实现而定 |

#### 常量与字面量

| 类别 | 示例 | 说明 |
| --- | --- | --- |
| 整数与类型后缀 | `30`、`30u`、`30LL` | 分别为 `int`、`unsigned int`、`long long`。 |
| 不同进制 | `85`、`0213`、`0x4b` | 分别为十、八、十六进制；注意前导 `0`。 |
| 浮点数 | `3.14159`、`3.14e2` | 默认 `double`；`e2` 表示乘以10²。 |

类型大小与范围为常见实现，char 的符号及 long double 表示依平台而定。

### 格式化输入输出

#### 常用对象与标记

| 变量/宏 | 描述 |
| --- | --- |
| `FILE` | 文件流类型，适合存储文件流信息的对象类型。 |
| `NULL` | 空指针常量的值。 |
| `EOF` | 表示已经到达文件结束的负整数。 |
| `stderr`、`stdin`、`stdout` | 指向 `FILE` 类型的指针，分别对应标准错误、标准输入、标准输出流。 |

#### 格式化输入输出函数

| 函数签名 | 说明 |
| --- | --- |
| `int scanf(const char *format, ...);` | 从标准输入按格式读取，返回成功赋值项数；首次赋值前输入失败返回 EOF。 |
| `int sscanf(const char *str, const char *format, ...);` | 从 str 按格式读取，返回成功赋值项数；检查是否达到所需项数。 |
| `int printf(const char *format, ...);` | 按格式输出到标准输出。 |
| `int sprintf(char *str, const char *format, ...);` | 按格式写入 str 并补 `\0`，不检查容量。 |
| `int snprintf(char *str, size_t size, const char *format, ...);` | 按格式写入 str；size>0 时最多写 size-1 字节并补 `\0`；返回本来需要的字节数（不含 `\0`），>=size 表示截断。 |

#### 基础格式速查

| 类型 / 用途 | `int` | `unsigned int` | `long long` | `double` | 字符 | 字符串 |
| --- | --- | --- | --- | --- | --- | --- |
| `scanf` 输入 | `%d` | `%u` | `%lld` | `%lf` | `%c` | `%s` |
| `printf` 输出 | `%d` | `%u` | `%lld` | `%f` | `%c` | `%s` |

#### 常用格式变化

| 用途 | 写法 | 示例 | 说明 |
| --- | --- | --- | --- |
| **重要：字符与整行输入** | `" %c"`、`" %99[^\n]"` | 跳过空白读字符；读入含内部空格的文本 | 前导空格跳过空白；后者读到换行前，`s` 至少100字节。要保留行首空格或读取空行，用 `fgets`（可能保留末尾换行）。 |
| 限制字符串输入长度 | `%19s` | 读入 `char s[20]` | 最多读19个字符，另留一位存终止符；遇空白停止。 |
| 按宽度拆分输入 | `%4d%2d%2d` | `20261110` → `2026`、`11`、`10` | 输入宽度表示每项最多读取的字符数。 |
| 输出宽度与对齐 | `%5d`、`%-5d`、`%05d` | `42` → `[   42]`、`[42   ]`、`[00042]` | 最小宽度为5；依次为右对齐、左对齐、补零。方括号仅展示空格，超过宽度照常输出。 |
| 输出精度与长度 | `%.2f`、`%.2e`、`%.2s` | `123.0` → `123.00`、`1.23e+02`；`"abcdef"` → `ab` | 前两项保留两位小数；后一项最多输出两个字符。只改变输出形式。 |
| 输出正号与百分号 | `%+d`、`%%` | `42` → `+42`；输出 `%` | `%%` 不消耗参数。 |
| 进制输出 | `%o`、`%x`、`%X` | `42u` → `52`、`2a`、`2A` | 八进制、十六进制小写 / 大写。 |

### 数学函数

#### 常用数学函数

| 函数签名（math.h） | 说明 |
| --- | --- |
| `double fabs(double x);` | 返回 x 的绝对值。 |
| `double log(double x);` | 返回以 e 为底的对数，x>0。 |
| `double log10(double x);` | 返回以 10 为底的对数，x>0。 |
| `double pow(double x, double y);` | 返回 x 的 y 次幂（浮点）；负底数、非整数指数无实数结果。 |
| `double sqrt(double x);` | 返回非负平方根，x>=0。 |
| `double ceil(double x);` | 向上取整，仍为 double；ceil(-1.2) 为 -1。 |
| `double floor(double x);` | 向下取整，仍为 double；floor(-1.2) 为 -2。 |

#### 整数绝对值

| 函数签名（stdlib.h） | 说明 |
| --- | --- |
| `int abs(int x);` | 返回 int 的绝对值，结果须可表示。 |
| `long labs(long x);` | 返回 long 的绝对值，结果须可表示。 |
| `long long llabs(long long x);` | 返回 long long 的绝对值，结果须可表示；最小负值可能溢出。 |

其他：
- 三角函数：`sin`、`cos`、`tan`：正弦、余弦、正切（弧度）；`asin`、`acos`、`atan`：反三角函数；`atan2(y,x)`：带象限的反正切。
- 指数与对数：`exp`、`exp2`：e 或 2 的幂；`expm1`、`log1p`：exp(x)-1、log(1+x)；`log2`：以 2 为底；`logb`、`ilogb`：取浮点指数。
- 取整：`trunc`：向零取整。
- 余数：`fmod`：浮点取余。

### 字符串函数

#### 字符串标准库函数

| 函数签名（string.h） | 说明 |
| --- | --- |
| `char *strcat(char *dest, const char *src);` | 将 src 拼接到 dest 末尾，返回 dest；空间须足够，不可重叠。 |
| `char *strncat(char *dest, const char *src, size_t n);` | 最多将 src 的 n 个字符追加到 dest，再补 `\0`；n 不是总容量，空间须足够，不可重叠。 |
| `char *strchr(const char *str, int c);` | 返回字符 c 首次出现的地址，找不到返回 NULL。 |
| `int strcmp(const char *str1, const char *str2);` | 按字典顺序比较，返回负数、0 或正数（不一定是 -1、0、1）。 |
| `int strncmp(const char *str1, const char *str2, size_t n);` | 最多比较前 n 个字符，返回负数、0 或正数。 |
| `char *strcpy(char *dest, const char *src);` | 将 src 复制到 dest（含 `\0`），返回 dest；空间须足够，不可重叠。 |
| `char *strncpy(char *dest, const char *src, size_t n);` | 最多复制 n 个字符，返回 dest；源长度 >=n 时不补 `\0`，短于 n 时补零；不可重叠。 |
| `size_t strlen(const char *str);` | 返回字符串字节数，不含 `\0`，类型为 size_t。 |
| `char *strstr(const char *haystack, const char *needle);` | 返回 needle 首次出现的地址，找不到返回 NULL；查的是连续子串。 |

### 文件与内存

#### 文件操作

| 函数签名 | 说明 |
| --- | --- |
| `FILE *fopen(const char *filename, const char *mode);` | 按 mode 打开 filename，失败返回 NULL。 |
| `int fclose(FILE *stream);` | 关闭 stream 并刷新缓冲区，成功返回 0。 |
| `int fprintf(FILE *stream, const char *format, ...);` | 按格式向 stream 输出。 |
| `int fscanf(FILE *stream, const char *format, ...);` | 按格式从 stream 读取，返回成功赋值项数。 |
| `char *fgets(char *str, int n, FILE *stream);` | 最多读取 n-1 字节到 str；遇换行或 EOF 停止，保留读到的换行；成功返回 str，失败返回 NULL。 |

#### 文件打开模式

| 模式 | 描述 |
| --- | --- |
| `"r"` | 读取已有文件；不存在则打开失败。 |
| `"w"` | 写入；不存在则创建，存在则清空原内容。 |
| `"a"` | 追加写入；不存在则创建，写入位置在文件末尾。 |

#### 分配与释放

| 函数签名（stdlib.h） | 说明 |
| --- | --- |
| `void *malloc(size_t size);` | 申请 size 字节，内容未初始化，失败返回 NULL。 |
| `void *calloc(size_t n, size_t size);` | 申请 n 个 size 字节的元素并清零，失败返回 NULL。 |
| `void *realloc(void *ptr, size_t size);` | 调整内存大小，成功返回新地址，失败返回 NULL 且原块有效；用临时指针接收，避免 size=0。 |
| `void free(void *ptr);` | 释放 ptr；不能重复释放或继续访问；free(NULL) 无操作。 |

#### 内存操作

| 函数签名（string.h） | 说明 |
| --- | --- |
| `void *memset(void *ptr, int c, size_t n);` | 将 ptr 的前 n 个字节填为 (unsigned char)c，返回 ptr；不能直接把 int 数组填成 1。 |
| `void *memcpy(void *dest, const void *src, size_t n);` | 将 src 的 n 个字节复制到 dest，返回 dest；不可重叠。 |
| `void *memmove(void *dest, const void *src, size_t n);` | 将 src 的 n 个字节复制到 dest，返回 dest；允许重叠。 |

## 自定义函数速查

### 标量与字符串 IO

#### 整数与文本 IO

[源码](exam.c#L15) · `GROUP:template`

```c
// 读取一个整数，失败退出。
int read_int(void);

// 输出整数或字符串，再输出 end（可为空）。
void print_int(int value, const char *end);
void print_text(const char *value, const char *end);
```

#### 长整数 IO

[源码](exam.c#L27) · `GROUP:ll_io`

```c
// 读取长整数，失败退出。
long long read_ll(void);

// 输出长整数，再输出 end。
void print_ll(long long value, const char *end);
```

#### 浮点数 IO

[源码](exam.c#L36) · `GROUP:double_io` · 补 `<float.h>`

`digits >= 0`，使用合理精度；其他舍入行为与 `printf` 一致。

模板已有 `print_text`。

```c
// 读取浮点数，失败退出。
double read_double(void);

// 保留 digits 位小数，再输出 end；舍入为零时去掉负号。
void print_double(double value, int digits, const char *end);
```

#### 字符 IO

[源码](exam.c#L54) · `GROUP:char_io`

```c
// 跳过空白，读取一个字符。
char read_char(void);

// 输出字符，再输出 end。
void print_char(char value, const char *end);
```

#### 字符串输入

[源码](exam.c#L63) · `GROUP:string_io`

`capacity` 包含 `\0`；读入失败或空间不足时退出。

```c
// 读取一个单词到 s（不含空白字符）。
void read_word(char *s, size_t capacity);

// 跳过开头空白（含空行和缩进），读取这一行剩余内容到 s。
void read_line(char *s, size_t capacity);
```

### 批量与流式 IO

#### 数组输入

[源码](exam.c#L93) · `GROUP:read_arrays`

`capacity >= n`；输入必须符合类型范围。

```c
// 读取 n 个数到 a，capacity 为数组总容量。
void read_ints(int *a, int n, size_t capacity);
void read_lls(long long *a, int n, size_t capacity);
void read_doubles(double *a, int n, size_t capacity);
```

#### 数组输出

[源码](exam.c#L109) · `GROUP:print_arrays`

空数组只输出 `end`。

仅 `print_doubles` 需 `print_double`（并补 `<float.h>`）；模板已有 `print_text`。

```c
// 输出 a 的前 n 个数，separator 分隔元素，end 为末尾字符串。
void print_ints(const int *a, int n, const char *separator, const char *end);
void print_lls(const long long *a, int n, const char *separator, const char *end);

// 同上，digits 为小数位数；舍入为零时去掉负号。
void print_doubles(const double *a, int n, int digits, const char *separator, const char *end);
```

```c
// 一次输出多个变量（C99 复合字面量）
int a = 10, b = 20, c = 30;
print_ints((int[]){a, b, c}, 3, " ", "\n");
```

#### EOF 判断

[源码](exam.c#L136) · `GROUP:has_token`

```c
// 跳过空白，检查是否还有输入；保留下一个非空白字符，有则 true，正常 EOF 为 false。
bool has_token(void);
```

#### 尝试读取

[源码](exam.c#L148) · `GROUP:eof`

输入格式错误或读取失败时退出；数值须在类型范围内。

```c
// 读取一个数或非空白字符到 *out；成功 true，正常 EOF 为 false。
bool try_read_int(int *out);
bool try_read_ll(long long *out);
bool try_read_double(double *out);
bool try_read_char(char *out);

// 读取一个单词到 s；成功 true，正常 EOF 为 false。
bool try_read_word(char *s, size_t capacity);
```

#### 整行与原始字符

[源码](exam.c#L195) · `GROUP:line`

字符串容量含 `\0`；读取失败或空间不足时非 try 版本退出。

`read_rest` / `try_read_line` 需 `try_read_rest`；`read_char_raw` 需 `try_read_char_raw`。

```c
// 跳过当前行剩余内容和换行符。
void skip_line(void);

// 读取当前行剩余内容到 s，保留开头空格和空行，不含换行符；try 版 EOF 返回 false。
bool try_read_rest(char *s, size_t capacity);
void read_rest(char *s, size_t capacity);

// 跳过开头空白再读一行，正常 EOF 返回 false。
bool try_read_line(char *s, size_t capacity);

// 读取原始字符（包括空格、换行），try 版 EOF 返回 false。
bool try_read_char_raw(char *out);
char read_char_raw(void);
```

### 数组构造与修改

#### 数组构造

[源码](exam.c#L254) · `GROUP:construct` · 补 `<math.h>`

`capacity` 为目标总容量，空间不足退出。浮点 range 逐次加 step，受舍入影响；不能继续前进时退出。

```c
// 将 count 个值复制到 destination，返回写入个数。
int values_ints(int *destination, const int *values, size_t count, size_t capacity);
int values_lls(long long *destination, const long long *items, size_t count, size_t capacity);
int values_doubles(double *destination, const double *items, size_t count, size_t capacity);

// 从 first 开始每次加 step，直到 stop（不含），返回写入个数；step 非零。
int range_ints(int *destination, int first, int stop, int step, size_t capacity);
int range_lls(long long *destination, long long first, long long stop, long long step, size_t capacity);
int range_doubles(double *destination, double first, double stop, double step, size_t capacity);
```

#### 数组填充与复制

[源码](exam.c#L332) · `GROUP:fill`

源数组至少 n 项，目标容量至少 n。

```c
// 将 a 的前 n 项设为 value。
void fill_ints(int *a, int n, int value, size_t capacity);
void fill_lls(long long *a, int n, long long value, size_t capacity);
void fill_doubles(double *a, int n, double value, size_t capacity);

// 将 src 的前 n 项复制到 dest，允许重叠。
void copy_ints(int *dest, const int *src, int n, size_t capacity);
void copy_lls(long long *dest, const long long *src, int n, size_t capacity);
void copy_doubles(double *dest, const double *src, int n, size_t capacity);
```

#### 交换与反转

[源码](exam.c#L363) · `GROUP:reverse`

直接修改数组；下标必须有效。

```c
// 交换下标 i、j 的元素。
void swap_ints(int *array, int i, int j);
void swap_lls(long long *a, int i, int j);
void swap_doubles(double *a, int i, int j);

// 反转 a 的前 n 个元素。
void reverse_ints(int *array, int n);
void reverse_lls(long long *a, int n);
void reverse_doubles(double *a, int n);
```

### 数组统计

#### 数组求和

[源码](exam.c#L404) · `GROUP:sum` · 补 `<float.h>`、`<math.h>`

整数中间结果须在 long long 范围内，浮点输入有限。

```c
// 返回前 n 个元素的和；空数组返回 0。
long long sum_ints(const int *a, int n);
long long sum_lls(const long long *a, int n);
double sum_doubles(const double *a, int n);
```

#### 数组极值与下标

[源码](exam.c#L439) · `GROUP:extreme` · 补 `<math.h>`

非空数组；浮点输入有限。

```c
// 返回最小值。
int min_ints(const int *a, int n);
long long min_lls(const long long *a, int n);
double min_doubles(const double *a, int n);

// 返回最大值。
int max_ints(const int *a, int n);
long long max_lls(const long long *a, int n);
double max_doubles(const double *a, int n);

// 返回最小值首次出现的下标。
int argmin_ints(const int *a, int n);
int argmin_lls(const long long *a, int n);
int argmin_doubles(const double *a, int n);

// 返回最大值首次出现的下标。
int argmax_ints(const int *a, int n);
int argmax_lls(const long long *a, int n);
int argmax_doubles(const double *a, int n);
```

#### 均值、方差与标准差

[源码](exam.c#L540) · `GROUP:statistics` · 补 `<math.h>`

非空数组；浮点输入有限。

```c
// 返回平均值。
double mean_ints(const int *a, int n);
double mean_lls(const long long *a, int n);
double mean_doubles(const double *a, int n);

// 返回总体方差（除以 n）。
double variance_ints(const int *a, int n);
double variance_lls(const long long *a, int n);
double variance_doubles(const double *a, int n);

// 返回总体标准差（方差的平方根）。
double stddev_ints(const int *a, int n);
double stddev_lls(const long long *a, int n);
double stddev_doubles(const double *a, int n);
```

#### 中位数

[源码](exam.c#L615) · `GROUP:median` · 补 `<stdint.h>`、`<math.h>`

非空数组；浮点输入有限；普通版本分配失败退出。

```c
// 返回中位数，不改原数组；复制后排序，通常 O(n log n)。
double median_ints(const int *a, int n);
double median_lls(const long long *a, int n);
double median_doubles(const double *a, int n);

// 返回已升序数组的中位数，O(1)。
double median_sorted_ints(const int *a, int n);
double median_sorted_lls(const long long *a, int n);
double median_sorted_doubles(const double *a, int n);
```

#### 频数统计

[源码](exam.c#L694) · `GROUP:frequency`

`0 <= max_value < INT_MAX`，每个输入值必须在指定范围内。

```c
// 统计 0..max_value 中各数出现的次数，写入 frequency[值]；容量至少 max_value+1。
void frequency_ints(const int *values, int n, int *frequency, int max_value, size_t capacity);
```

### 数组排序与查找

#### 数组排序

[源码](exam.c#L712) · `GROUP:sort` · 补 `<math.h>`

直接修改数组；浮点输入有限，复制对应比较器。

```c
// 将前 n 个元素升序排列。
void sort_ints(int *a, int n);
void sort_lls(long long *a, int n);
void sort_doubles(double *a, int n);

// 将前 n 个元素降序排列。
void sort_ints_desc(int *a, int n);
void sort_lls_desc(long long *a, int n);
void sort_doubles_desc(double *a, int n);
```

#### 冒泡排序与去重

[源码](exam.c#L775) · `GROUP:unique` · 补 `<math.h>`

直接修改数组；`unique_sorted` 要求升序，浮点输入有限。

```c
// 冒泡升序排序，最坏 O(n²)。
void bubble_sort_ints(int *a, int n);
void bubble_sort_lls(long long *a, int n);
void bubble_sort_doubles(double *a, int n);

// 去重，保留首次出现顺序，返回新长度，O(n²)。
int unique_ints(int *a, int n);
int unique_lls(long long *a, int n);
int unique_doubles(double *a, int n);

// 有序去重，返回新长度，O(n)。
int unique_sorted_ints(int *a, int n);
int unique_sorted_lls(long long *a, int n);
int unique_sorted_doubles(double *a, int n);
```

#### 间接排序

[源码](exam.c#L875) · `GROUP:argsort` · 补 `<stdint.h>`

浮点输入有限；复制对应结构体和比较器。通常 O(n log n) 时间、O(n) 空间。

```c
// 将按值升序排列的原下标写入 order；相等时按原下标排列，不改 a；容量至少 n。
void argsort_ints(const int *a, int n, int *order, size_t capacity);
void argsort_lls(const long long *a, int n, int *order, size_t capacity);
void argsort_doubles(const double *a, int n, int *order, size_t capacity);
```

#### 线性查找与计数

[源码](exam.c#L968) · `GROUP:linear`

不要求有序；找不到返回 -1；计数空区间返回 0；O(n)，区间版本 O(end-begin)。浮点精确比较。

```c
// 返回 key 首次出现的下标。
int find_ints(const int *a, int n, int key);
int find_lls(const long long *a, int n, long long key);
int find_doubles(const double *a, int n, double key);
int find_uints(const unsigned int *a, int n, unsigned int key);
int find_ulls(const unsigned long long *a, int n, unsigned long long key);
int find_chars(const char *a, int n, char key);

// 返回 key 最后一次出现的下标。
int find_last_ints(const int *a, int n, int key);
int find_last_lls(const long long *a, int n, long long key);
int find_last_doubles(const double *a, int n, double key);
int find_last_uints(const unsigned int *a, int n, unsigned int key);
int find_last_ulls(const unsigned long long *a, int n, unsigned long long key);
int find_last_chars(const char *a, int n, char key);

// 只在 begin 到 end-1 中查找首次出现。
int find_range_ints(const int *a, int begin, int end, int key);
int find_range_lls(const long long *a, int begin, int end, long long key);
int find_range_doubles(const double *a, int begin, int end, double key);
int find_range_uints(const unsigned int *a, int begin, int end, unsigned int key);
int find_range_ulls(const unsigned long long *a, int begin, int end, unsigned long long key);
int find_range_chars(const char *a, int begin, int end, char key);

// 只在 begin 到 end-1 中查找末次出现。
int find_last_range_ints(const int *a, int begin, int end, int key);
int find_last_range_lls(const long long *a, int begin, int end, long long key);
int find_last_range_doubles(const double *a, int begin, int end, double key);
int find_last_range_uints(const unsigned int *a, int begin, int end, unsigned int key);
int find_last_range_ulls(const unsigned long long *a, int begin, int end, unsigned long long key);
int find_last_range_chars(const char *a, int begin, int end, char key);

// 返回 key 出现次数。
int count_ints(const int *a, int n, int key);
int count_lls(const long long *a, int n, long long key);
int count_doubles(const double *a, int n, double key);
int count_uints(const unsigned int *a, int n, unsigned int key);
int count_ulls(const unsigned long long *a, int n, unsigned long long key);
int count_chars(const char *a, int n, char key);

// 返回 key 在 begin 到 end-1 中出现的次数。
int count_range_ints(const int *a, int begin, int end, int key);
int count_range_lls(const long long *a, int begin, int end, long long key);
int count_range_doubles(const double *a, int begin, int end, double key);
int count_range_uints(const unsigned int *a, int begin, int end, unsigned int key);
int count_range_ulls(const unsigned long long *a, int begin, int end, unsigned long long key);
int count_range_chars(const char *a, int begin, int end, char key);
```

#### 有序数组查找

[源码](exam.c#L1197) · `GROUP:search`

要求升序（区间版只要求查找区间有序）；找不到返回 -1（上下界除外）；计数空区间返回 0；O(log n)，区间版本 O(log(end-begin))。浮点不含 NaN、精确比较；相等元素区间为 [lower, upper)。

```c
// 返回 key 首次出现的下标。
int find_sorted_ints(const int *a, int n, int key);
int find_sorted_lls(const long long *a, int n, long long key);
int find_sorted_doubles(const double *a, int n, double key);
int find_sorted_uints(const unsigned int *a, int n, unsigned int key);
int find_sorted_ulls(const unsigned long long *a, int n, unsigned long long key);
int find_sorted_chars(const char *a, int n, char key);

// 返回 key 最后一次出现的下标。
int find_last_sorted_ints(const int *a, int n, int key);
int find_last_sorted_lls(const long long *a, int n, long long key);
int find_last_sorted_doubles(const double *a, int n, double key);
int find_last_sorted_uints(const unsigned int *a, int n, unsigned int key);
int find_last_sorted_ulls(const unsigned long long *a, int n, unsigned long long key);
int find_last_sorted_chars(const char *a, int n, char key);

// 在 begin 到 end-1 中查找首次出现。
int find_sorted_range_ints(const int *a, int begin, int end, int key);
int find_sorted_range_lls(const long long *a, int begin, int end, long long key);
int find_sorted_range_doubles(const double *a, int begin, int end, double key);
int find_sorted_range_uints(const unsigned int *a, int begin, int end, unsigned int key);
int find_sorted_range_ulls(const unsigned long long *a, int begin, int end, unsigned long long key);
int find_sorted_range_chars(const char *a, int begin, int end, char key);

// 在 begin 到 end-1 中查找末次出现。
int find_last_sorted_range_ints(const int *a, int begin, int end, int key);
int find_last_sorted_range_lls(const long long *a, int begin, int end, long long key);
int find_last_sorted_range_doubles(const double *a, int begin, int end, double key);
int find_last_sorted_range_uints(const unsigned int *a, int begin, int end, unsigned int key);
int find_last_sorted_range_ulls(const unsigned long long *a, int begin, int end, unsigned long long key);
int find_last_sorted_range_chars(const char *a, int begin, int end, char key);

// 返回 key 出现次数。
int count_sorted_ints(const int *a, int n, int key);
int count_sorted_lls(const long long *a, int n, long long key);
int count_sorted_doubles(const double *a, int n, double key);
int count_sorted_uints(const unsigned int *a, int n, unsigned int key);
int count_sorted_ulls(const unsigned long long *a, int n, unsigned long long key);
int count_sorted_chars(const char *a, int n, char key);

// 返回 key 在 begin 到 end-1 中出现的次数。
int count_sorted_range_ints(const int *a, int begin, int end, int key);
int count_sorted_range_lls(const long long *a, int begin, int end, long long key);
int count_sorted_range_doubles(const double *a, int begin, int end, double key);
int count_sorted_range_uints(const unsigned int *a, int begin, int end, unsigned int key);
int count_sorted_range_ulls(const unsigned long long *a, int begin, int end, unsigned long long key);
int count_sorted_range_chars(const char *a, int begin, int end, char key);

// 返回首个 >= key 的下标，无则返回 n。
int lower_bound_ints(const int *a, int n, int key);
int lower_bound_lls(const long long *a, int n, long long key);
int lower_bound_doubles(const double *a, int n, double key);
int lower_bound_uints(const unsigned int *a, int n, unsigned int key);
int lower_bound_ulls(const unsigned long long *a, int n, unsigned long long key);
int lower_bound_chars(const char *a, int n, char key);

// 返回首个 > key 的下标，无则返回 n。
int upper_bound_ints(const int *a, int n, int key);
int upper_bound_lls(const long long *a, int n, long long key);
int upper_bound_doubles(const double *a, int n, double key);
int upper_bound_uints(const unsigned int *a, int n, unsigned int key);
int upper_bound_ulls(const unsigned long long *a, int n, unsigned long long key);
int upper_bound_chars(const char *a, int n, char key);

// 区间内首个 >= key 的下标，无则返回 end。
int lower_bound_range_ints(const int *a, int begin, int end, int key);
int lower_bound_range_lls(const long long *a, int begin, int end, long long key);
int lower_bound_range_doubles(const double *a, int begin, int end, double key);
int lower_bound_range_uints(const unsigned int *a, int begin, int end, unsigned int key);
int lower_bound_range_ulls(const unsigned long long *a, int begin, int end, unsigned long long key);
int lower_bound_range_chars(const char *a, int begin, int end, char key);

// 区间内首个 > key 的下标，无则返回 end。
int upper_bound_range_ints(const int *a, int begin, int end, int key);
int upper_bound_range_lls(const long long *a, int begin, int end, long long key);
int upper_bound_range_doubles(const double *a, int begin, int end, double key);
int upper_bound_range_uints(const unsigned int *a, int begin, int end, unsigned int key);
int upper_bound_range_ulls(const unsigned long long *a, int begin, int end, unsigned long long key);
int upper_bound_range_chars(const char *a, int begin, int end, char key);
```

### 数组区间与序列

#### 连续子段与序列

[源码](exam.c#L1944) · `GROUP:sequence`

整数中间结果须在 long long 范围内；浮点输入和结果有限；最长段空数组返回 0。

```c
// 返回最大连续子段和（至少一个元素）。
long long max_subarray_sum_ints(const int *a, int n);
long long max_subarray_sum_lls(const long long *a, int n);
double max_subarray_sum_doubles(const double *a, int n);

// 返回最长连续相等段的长度。
int longest_equal_run_ints(const int *a, int n);
int longest_equal_run_lls(const long long *a, int n);
int longest_equal_run_doubles(const double *a, int n);

// 返回最长连续每项比前一项大 1 的段长度。
int longest_plus_one_run_ints(const int *a, int n);
int longest_plus_one_run_lls(const long long *a, int n);

// 返回最大的 a[i]-a[j]，i<j（至少两个元素）。
long long max_forward_diff_ints(const int *a, int n);
long long max_forward_diff_lls(const long long *a, int n);
double max_forward_diff_doubles(const double *a, int n);
```

#### 前缀和

[源码](exam.c#L2068) · `GROUP:prefix`

整数使用 long long 前缀和，浮点使用 double；`end` 不超过原数组长度，中间结果须可表示。

```c
// 构造前缀和；prefix[i] 是前 i 项之和，容量至少 n+1。
void build_prefix_ints(const int *a, int n, long long *prefix, size_t capacity);
void build_prefix_lls(const long long *a, int n, long long *prefix, size_t capacity);
void build_prefix_doubles(const double *a, int n, double *prefix, size_t capacity);

// 返回从 begin 到 end-1 的和，O(1)。
long long prefix_range_sum(const long long *prefix, int begin, int end);
double prefix_range_sum_doubles(const double *prefix, int begin, int end);
```

```c
int a[] = {1, 2, 3};
long long p[4];
build_prefix_ints(a, 3, p, 4);
long long s = prefix_range_sum(p, 1, 3); // 5
```

#### 差分数组

[源码](exam.c#L2106) · `GROUP:difference`

整数使用 long long 差分，浮点使用 double；`end <= n`，中间结果须可表示。

```c
// 构造差分数组 difference，容量至少 n+1。
void build_diff_ints(const int *a, int n, long long *difference, size_t capacity);
void build_diff_lls(const long long *a, int n, long long *difference, size_t capacity);
void build_diff_doubles(const double *a, int n, double *difference, size_t capacity);

// 将原数组从 begin 到 end-1 的各项加 delta，O(1)。
void diff_range_add(long long *difference, int n, int begin, int end, long long delta);
void diff_range_add_doubles(double *difference, int n, int begin, int end, double delta);

// 恢复数组到 out，容量至少 n。
void diff_to_lls(const long long *difference, int n, long long *out, size_t capacity);
void diff_to_doubles(const double *difference, int n, double *out, size_t capacity);
```

```c
int a[] = {1, 2, 3};
long long d[4], b[3];
build_diff_ints(a, 3, d, 4);
diff_range_add(d, 3, 1, 3, 5);
diff_to_lls(d, 3, b, 3); // 1, 7, 8
```

### 字符串操作

#### 字符串基础操作

[源码](exam.c#L2176) · `GROUP:strings`

按字节处理以 `\0` 结尾的字符串；修改类函数直接修改 s；字符查找、计数的目标字符不能为 `\0`。

```c
// 反转字符串。
void str_reverse(char *s);

// 字母转小写。
void str_lower(char *s);

// 字母转大写。
void str_upper(char *s);

// 删除开头和末尾的空白字符。
void str_trim(char *s);

// 判断是否为回文，是则 true。
bool str_is_palindrome(const char *s);

// 返回字符 key 出现次数。
int str_count_char(const char *s, char key);

// 返回非空子串 needle 出现次数；overlapping 为 true 时允许重叠。
int str_count_substr(const char *s, const char *needle, bool overlapping);

// 返回 target 最长连续出现的次数。
int str_longest_char_run(const char *s, char target);

// 按字符的无符号字节值升序排列。
void str_sort_chars(char *s);

// 删除重复字符，保留首次出现顺序，返回新长度。
int str_unique_chars(char *s);
```

#### 字符串编辑

[源码](exam.c#L2262) · `GROUP:stringedit`

直接修改 s；容量含 `\0`；输入字符串与 s 不重叠；替换或删除的字符不能为 `\0`。

```c
// 在下标 pos 处插入 text；capacity 是 s 总容量。
void str_insert(char *s, int pos, const char *text, size_t capacity);

// 从 pos 开始删除 count 个字符。
void str_erase(char *s, int pos, int count);

// 将所有 old_char 替换为 new_char，返回替换次数。
int str_replace_char(char *s, char old_char, char new_char);

// 删除所有 key 字符，返回删除次数。
int str_remove_char(char *s, char key);

// 将所有非空 needle 替换为 replacement（不重叠匹配），返回替换次数。
int str_replace_all(char *s, const char *needle, const char *replacement, size_t capacity);
```

#### 字符串拆分与连接

[源码](exam.c#L2337) · `GROUP:split`

二维字符数组传 `(char *)rows`（连接用 `(const char *)rows`）；rows/row_capacity 为总行数，width 为每行容量（含 `\0`）。输入输出不重叠，空间不足退出。

```c
// 按非空 delimiter 拆分 text，保留空字段，返回写入行数。
int str_split(const char *text, const char *delimiter, char *out_rows, size_t rows, size_t width);

// 按空白拆分 text，忽略空字段，返回写入行数。
int str_split_whitespace(const char *text, char *out_rows, size_t rows, size_t width);

// 用 delimiter 连接前 n 行，写入 output；capacity 为 output 总容量。
void str_join(const char *rows, int n, size_t row_capacity, size_t width, const char *delimiter, char *output, size_t capacity);
```

```c
char rows[10][20];
int n = str_split("a,b,c", ",", (char *)rows, 10, 20);
```

### 整数与数位

#### 整数运算

[源码](exam.c#L2418) · `GROUP:integer`

gcd/lcm 支持负数；整数中间结果须可表示，lcm 不得超出 unsigned long long。

```c
// 返回最大公约数（非负）。
unsigned long long gcd(long long a, long long b);

// 返回最小公倍数（非负）；任一个为 0 时返回 0。
unsigned long long lcm(long long a, long long b);

// 返回 base 的 exponent 次幂。
long long int_pow(long long base, unsigned int exponent);

// 返回 n!，n 为 0..20。
long long factorial_basic(int n);

// 判断 n 是否为质数；n<2 为 false，O(sqrt(n))。
bool is_prime(long long n);

// 返回 base 的 exponent 次幂对 modulus 的非负余数，modulus>0。
long long mod_pow(long long base, unsigned long long exponent, long long modulus);
```

#### 埃氏筛

[源码](exam.c#L2497) · `GROUP:sieve`

flags 容量至少 limit+1，`0 <= limit < INT_MAX`。

```c
// 标记 0..limit 的质数：flags[i] 为 1 表示质数，为 0 表示非质数。
void sieve_primes(unsigned char *flags, int limit, size_t capacity);
```

#### 位运算

[源码](exam.c#L2512) · `GROUP:bits`

按 64 位无符号整数处理，bit 为 0..63，从最低位开始；不修改传入变量。

```c
// 读取第 bit 位（0 或 1）。
int bit_get(unsigned long long x, int bit);

// 返回将第 bit 位设为 1 后的数。
unsigned long long bit_set(unsigned long long x, int bit);

// 返回将第 bit 位设为 0 后的数。
unsigned long long bit_clear(unsigned long long x, int bit);

// 返回将第 bit 位取反后的数。
unsigned long long bit_toggle(unsigned long long x, int bit);

// 返回值为 1 的位数。
int bit_count(unsigned long long x);

// 判断是否为 2 的整数次幂（0 不算）。
bool is_power_of_two(unsigned long long x);

// 返回最低的 1 所在的位下标，0 返回 -1。
int bit_lowest_set_index(unsigned long long x);

// 返回最高的 1 所在的位下标，0 返回 -1。
int bit_highest_set_index(unsigned long long x);

// 返回循环左移 count 位后的数。
unsigned long long bit_rotate_left(unsigned long long x, int count);
```

#### 进制转换与数位

[源码](exam.c#L2563) · `GROUP:base`

base 为 2..36，支持大小写，输出容量须足够；进制转换结果须可表示。

```c
// 将 base 进制字符串 s 转为整数，支持正负号。
long long base_to_int(const char *s, int base);

// 将 value 转成 base 进制字符串，写入 out。
void int_to_base(long long value, int base, char *out, size_t capacity);

// 返回绝对值的数位个数。
int int_digit_count(long long n, int base);

// 返回绝对值的各位数字之和。
int int_digit_sum(long long n, int base);

// 返回绝对值从低位数起第 position 位（从 0 开始），超出为 0。
int int_digit_at(long long n, int base, int position);

// 将绝对值各位从高到低写入 out，返回位数。
int int_to_digits(long long value, int base, int *out, size_t capacity);

// 将高位在前的 n 个数字转成非负整数。
long long digits_to_int(const int *digits, int n, int base);

// 反转十进制数位，保留正负号。
long long int_reverse_digits(long long n);
```

### 数值与高精度

#### 数值计算

[源码](exam.c#L2684) · `GROUP:numeric` · 补 `<math.h>`

浮点输入、容差及结果须有限；整数中间乘加须可表示。

```c
// 判断 a、b 是否在绝对或相对误差容许范围内；容差非负。
bool nearly_equal(double a, double b, double absolute_tolerance, double relative_tolerance);

// 按十进制小数位舍入，digits 为 -15..15。
double round_digits(double value, int digits);

// 二分求连续函数 f 的零点；端点夹根，tolerance>0，iterations 为最大迭代次数。
double bisect_root(double (*f)(double), double left, double right, double tolerance, int iterations);

// 在 begin 到 end-1 中找 predicate 首次为 true 的整数；必须先假后真，无解返回 end。
int first_true_int(int begin, int end, bool (*predicate)(int));

// 计算多项式在 x 处的值，coefficients 从常数项开始，count>0。
long long poly_eval_lls(const long long *coefficients, int count, long long x);
```

函数指针用法：先在 `main` 前定义函数，再在 `main` 中传入函数名。

```c
double f(double x) { return x*x - 2; }
bool predicate(int x) { return x >= 3; }
```

```c
double x = bisect_root(f, 0, 2, 1e-8, 100);
int k = first_true_int(-10, 10, predicate);
```

#### 复数运算

[源码](exam.c#L2755) · `GROUP:complex` · 补 `<math.h>`

`Complex` 有 `re`、`im` 两个字段；复制类型定义。

仅 `complex_print` 需 `print_double`（并补 `<float.h>`）；模板已有 `print_text`。

```c
// 用实部 real 和虚部 imaginary 构造复数。
Complex complex_new(double real, double imaginary);

// 返回 a+b。
Complex complex_add(Complex a, Complex b);

// 返回 a-b。
Complex complex_sub(Complex a, Complex b);

// 返回 a*b。
Complex complex_mul(Complex a, Complex b);

// 返回 a/b，b 不能为零。
Complex complex_div(Complex a, Complex b);

// 返回复数的模。
double complex_abs(Complex z);

// 依次输出实部、空格、虚部，digits 为小数位数，再输出 end。
void complex_print(Complex z, int digits, const char *end);
```

#### 高精度整数

[源码](exam.c#L2797) · `GROUP:bigint`

复制 `BigInt` 类型、`EXAM_BIGINT_CAP`（最大位数，默认 2048）和所需辅助函数。输入先初始化；out 可与输入为同一对象；除数非零，商向零截断、余数同被除数符号或为 0；容量不足退出。`sign` 为 -1/0/1，`len` 为有效位数，`d` 低位在前，零为 sign=0、len=1。乘法 O(a.len × b.len)。

读取大整数需 `read_word`；复制整组时也要复制它。

```c
// 将 *out 设为 0。
void bigint_zero(BigInt *out);

// 从带正负号的十进制字符串构造 *out。
void bigint_from_str(BigInt *out, const char *text);

// 从 long long 构造 *out。
void bigint_from_ll(BigInt *out, long long value);

// 读取大整数到 *out；try 版正常 EOF 返回 false。
bool try_read_bigint(BigInt *out);
void read_bigint(BigInt *out);

// 将大整数转换为字符串 out，容量含负号和终止符。
void bigint_to_str(const BigInt *a, char *out, size_t capacity);

// 输出大整数，再输出 end。
void bigint_print(const BigInt *a, const char *end);

// 比较 a 和 b，返回负数、0 或正数。
int bigint_compare(const BigInt *a, const BigInt *b);

// 将 a+b 写入 *out。
void bigint_add(BigInt *out, const BigInt *a, const BigInt *b);

// 将 a-b 写入 *out。
void bigint_sub(BigInt *out, const BigInt *a, const BigInt *b);

// 将 a*b 写入 *out。
void bigint_mul(BigInt *out, const BigInt *a, const BigInt *b);

// 将 a*factor 写入 *out。
void bigint_mul_small(BigInt *out, const BigInt *a, int factor);

// a 除以 int divisor，写入商和 int 余数。
void bigint_div_small(BigInt *quotient, int *remainder, const BigInt *a, int divisor);

// a 除以 b，写入大整数商和余数；两输出对象必须不同。
void bigint_divmod(BigInt *quotient, BigInt *remainder, const BigInt *a, const BigInt *b);

// 计算 n! 写入 *out，n>=0。
void bigint_factorial(BigInt *out, int n);
```

```c
BigInt a, b, c;
bigint_from_str(&a, "12345678901234567890");
bigint_from_ll(&b, 2);
bigint_add(&c, &a, &b);
bigint_print(&c, "\n");
```

### 日期与时刻

#### 日期计算

[源码](exam.c#L3098) · `GROUP:date`

公历 1..9999 年；`Date` 字段 year、month、day。格式：`%Y %m %d` 补零，`%-Y %-m %-d` 不补零，`%%` 输出百分号。

模板已有 `read_int`。

```c
// 判断 year 是否为闰年。
bool date_is_leap(int year);

// 返回指定年月的天数。
int date_days_in_month(int year, int month);

// 判断日期是否合法。
bool date_valid(Date x);

// 构造日期。
Date date_new(int year, int month, int day);

// 依次读取年、月、日三个整数。
Date date_read(void);

// 返回当年第几天（从 1 起）。
int date_day_of_year(Date x);

// 转为日期序号，0001-01-01 为 0。
int date_to_serial(Date x);

// 从日期序号构造日期。
Date date_from_serial(int serial);

// 返回 x 加 delta 天后的日期。
Date date_add_days(Date x, int delta);

// 返回 b-a 的天数。
int date_diff(Date a, Date b);

// 比较 a、b 日期，返回负数、0 或正数。
int date_compare(Date a, Date b);

// 按 format 输出日期，再输出 end。
void date_print(Date x, const char *format, const char *end);
```

#### 时刻计算

[源码](exam.c#L3189) · `GROUP:time`

24 小时制；`Time` 字段 hour、minute、second。格式：`%H %M %S` 补零，`%-H %-M %-S` 不补零，`%%` 输出百分号。

模板已有 `read_int`。

```c
// 判断时刻是否合法。
bool time_valid(Time t);

// 构造时、分、秒。
Time time_new(int h, int m, int s);

// 依次读取时、分、秒三个整数。
Time time_read(void);

// 返回从当天 00:00:00 起的秒数。
int time_to_seconds(Time t);

// 将 0..86399 秒转为时刻。
Time time_from_seconds(int seconds);

// 返回 b-a 的秒数，不自动跨日。
int time_diff(Time a, Time b);

// 返回 t 加 delta 秒后的时刻，按 24 小时循环。
Time time_add_seconds(Time t, int delta);

// 返回下一秒。
Time time_next_second(Time t);

// 返回加 60 秒后的时刻。
Time time_next_minute(Time t);

// 按 format 输出时刻，再输出 end。
void time_print(Time t, const char *format, const char *end);
```

### 枚举、结构体与算法框架

#### 排列与组合迭代

[源码](exam.c#L3254) · `GROUP:enumeration`

`0 <= r <= n <= EXAM_ENUM_CAP`（默认 64），第一次 next 取得首项，结束返回 false；结果是 0 起的下标，复制对应类型和容量宏。

```c
// 从 n 项中选 r 项，构造组合迭代器。
Combination combination_new(int n, int r);

// 取得下一个组合，成功 true，结果在 it->indices。
bool combination_next(Combination *it);

// 从 n 项中选 r 项，构造排列迭代器。
Permutation permutation_new(int n, int r);

// 取得下一个排列，成功 true，结果在 it->indices。
bool permutation_next(Permutation *it);
```

```c
Combination it = combination_new(5, 2);
while (combination_next(&it))
    print_ints(it.indices, it.r, " ", "\n");
```

### 映射与数据结构

键映射为从 0 开始的连续 ID；相同键返回相同 ID。`m.keys[id]` 反查键，`m.size` 为不同键数量。`{0}` 初始化，`memset(&m, 0, sizeof(m))` 清空。不要单独修改内部成员；清空后旧 ID 失效。每种 Map 单独复制整组（含类型、宏、辅助函数）。

除字符外，容量默认 10000，槽数为容量的两倍加一；容量满时新键退出，已有键仍可查。大对象用 `static`。哈希查询平均 O(1)、最坏 O(n)（字符串还与长度有关）；字符直接寻址 O(1)。无删除、扩容或动态分配。

```c
static StringMap m = {0};
static int count[STRING_MAP_CAP] = {0};
char word[STRING_MAP_WIDTH];
while (try_read_word(word, sizeof(word)))
    count[string_map_get_or_add(&m, word)]++;
for (int i = 0; i < m.size; ++i) {
    print_text(m.keys[i], " ");
    print_int(count[i], "\n");
}
```

小整数值域或字符计数可直接用数组；全部键提前已知时可排序、去重，再用 `find_sorted_*` 取得下标；少量键可用普通数组线性查找。

#### 整数 Map

[源码](exam.c#L3328) · `GROUP:map_int`

```c
// 查找已有键，返回 ID，不存在返回 -1。
int int_map_find(const IntMap *m, int key);

// 返回已有 ID；新键分配下一个 ID。
int int_map_get_or_add(IntMap *m, int key);
```

#### 长整数 Map

[源码](exam.c#L3363) · `GROUP:map_ll`

```c
// 查找已有键，返回 ID，不存在返回 -1。
int ll_map_find(const LLMap *m, long long key);

// 返回已有 ID；新键分配下一个 ID。
int ll_map_get_or_add(LLMap *m, long long key);
```

#### 无符号整数 Map

[源码](exam.c#L3398) · `GROUP:map_uint`

```c
// 查找已有键，返回 ID，不存在返回 -1。
int uint_map_find(const UIntMap *m, unsigned int key);

// 返回已有 ID；新键分配下一个 ID。
int uint_map_get_or_add(UIntMap *m, unsigned int key);
```

#### 无符号长整数 Map

[源码](exam.c#L3433) · `GROUP:map_ull`

```c
// 查找已有键，返回 ID，不存在返回 -1。
int ull_map_find(const ULLMap *m, unsigned long long key);

// 返回已有 ID；新键分配下一个 ID。
int ull_map_get_or_add(ULLMap *m, unsigned long long key);
```

#### 浮点 Map

[源码](exam.c#L3468) · `GROUP:map_double` · 补 `<math.h>`

仅有限值，精确比较，+0 与 -0 相同；NaN、无穷值退出。

```c
// 查找已有键，返回 ID，不存在返回 -1。
int double_map_find(const DoubleMap *m, double key);

// 返回已有 ID；新键分配下一个 ID。
int double_map_get_or_add(DoubleMap *m, double key);
```

#### 字符 Map

[源码](exam.c#L3508) · `GROUP:map_char`

全部 char 字节值（含 `\0`）；容量 UCHAR_MAX+1（通常 256）。

```c
// 查找已有键，返回 ID，不存在返回 -1。
int char_map_find(const CharMap *m, char key);

// 返回已有 ID；新键分配下一个 ID。
int char_map_get_or_add(CharMap *m, char key);
```

#### 字符串 Map

[源码](exam.c#L3531) · `GROUP:map_string`

复制键内容；`STRING_MAP_WIDTH` 默认 100（含 `\0`），最长 99 字节，超长退出。

```c
// 查找已有键，返回 ID，不存在返回 -1。
int string_map_find(const StringMap *m, const char *key);

// 返回已有 ID；新键分配下一个 ID。
int string_map_get_or_add(StringMap *m, const char *key);
```

## 算法框架

以下完整代码按题意修改，复制到 `main` 前。

### 结构体排序与查找框架

修改 Student、cmp 的比较字段及查找键；多个关键字依次比较。查找返回首个匹配下标，找不到 -1，二分要求 id 升序。

```c
typedef struct {
    int id;
    double score;
} Student;

int cmp(const void *pa, const void *pb) {
    const Student *a = pa, *b = pb;
    return (a->id > b->id) - (a->id < b->id);
}

int find_records_by(const Student *a, int n, int id) {
    for (int i = 0; i < n; ++i)
        if (a[i].id == id) return i;
    return -1;
}

int binary_search_records_by(const Student *a, int n, int id) {
    int l = 0, r = n;
    while (l < r) {
        int m = l + (r - l) / 2;
        if (a[m].id < id) l = m + 1;
        else r = m;
    }
    return l < n && a[l].id == id ? l : -1;
}
```

```c
Student a[] = {{3, 90}, {1, 95}, {2, 80}};
qsort(a, 3, sizeof a[0], cmp);
int p = binary_search_records_by(a, 3, 2);
```

### 算法框架：全排列

枚举 0..n-1 的全排列。修改候选、结束条件、剪枝和结果处理；n<=100，实际规模远小于容量，多组数据重置 used。

```c
int n, path[100];
bool used[100];

void dfs(int depth) {
    if (depth == n) {
        for (int i = 0; i < n; ++i)
            printf("%s%d", i ? " " : "", path[i]);
        putchar('\n');
        return;
    }
    for (int i = 0; i < n; ++i) {
        if (used[i]) continue;
        used[i] = true;
        path[depth] = i;
        dfs(depth + 1);
        used[i] = false;
    }
}
```

```c
n = 3;
memset(used, 0, sizeof used);
dfs(0);
```

### 算法框架：地图最短路

0 可通行，非零障碍；起终点必须在地图内，不可达返回 -1。修改 Point、dx/dy、通行条件；入队即标记。

```c
typedef struct { int x, y; } Point;

int bfs(int a[100][100], int n, int m, Point start, Point goal) {
    assert(n > 0 && n <= 100 && m > 0 && m <= 100);
    int dist[100][100];
    Point q[10000];
    int dx[] = {1, -1, 0, 0}, dy[] = {0, 0, 1, -1};
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < m; ++j) dist[i][j] = -1;
    if (a[start.x][start.y] || a[goal.x][goal.y]) return -1;
    int head = 0, tail = 0;
    q[tail++] = start;
    dist[start.x][start.y] = 0;
    while (head < tail) {
        Point p = q[head++];
        if (p.x == goal.x && p.y == goal.y) return dist[p.x][p.y];
        for (int k = 0; k < 4; ++k) {
            int x = p.x + dx[k], y = p.y + dy[k];
            if (x < 0 || x >= n || y < 0 || y >= m) continue;
            if (a[x][y] || dist[x][y] != -1) continue;
            dist[x][y] = dist[p.x][p.y] + 1;
            q[tail++] = (Point){x, y};
        }
    }
    return -1;
}
```

```c
int a[100][100] = {{0}};
int d = bfs(a, 3, 3, (Point){0,0}, (Point){2,2});
```

