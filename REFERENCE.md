# C 语言考试参考手册（临时静态资料）

配套文件：[exam.h](exam.h)。基于独立 PDF 手册 v1.0.1 的源码与参考数据整理，编写时整体引用，提交时手动提取。C99，面向单个源文件；无需专用工具。三个可修改算法框架收录于本文末尾的相应参考条目。

## 目录

- [快速开始](#快速开始) · [使用约定](#使用约定) · [语言速查](#语言速查) · [函数参考](#函数参考)

**语言速查**

- [数据类型与常量](#数据类型与常量-quick_types)：[整数类型](#整数类型-table_integers) · [浮点类型](#浮点类型-table_floating) · [常量与字面量](#常量与字面量-table_literals)
- [格式化输入输出](#格式化输入输出-quick_io)：[常用对象与标记](#常用对象与标记-table_io_objects) · [格式化输入输出函数](#格式化输入输出函数-table_formatted_io) · [基础格式速查](#基础格式速查-table_format_basic) · [常用格式变化](#常用格式变化-table_format_variations)
- [数学函数](#数学函数-quick_math)：[常用数学函数](#常用数学函数-table_math_common) · [整数绝对值](#整数绝对值-table_integer_abs) · [其他数学函数](#其他数学函数)
- [字符串操作](#字符串操作-quick_strings)：[字符串函数](#字符串函数-table_strings)
- [文件与内存](#文件与内存-quick_other)：[文件操作](#文件操作-table_file_io) · [文件打开模式](#文件打开模式-table_file_modes) · [分配与释放](#分配与释放-table_allocation) · [内存操作](#内存操作-table_memory_ops)

**函数参考 / 源码定位**

每个功能组均有参考入口和源码定位方式。GitHub 上的行号链接可直接跳转；本地阅读器若不支持跨文件行号跳转，打开 `exam.h`，搜索 `GROUP:组ID` 或 IDE 报错的准确符号名即可。修改本地文件后，以搜索标记为准。

- **[标量与字符串 IO](#标量与字符串-io-cat_scalar_io)**
  - [整数与文本 IO](#整数与文本-io-ref_template) · [源码](exam.h#L18) · `GROUP:template`
  - [长整数 IO](#长整数-io-ref_ll_io) · [源码](exam.h#L30) · `GROUP:ll_io`
  - [浮点数 IO](#浮点数-io-ref_double_io) · [源码](exam.h#L39) · `GROUP:double_io`
  - [字符 IO](#字符-io-ref_char_io) · [源码](exam.h#L57) · `GROUP:char_io`
  - [字符串输入](#字符串输入-ref_string_io) · [源码](exam.h#L66) · `GROUP:string_io`
- **[批量与流式 IO](#批量与流式-io-cat_batch_io)**
  - [数组输入](#数组输入-ref_read_arrays) · [源码](exam.h#L96) · `GROUP:read_arrays`
  - [数组输出](#数组输出-ref_print_arrays) · [源码](exam.h#L112) · `GROUP:print_arrays`
  - [EOF 判断](#eof-判断-ref_has_token) · [源码](exam.h#L139) · `GROUP:has_token`
  - [尝试读取](#尝试读取-ref_eof) · [源码](exam.h#L151) · `GROUP:eof`
  - [整行与原始字符](#整行与原始字符-ref_line) · [源码](exam.h#L198) · `GROUP:line`
- **[数组构造与修改](#数组构造与修改-cat_array_basic)**
  - [数组构造](#数组构造-ref_construct) · [源码](exam.h#L257) · `GROUP:construct`
  - [数组填充与复制](#数组填充与复制-ref_fill) · [源码](exam.h#L335) · `GROUP:fill`
  - [交换与反转](#交换与反转-ref_reverse) · [源码](exam.h#L366) · `GROUP:reverse`
- **[数组统计](#数组统计-cat_array_stats)**
  - [数组求和](#数组求和-ref_sum) · [源码](exam.h#L407) · `GROUP:sum`
  - [数组极值与下标](#数组极值与下标-ref_extreme) · [源码](exam.h#L442) · `GROUP:extreme`
  - [均值、方差与标准差](#均值方差与标准差-ref_statistics) · [源码](exam.h#L543) · `GROUP:statistics`
  - [中位数](#中位数-ref_median) · [源码](exam.h#L618) · `GROUP:median`
  - [频数统计](#频数统计-ref_frequency) · [源码](exam.h#L697) · `GROUP:frequency`
- **[数组排序与查找](#数组排序与查找-cat_array_order)**
  - [数组排序](#数组排序-ref_sort) · [源码](exam.h#L715) · `GROUP:sort`
  - [冒泡排序与去重](#冒泡排序与去重-ref_unique) · [源码](exam.h#L778) · `GROUP:unique`
  - [间接排序](#间接排序-ref_argsort) · [源码](exam.h#L878) · `GROUP:argsort`
  - [线性查找与计数](#线性查找与计数-ref_linear) · [源码](exam.h#L971) · `GROUP:linear`
  - [有序数组查找](#有序数组查找-ref_search) · [源码](exam.h#L1200) · `GROUP:search`
- **[数组区间与序列](#数组区间与序列-cat_array_range)**
  - [连续子段与序列](#连续子段与序列-ref_sequence) · [源码](exam.h#L1947) · `GROUP:sequence`
  - [前缀和](#前缀和-ref_prefix) · [源码](exam.h#L2071) · `GROUP:prefix`
  - [差分数组](#差分数组-ref_difference) · [源码](exam.h#L2109) · `GROUP:difference`
- **[字符串操作](#字符串操作-cat_string)**
  - [字符串基础操作](#字符串基础操作-ref_strings) · [源码](exam.h#L2179) · `GROUP:strings`
  - [字符串编辑](#字符串编辑-ref_stringedit) · [源码](exam.h#L2265) · `GROUP:stringedit`
  - [字符串拆分与连接](#字符串拆分与连接-ref_split) · [源码](exam.h#L2340) · `GROUP:split`
- **[整数与数位](#整数与数位-cat_integer_math)**
  - [整数运算](#整数运算-ref_integer) · [源码](exam.h#L2421) · `GROUP:integer`
  - [埃氏筛](#埃氏筛-ref_sieve) · [源码](exam.h#L2500) · `GROUP:sieve`
  - [位运算](#位运算-ref_bits) · [源码](exam.h#L2515) · `GROUP:bits`
  - [进制转换与数位](#进制转换与数位-ref_base) · [源码](exam.h#L2566) · `GROUP:base`
- **[数值与高精度](#数值与高精度-cat_numeric_math)**
  - [数值计算](#数值计算-ref_numeric) · [源码](exam.h#L2687) · `GROUP:numeric`
  - [复数运算](#复数运算-ref_complex) · [源码](exam.h#L2758) · `GROUP:complex`
  - [高精度整数](#高精度整数-ref_bigint) · [源码](exam.h#L2800) · `GROUP:bigint`
- **[日期与时刻](#日期与时刻-cat_calendar)**
  - [日期计算](#日期计算-ref_date) · [源码](exam.h#L3101) · `GROUP:date`
  - [时刻计算](#时刻计算-ref_time) · [源码](exam.h#L3192) · `GROUP:time`
- **[枚举、结构体与算法框架](#枚举结构体与算法框架-cat_algorithm)**
  - [排列与组合迭代](#排列与组合迭代-ref_enumeration) · [源码](exam.h#L3257) · `GROUP:enumeration`
  - [结构体排序与查找框架](#结构体排序与查找框架-ref_records) · [可复制框架](#结构体排序与查找框架源码-frame_records)
  - [算法框架：全排列](#算法框架全排列-ref_dfs) · [可复制框架](#算法框架全排列源码-frame_dfs)
  - [算法框架：地图最短路](#算法框架地图最短路-ref_bfs) · [可复制框架](#算法框架地图最短路源码-frame_bfs)

- **[映射与数据结构](#映射与数据结构-cat_map)**
  - [Map 使用方法与选型](#map-使用方法与选型)
  - [整数 Map](#整数-map-ref_map_int) · [源码](exam.h#L3331) · `GROUP:map_int`
  - [长整数 Map](#长整数-map-ref_map_ll) · [源码](exam.h#L3366) · `GROUP:map_ll`
  - [无符号整数 Map](#无符号整数-map-ref_map_uint) · [源码](exam.h#L3401) · `GROUP:map_uint`
  - [无符号长整数 Map](#无符号长整数-map-ref_map_ull) · [源码](exam.h#L3436) · `GROUP:map_ull`
  - [浮点 Map](#浮点-map-ref_map_double) · [源码](exam.h#L3471) · `GROUP:map_double`
  - [字符 Map](#字符-map-ref_map_char) · [源码](exam.h#L3511) · `GROUP:map_char`
  - [字符串 Map](#字符串-map-ref_map_string) · [源码](exam.h#L3534) · `GROUP:map_string`

## 快速开始

将 `exam.h` 与当前题目的 C 文件放在同一目录。复制下面的初始模板，光标放到 `main` 内的空行直接写题。

```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdbool.h>
#include <ctype.h>
#include <assert.h>
#include "exam.h"

int main(void) {

    return 0;
}
```

### 编写和提交

1. 引用 `exam.h`，查阅本文并直接调用函数；正常编译、运行和调试。
2. 编写完成后删除 `#include "exam.h"`（保留其他标准库头文件）。根据 IDE 的未声明函数、未知类型、未定义宏等报错，在头文件内按准确符号名搜索。
3. 将缺失函数的完整定义、必要类型、宏、常量以及额外标准库引用复制到 `main` 前；依赖应先定义再使用。若出现新报错，继续补充；相同定义只复制一次。对于 `qsort` 的比较器等不要遗漏函数指针引用。数学函数在某些 GCC 环境中链接时需要 `-lm`。
4. 重新完整编译、运行样例及边界数据；确认没有自定义头文件引用后提交独立源文件。IDE 无诊断不是链接成功的保证。

不要把整个头文件当作答题模板重复粘贴。通常只需要实际用到的少数定义。结构体、DFS、BFS 框架请从本文对应代码块复制，根据题意修改。

[返回目录](#目录)

## 使用约定

- 命名：操作在前，类型在后；`last` 表示末次，`sorted` 要求升序，`range` 表示左闭右开区间，顺序固定为操作、last、sorted、range、类型。无 sorted 不要求有序。旧 `linear_search_ints` 改为 `find_ints`，旧 `binary_search_*` 改为 `find_sorted_*`，不保留同义包装。
- C99；下标从 0 开始，`n` 为有效元素数量，`capacity` 为目标元素容量（字符串包含结尾 `\0`）；区间通常为左闭右开 `[begin, end)`，具体以条目为准。空数组行为见条目。
- `int`、`long long`、`double` 的变体采用相同的操作含义；仅有的变体以完整签名为准。整数计算及中间结果须在适用类型范围内，浮点算法按条目保证有限输入。
- 数值读取遵循 `scanf`；调用者保证格式和可表示范围。`read_line` 跳过前导空白（包括空行及行首缩进）；保留当前行原样用 `read_rest`，读取原始字符用 `read_char_raw`。`try_read_*` 的正常 EOF 为 `false`，输入错误仍可能终止程序。
- 输出 `end` 为末尾字符串；数组输出 `separator` 为元素之间的分隔符；不需要后缀时使用 `""`，换行用 `"\n"`。浮点输出按指定小数位舍入后去除负零。字符串容量含 NUL，不要与明确要求不重叠的输入共享缓冲区。
- 断言用于调用约定，不能替代必要的输入检查；不要关闭断言后依赖它保护非法参数。标准库函数、算法辅助函数、类型与宏同样可能是手动提取的依赖。
- 函数声明代码块用于查看接口，不是函数实现；编写代码时复制调用示例，手动提取时到 `exam.h` 复制定义。文中标记为框架的完整定义例外。

[返回目录](#目录)

## 语言速查

### 数据类型与常量 (quick_types)

#### 整数类型 (table_integers)

| 类型 | 存储（常见） | 值范围 | 值范围（科学计数法，保守取整） |
| --- | --- | --- | --- |
| `char` | 1 字节 | -128 到 127 或 0 到 255 |  |
| `int` | 4 字节 | -2,147,483,648 到 2,147,483,647 | $\pm 2 \times 10^{9}$ |
| `unsigned int` | 4 字节 | 0 到 4,294,967,295 | $0$ 到 $4 \times 10^{9}$ |
| `long long` | 8 字节 | -9,223,372,036,854,775,808 到 9,223,372,036,854,775,807 | $\pm 9 \times 10^{18}$ |
| `unsigned long long` | 8 字节 | 0 到 18,446,744,073,709,551,615 | $0$ 到 $1.8 \times 10^{19}$ |

#### 浮点类型 (table_floating)

| 类型 | 存储大小 | 值范围（科学计数法，保守取整） | 精度 |
| --- | --- | --- | --- |
| `double` | 8 字节 | $2 \times 10^{-308}$ 到 $1 \times 10^{308}$ | 15 位有效位 |
| `long double` | 依实现而定 | 范围与精度至少不低于 double | 依实现而定 |

#### 常量与字面量 (table_literals)

| 类别 | 示例 | 说明 |
| --- | --- | --- |
| 整数与类型后缀 | `30`、`30u`、`30LL` | 分别为 `int`、`unsigned int`、`long long`。 |
| 不同进制 | `85`、`0213`、`0x4b` | 分别为十、八、十六进制；注意前导 `0`。 |
| 浮点数 | `3.14159`、`3.14e2` | 默认 `double`；`e2` 表示乘以10²。 |

存储大小与范围为常见实现，并非 C99 统一规定；`char` 的符号和 `long double` 的表示依平台而定。

[返回目录](#目录)

### 格式化输入输出 (quick_io)

#### 常用对象与标记 (table_io_objects)

| 变量/宏 | 描述 |
| --- | --- |
| `FILE` | 文件流类型，适合存储文件流信息的对象类型。 |
| `NULL` | 空指针常量的值。 |
| `EOF` | 表示已经到达文件结束的负整数。 |
| `stderr`、`stdin`、`stdout` | 指向 `FILE` 类型的指针，分别对应标准错误、标准输入、标准输出流。 |

#### 格式化输入输出函数 (table_formatted_io)

| 函数签名 | 简短描述 | 详细描述 |
| --- | --- | --- |
| `int scanf(const char *format, ...);` | 从标准输入 | 返回成功赋值的项数；首次赋值前发生输入失败时返回 EOF。 |
| `int sscanf(const char *str, const char *format, ...);` | 从字符串输入 | 按格式从字符串读取，返回成功赋值的项数；检查是否达到所需字段数。 |
| `int printf(const char *format, ...);` | 输出到标准输出 | 发送格式化输出到标准输出 `stdout`。 |
| `int sprintf(char *str, const char *format, ...);` | 输出到字符串 | 写入字符串并补终止符；不检查容量，必须确保目标空间足够。 |
| `int snprintf(char *str, size_t size, const char *format, ...);` | 限长输出到字符串 | size > 0 时最多写 size-1 个字符并补终止符；返回本来需要的字符数（不含终止符），返回值 >= size 表示被截断。 |

#### 基础格式速查 (table_format_basic)

| 类型 / 用途 | `int` | `unsigned int` | `long long` | `double` | 字符 | 字符串 |
| --- | --- | --- | --- | --- | --- | --- |
| `scanf` 输入 | `%d` | `%u` | `%lld` | `%lf` | `%c` | `%s` |
| `printf` 输出 | `%d` | `%u` | `%lld` | `%f` | `%c` | `%s` |

#### 常用格式变化 (table_format_variations)

| 用途 | 写法 | 示例 | 说明 |
| --- | --- | --- | --- |
| **重要：字符与整行输入** | `" %c"`、`" %99[^\n]"` | 跳过空白读字符；读入含内部空格的文本 | 前导空格跳过空白；后者读到换行前，`s` 至少100字节。要保留行首空格或读取空行，用 `fgets`（可能保留末尾换行）。 |
| 限制字符串输入长度 | `%19s` | 读入 `char s[20]` | 最多读19个字符，另留一位存终止符；遇空白停止。 |
| 按宽度拆分输入 | `%4d%2d%2d` | `20261110` → `2026`、`11`、`10` | 输入宽度表示每项最多读取的字符数。 |
| 输出宽度与对齐 | `%5d`、`%-5d`、`%05d` | `42` → `[   42]`、`[42   ]`、`[00042]` | 最小宽度为5；依次为右对齐、左对齐、补零。方括号仅展示空格，超过宽度照常输出。 |
| 输出精度与长度 | `%.2f`、`%.2e`、`%.2s` | `123.0` → `123.00`、`1.23e+02`；`"abcdef"` → `ab` | 前两项保留两位小数；后一项最多输出两个字符。只改变输出形式。 |
| 输出正号与百分号 | `%+d`、`%%` | `42` → `+42`；输出 `%` | `%%` 不消耗参数。 |
| 进制输出 | `%o`、`%x`、`%X` | `42u` → `52`、`2a`、`2A` | 八进制、十六进制小写 / 大写。 |

[返回目录](#目录)

### 数学函数 (quick_math)

#### 常用数学函数 (table_math_common)

| 函数签名（math.h） | 用途 | 返回值与易错点 |
| --- | --- | --- |
| `double fabs(double x);` | 浮点绝对值 | 返回 x 的绝对值；整数绝对值用 abs / labs / llabs。 |
| `double log(double x);` | 自然对数 | 返回以 e 为底的对数；通常要求 x > 0，不能把 log 当成以 10 为底。 |
| `double log10(double x);` | 常用对数 | 返回以 10 为底的对数；通常要求 x > 0。 |
| `double pow(double x, double y);` | 乘方 | 返回 x 的 y 次幂；返回浮点数。负底数配非整数指数无实数结果；精确整数幂见整数运算。 |
| `double sqrt(double x);` | 平方根 | 返回非负平方根；通常要求 x >= 0。 |
| `double ceil(double x);` | 向上取整 | 返回不小于 x 的最小整数值，返回类型仍为 double；ceil(-1.2) 为 -1。 |
| `double floor(double x);` | 向下取整 | 返回不大于 x 的最大整数值，返回类型仍为 double；floor(-1.2) 为 -2。 |

#### 整数绝对值 (table_integer_abs)

| 函数签名（stdlib.h） | 用途 | 注意事项 |
| --- | --- | --- |
| `int abs(int x);` | int 绝对值 | 结果必须能由 int 表示；不能用它处理浮点数。 |
| `long labs(long x);` | long 绝对值 | 结果必须能由 long 表示。 |
| `long long llabs(long long x);` | long long 绝对值（C99） | 结果必须能由 long long 表示；最小负值的绝对值可能溢出。 |

#### 其他数学函数

- **三角函数**：`sin`、`cos`、`tan`：正弦、余弦、正切（弧度）；`asin`、`acos`、`atan`：反三角函数；`atan2(y,x)`：带象限的反正切。
- **指数与对数**：`exp`、`exp2`：e 或 2 的幂；`expm1`、`log1p`：exp(x)-1、log(1+x)；`log2`：以 2 为底；`logb`、`ilogb`：取浮点指数。
- **取整**：`trunc`：向零取整。
- **余数**：`fmod`：浮点取余。

[返回目录](#目录)

### 字符串操作 (quick_strings)

#### 字符串函数 (table_strings)

| 函数签名（string.h） | 用途 | 使用前提与返回值 |
| --- | --- | --- |
| `char *strcat(char *dest, const char *src);` | 追加 | 追加整个 src 并补终止符；dest 空间必须足够，两块区域不能重叠。 |
| `char *strncat(char *dest, const char *src, size_t n);` | 限长追加 | 最多追加 n 个源字符，再补终止符；n 不是 dest 的总容量，仍需留足空间。 |
| `char *strchr(const char *str, int c);` | 查找字符 | 返回目标字符第一次出现的位置，找不到返回 NULL。 |
| `int strcmp(const char *str1, const char *str2);` | 比较 | 按字典顺序比较；返回负数、零、正数，不能假设只返回 -1、0、1。 |
| `int strncmp(const char *str1, const char *str2, size_t n);` | 限长比较 | 最多比较 n 个字符；返回负数、零、正数。 |
| `char *strcpy(char *dest, const char *src);` | 复制 | 复制包含终止符的整个字符串；dest 空间必须足够，源和目标不能重叠。 |
| `char *strncpy(char *dest, const char *src, size_t n);` | 限长复制 | 最多复制 n 个字符；源长度 >= n 时不会自动补终止符，短于 n 时补零。 |
| `size_t strlen(const char *str);` | 字符串长度 | 返回终止符前的字符字节数，不计终止符；返回 size_t，不是 int。 |
| `char *strstr(const char *haystack, const char *needle);` | 查找子串 | 返回子串首次匹配的位置，找不到返回 NULL；不是子序列匹配。 |

[返回目录](#目录)

### 文件与内存 (quick_other)

#### 文件操作 (table_file_io)

| 函数签名 | 简短描述 | 详细描述 |
| --- | --- | --- |
| `FILE *fopen(const char *filename, const char *mode);` | 打开文件 | 使用给定的模式 `mode` 打开 `filename` 所指向的文件。 |
| `int fclose(FILE *stream);` | 关闭流 | 关闭流 `stream`，刷新所有的缓冲区。 |
| `int fprintf(FILE *stream, const char *format, ...);` | 输出到指定流 | 发送格式化输出到流 `stream` 中。 |
| `int fscanf(FILE *stream, const char *format, ...);` | 从指定流输入 | 从流 `stream` 读取格式化输入。 |
| `char *fgets(char *str, int n, FILE *stream);` | 从流读取一行 | 从流 `stream` 读取最多 `n-1` 个字符到 `str`，遇到换行符或 `EOF` 停止；成功返回 `str`，失败返回 `NULL`。 |

#### 文件打开模式 (table_file_modes)

| 模式 | 描述 |
| --- | --- |
| `"r"` | 读取已有文件；不存在则打开失败。 |
| `"w"` | 写入；不存在则创建，存在则清空原内容。 |
| `"a"` | 追加写入；不存在则创建，写入位置在文件末尾。 |

#### 分配与释放 (table_allocation)

| 函数签名（stdlib.h） | 用途 | 返回值与注意事项 |
| --- | --- | --- |
| `void *malloc(size_t size);` | 分配内存 | 申请 size 字节，内容未初始化；失败返回 NULL。 |
| `void *calloc(size_t n, size_t size);` | 分配并清零 | 申请 n 个 size 字节的元素，全部字节清零；失败返回 NULL。 |
| `void *realloc(void *ptr, size_t size);` | 调整容量 | 成功返回新地址；失败返回 NULL 且原块仍有效，宜用临时指针接收。size 为 0 的行为不作统一假设。 |
| `void free(void *ptr);` | 释放内存 | 释放后不能再访问或重复释放；free(NULL) 无操作。 |

#### 内存操作 (table_memory_ops)

| 函数签名（string.h） | 用途 | 注意事项 |
| --- | --- | --- |
| `void *memset(void *ptr, int c, size_t n);` | 填充字节 | 将前 n 个字节填为 (unsigned char)c，返回 ptr；把 int 数组填成 1 不能直接 memset(...,1,...)。 |
| `void *memcpy(void *dest, const void *src, size_t n);` | 复制字节 | 源和目标不得重叠；返回 dest。 |
| `void *memmove(void *dest, const void *src, size_t n);` | 移动字节 | 允许源和目标重叠；返回 dest。 |

[返回目录](#目录)

## 函数参考

### 标量与字符串 IO (cat_scalar_io)

#### 整数与文本 IO (ref_template)

[头文件源码](exam.h#L18) · 搜索标记：`GROUP:template`

**使用要点**：`value` 为输出值，`end` 为后缀。`read_int()` 返回读取结果，不需要传入地址。

读取一个 int 整数；输出整数或文本，并追加 end 指定的后缀。

**函数接口**

```c
int read_int(void);
void print_int(int value, const char *end);
void print_text(const char *value, const char *end);
```

**使用条件**：输入符合 scanf 的整数格式且在 int 范围内。end 可为空字符串；不自动换行。读取失败时终止。

**调用示例**（在 `main` 中使用）

```c
int n = read_int();
print_text("n = ", "");
print_int(n, "\n");
```

**相关操作**：[长整数 IO](#长整数-io-ref_ll_io) · [浮点数 IO](#浮点数-io-ref_double_io) · [字符 IO](#字符-io-ref_char_io) · [数组输入](#数组输入-ref_read_arrays)

[返回目录](#目录) · [返回本类](#标量与字符串-io-cat_scalar_io)

#### 长整数 IO (ref_ll_io)

[头文件源码](exam.h#L30) · 搜索标记：`GROUP:ll_io`

**使用要点**：`read_ll()` 返回长整数；`print_ll(value, end)` 直接输出对应整数，end 可为空。

读取 long long，输出后缀由 end 指定。输入须在类型范围内。

**函数接口**

```c
long long read_ll(void);
void print_ll(long long value, const char *end);
```

**调用示例**（在 `main` 中使用）

```c
long long x = read_ll();
print_ll(x, "\n");
```

**相关操作**：[整数与文本 IO](#整数与文本-io-ref_template) · [浮点数 IO](#浮点数-io-ref_double_io)

[返回目录](#目录) · [返回本类](#标量与字符串-io-cat_scalar_io)

#### 浮点数 IO (ref_double_io)

[头文件源码](exam.h#L39) · 搜索标记：`GROUP:double_io`

**使用要点**：`digits` 是小数位数而不是有效数字；`end` 可为空。仅复制 `print_double` 时还需其所在组的 `float.h`。

读取 double；digits 为非负小数位数，end 为输出后缀。 舍入后为零时不输出负号（例如 -0.00 输出为 0.00），其余舍入与 printf 一致。默认 C 数值区域设置；digits 使用题目所需的合理精度。

**函数接口**

```c
double read_double(void);
void print_double(double value, int digits, const char *end);
```

**调用示例**（在 `main` 中使用）

```c
double x = read_double();
print_double(x, 2, "\n");
```

**相关操作**：[数组输出](#数组输出-ref_print_arrays) · [复数运算](#复数运算-ref_complex)

[返回目录](#目录) · [返回本类](#标量与字符串-io-cat_scalar_io)

#### 字符 IO (ref_char_io)

[头文件源码](exam.h#L57) · 搜索标记：`GROUP:char_io`

**使用要点**：`read_char()` 跳过空白，若题目需要读取空格或换行则使用 raw 系列。

读取下一个非空白字符；输出字符及 end 后缀。

**函数接口**

```c
char read_char(void);
void print_char(char value, const char *end);
```

**调用示例**（在 `main` 中使用）

```c
char c = read_char();
print_char(c, "\n");
```

**相关操作**：[整行与原始字符](#整行与原始字符-ref_line) · [字符串输入](#字符串输入-ref_string_io)

[返回目录](#目录) · [返回本类](#标量与字符串-io-cat_scalar_io)

#### 字符串输入 (ref_string_io)

[头文件源码](exam.h#L66) · 搜索标记：`GROUP:string_io`

**使用要点**：`s` 是可写字符缓冲区；`capacity` 是整个数组的容量，而非当前字符串长度。

read_word 读取一个非空白单词；read_line 跳过前导空白（包括空行、行首缩进），读取同行剩余内容。容量含 NUL；读取失败或容量不足时终止。

**函数接口**

```c
void read_word(char *s, size_t capacity);
void read_line(char *s, size_t capacity);
```

**调用示例**（在 `main` 中使用）

```c
char s[100];
read_word(s, 100);
print_text(s, "\n");
read_line(s, 100);
print_text(s, "\n");
```

**相关操作**：[整行与原始字符](#整行与原始字符-ref_line) · [尝试读取](#尝试读取-ref_eof) · [高精度整数](#高精度整数-ref_bigint)

[返回目录](#目录) · [返回本类](#标量与字符串-io-cat_scalar_io)

### 批量与流式 IO (cat_batch_io)

#### 数组输入 (ref_read_arrays)

[头文件源码](exam.h#L96) · 搜索标记：`GROUP:read_arrays`

**使用要点**：`a` 为目标数组，`n` 为本次读取元素数，`capacity` 为整个目标数组的元素数。三个类型分别调用对应函数。

按元素读取 n 项；目标数组容量至少为 n，输入须符合类型范围。三个类型可分别复制，无需其他可选 IO 板子。

**函数接口**

```c
void read_ints(int *a, int n, size_t capacity);
void read_lls(long long *a, int n, size_t capacity);
void read_doubles(double *a, int n, size_t capacity);
```

**调用示例**（在 `main` 中使用）

```c
int a[100];
read_ints(a, 3, 100);
```

示例采用 int 版本；long long 与 double 按完整签名使用同类接口。

**相关操作**：[数组输出](#数组输出-ref_print_arrays) · [数组构造](#数组构造-ref_construct)

[返回目录](#目录) · [返回本类](#批量与流式-io-cat_batch_io)

#### 数组输出 (ref_print_arrays)

[头文件源码](exam.h#L112) · 搜索标记：`GROUP:print_arrays`

**使用要点**：`a` 为只读数组；`n` 为有效长度；`separator` 和 `end` 均可为空串。浮点版本的 `digits` 位于分隔符参数之前。

separator 为元素间分隔符，end 为末尾字符串；digits 为非负小数位数。空数组只输出 end。

**函数接口**

```c
void print_ints(const int *a, int n, const char *separator, const char *end);
void print_lls(const long long *a, int n, const char *separator, const char *end);
void print_doubles(const double *a, int n, int digits, const char *separator, const char *end);
```

**详细说明**：整数的 int 和 long long 用法相同；double 需要额外指定小数位数 digits。 print_doubles 依赖浮点数 IO 的 print_double，统一消除舍入后的负零；仅复制整数数组输出时无需该依赖。

**调用示例**（在 `main` 中使用）

```c
int a[] = {1, 2, 3};
print_ints(a, 3, " ", "\n");
double b[] = {1.5, 2};
print_doubles(b, 2, 2, " ", "\n");
```

**相关操作**：[数组输入](#数组输入-ref_read_arrays) · [浮点数 IO](#浮点数-io-ref_double_io)

[返回目录](#目录) · [返回本类](#批量与流式-io-cat_batch_io)

#### EOF 判断 (ref_has_token)

[头文件源码](exam.h#L139) · 搜索标记：`GROUP:has_token`

跳过前导空白，检查是否仍有非空白输入；保留下一个非空白字符。正常 EOF 返回 false，读取错误时终止。适用于按字段读取。

**函数接口**

```c
bool has_token(void);
```

**调用示例**（在 `main` 中使用）

```c
while (has_token()) {
    int n = read_int();
    print_int(n, "\n");
}
```

**相关操作**：[尝试读取](#尝试读取-ref_eof) · [整行与原始字符](#整行与原始字符-ref_line)

[返回目录](#目录) · [返回本类](#批量与流式-io-cat_batch_io)

#### 尝试读取 (ref_eof)

[头文件源码](exam.h#L151) · 搜索标记：`GROUP:eof`

**使用要点**：`out` 是输出变量的地址；返回 `true` 时才能使用本次读取结果。字符串版本直接传入数组及容量。

正常 EOF 返回 false；读取失败时终止程序。数值读取遵循 scanf 规则，须由使用者保证输入格式正确、数值可表示。 不依赖其他可选 IO 板子。

**函数接口**

```c
bool try_read_int(int *out);
bool try_read_ll(long long *out);
bool try_read_double(double *out);
bool try_read_char(char *out);
bool try_read_word(char *s, size_t capacity);
```

**调用示例**（在 `main` 中使用）

```c
int x;
while (try_read_int(&x))
    print_int(x, "\n");
```

**相关操作**：[EOF 判断](#eof-判断-ref_has_token) · [整行与原始字符](#整行与原始字符-ref_line)

[返回目录](#目录) · [返回本类](#批量与流式-io-cat_batch_io)

#### 整行与原始字符 (ref_line)

[头文件源码](exam.h#L198) · 搜索标记：`GROUP:line`

**使用要点**：`skip_line()` 丢弃当前行剩余内容；`read_rest` 与 `try_read_rest` 读取当前行（可以为空）；raw 系列不跳过空白。

skip_line 丢弃当前行剩余内容；read_rest 保留行首空格和真实空行，消费行末；try_read_line 跳过前导空白，与字符串输入中的 read_line 同义，正常 EOF 返回 false。raw 保留原始字符。容量包含 NUL。

**函数接口**

```c
void skip_line(void);
bool try_read_line(char *s, size_t capacity);
void read_rest(char *s, size_t capacity);
bool try_read_rest(char *s, size_t capacity);
char read_char_raw(void);
bool try_read_char_raw(char *out);
```

**调用示例**（在 `main` 中使用）

```c
char s[100];
int n = read_int();
skip_line();
read_rest(s, 100);
```

**相关操作**：[字符串输入](#字符串输入-ref_string_io) · [尝试读取](#尝试读取-ref_eof)

[返回目录](#目录) · [返回本类](#批量与流式-io-cat_batch_io)

### 数组构造与修改 (cat_array_basic)

#### 数组构造 (ref_construct)

[头文件源码](exam.h#L257) · 搜索标记：`GROUP:construct`

**使用要点**：`destination` 为目标缓冲区，`count` 为复制元素数，`capacity` 为容量。返回写入的元素数量。range 的 `first`、`stop`、`step` 分别为起点、排除的终点和步长。

values 从已有数组复制，显式传入 count 和 capacity；range 为左闭右开区间，step 非零。容量不足终止。

**函数接口**

```c
int values_ints(int *destination, const int *values, size_t count, size_t capacity);
int range_ints(int *destination, int first, int stop, int step, size_t capacity);
int values_lls(long long *destination, const long long *items, size_t count, size_t capacity);
int range_lls(long long *destination, long long first, long long stop, long long step, size_t capacity);
int values_doubles(double *destination, const double *items, size_t count, size_t capacity);
```

**调用示例**（在 `main` 中使用）

```c
int a[10];
int n = range_ints(a, 1, 6, 2, 10);
```

示例采用 int 版本；long long 与 double 按完整签名使用同类接口。

**相关操作**：[数组填充与复制](#数组填充与复制-ref_fill) · [交换与反转](#交换与反转-ref_reverse)

[返回目录](#目录) · [返回本类](#数组构造与修改-cat_array_basic)

#### 数组填充与复制 (ref_fill)

[头文件源码](exam.h#L335) · 搜索标记：`GROUP:fill`

capacity 为目标数组元素容量；源数组至少有 n 个有效元素。复制支持重叠。

##### 填充

将数组前 n 项设为 value。

**函数接口**

```c
void fill_ints(int *a, int n, int value, size_t capacity);
void fill_lls(long long *a, int n, long long value, size_t capacity);
void fill_doubles(double *a, int n, double value, size_t capacity);
```

**使用条件**：目标容量至少为 n。

**复杂度**：O(n)

**调用示例**（在 `main` 中使用）

```c
int a[100];
fill_ints(a, 10, 1, 100);
```

示例采用 int 版本；long long 与 double 按完整签名使用同类接口。

##### 复制

复制源数组前 n 项，允许内存重叠。

**函数接口**

```c
void copy_ints(int *dest, const int *src, int n, size_t capacity);
void copy_lls(long long *dest, const long long *src, int n, size_t capacity);
void copy_doubles(double *dest, const double *src, int n, size_t capacity);
```

**使用条件**：源至少有 n 个元素，目标容量至少为 n。

**复杂度**：O(n)

**调用示例**（在 `main` 中使用）

```c
int a[] = {1, 2, 3}, b[3];
copy_ints(b, a, 3, 3);
```

示例采用 int 版本；long long 与 double 按完整签名使用同类接口。

**相关操作**：[数组构造](#数组构造-ref_construct) · [交换与反转](#交换与反转-ref_reverse)

[返回目录](#目录) · [返回本类](#数组构造与修改-cat_array_basic)

#### 交换与反转 (ref_reverse)

[头文件源码](exam.h#L366) · 搜索标记：`GROUP:reverse`

**使用要点**：`swap_ints` 交换两个有效下标；`reverse_*` 原地反转前 n 项。

原地修改数组；调用者保证下标有效。

**函数接口**

```c
void swap_ints(int *array, int i, int j);
void reverse_ints(int *array, int n);
void reverse_lls(long long *a,int n);
void reverse_doubles(double *a,int n);
void swap_lls(long long *a, int i, int j);
void swap_doubles(double *a, int i, int j);
```

交换支持 int、long long、double，原地修改。

**调用示例**（在 `main` 中使用）

```c
int a[] = {1, 2, 3};
swap_ints(a, 0, 1);
reverse_ints(a, 3);
```

示例采用 int 版本；long long 与 double 按完整签名使用同类接口。

**相关操作**：[数组排序](#数组排序-ref_sort) · [数组填充与复制](#数组填充与复制-ref_fill)

[返回目录](#目录) · [返回本类](#数组构造与修改-cat_array_basic)

### 数组统计 (cat_array_stats)

#### 数组求和 (ref_sum)

[头文件源码](exam.h#L407) · 搜索标记：`GROUP:sum`

整数版本返回 long long；累加过程不得溢出。浮点输入必须有限。空数组返回 0。

**函数接口**

```c
long long sum_ints(const int *a, int n);
long long sum_lls(const long long *a, int n);
double sum_doubles(const double *a, int n);
```

**调用示例**（在 `main` 中使用）

```c
int a[] = {1, 2, 3};
long long s = sum_ints(a, 3);
```

示例采用 int 版本；long long 与 double 按完整签名使用同类接口。

**相关操作**：[均值、方差与标准差](#均值方差与标准差-ref_statistics) · [前缀和](#前缀和-ref_prefix)

[返回目录](#目录) · [返回本类](#数组统计-cat_array_stats)

#### 数组极值与下标 (ref_extreme)

[头文件源码](exam.h#L442) · 搜索标记：`GROUP:extreme`

非空数组；浮点输入必须有限。argmin/argmax 返回首次出现的下标。

##### 最大值与最小值

返回数组最值。

**函数接口**

```c
int min_ints(const int *a, int n);
long long min_lls(const long long *a, int n);
double min_doubles(const double *a, int n);
int max_ints(const int *a, int n);
long long max_lls(const long long *a, int n);
double max_doubles(const double *a, int n);
```

**使用条件**：非空数组，浮点元素有限。

**复杂度**：O(n)

**调用示例**（在 `main` 中使用）

```c
int a[] = {5, 2, 5};
int x = max_ints(a, 3);
```

示例采用 int 版本；long long 与 double 按完整签名使用同类接口。

##### 最值下标

返回最小值或最大值首次出现的下标。

**函数接口**

```c
int argmin_ints(const int *a, int n);
int argmin_lls(const long long *a, int n);
int argmin_doubles(const double *a, int n);
int argmax_ints(const int *a, int n);
int argmax_lls(const long long *a, int n);
int argmax_doubles(const double *a, int n);
```

**返回值**：从 0 开始的下标。

**使用条件**：非空数组，浮点元素有限。

**复杂度**：O(n)

**调用示例**（在 `main` 中使用）

```c
int a[] = {5, 2, 5};
int p = argmax_ints(a, 3);
```

示例采用 int 版本；long long 与 double 按完整签名使用同类接口。

**相关操作**：[均值、方差与标准差](#均值方差与标准差-ref_statistics) · [中位数](#中位数-ref_median)

[返回目录](#目录) · [返回本类](#数组统计-cat_array_stats)

#### 均值、方差与标准差 (ref_statistics)

[头文件源码](exam.h#L543) · 搜索标记：`GROUP:statistics`

非空数组；方差为总体方差（除以 n），标准差为方差平方根。浮点输入有限。

##### 均值

返回算术平均值。

**函数接口**

```c
double mean_ints(const int *a, int n);
double mean_lls(const long long *a, int n);
double mean_doubles(const double *a,int n);
```

**使用条件**：非空数组，浮点元素有限。

**复杂度**：O(n)

**调用示例**（在 `main` 中使用）

```c
int a[] = {1, 3, 5};
double m = mean_ints(a, 3);
```

示例采用 int 版本；long long 与 double 按完整签名使用同类接口。

##### 方差与标准差

返回总体方差（除以 n）或其平方根。

**函数接口**

```c
double variance_ints(const int *a, int n);
double variance_lls(const long long *a, int n);
double variance_doubles(const double *a, int n);
double stddev_ints(const int *a, int n);
double stddev_lls(const long long *a, int n);
double stddev_doubles(const double *a, int n);
```

**使用条件**：非空数组，浮点元素有限。

**复杂度**：O(n)

**调用示例**（在 `main` 中使用）

```c
int a[] = {1, 3, 5};
double v = variance_ints(a, 3);
double s = stddev_ints(a, 3);
```

示例采用 int 版本；long long 与 double 按完整签名使用同类接口。

**相关操作**：[数组求和](#数组求和-ref_sum) · [中位数](#中位数-ref_median)

[返回目录](#目录) · [返回本类](#数组统计-cat_array_stats)

#### 中位数 (ref_median)

[头文件源码](exam.h#L618) · 搜索标记：`GROUP:median`

非空数组；复制后排序，不修改原数组，分配失败终止。浮点输入有限。

**函数接口**

```c
double median_ints(const int *a, int n);
double median_lls(const long long *a, int n);
double median_doubles(const double *a, int n);
double median_sorted_ints(const int *a, int n);
double median_sorted_lls(const long long *a, int n);
double median_sorted_doubles(const double *a, int n);
```

普通中位数复制并排序（通常 O(n log n)，额外 O(n) 空间）；`median_sorted_*` 要求非空升序数组、有限浮点，直接读取中间元素，O(1) 时间和空间，不需要复制数组。

**调用示例**（在 `main` 中使用）

```c
int a[] = {3, 1, 2};
double m = median_ints(a, 3);
```

示例采用 int 版本；long long 与 double 按完整签名使用同类接口。

**有序版本示例**

```c
int a[] = {1, 2, 3, 4};
double m = median_sorted_ints(a, 4);
```

**相关操作**：[数组排序](#数组排序-ref_sort) · [均值、方差与标准差](#均值方差与标准差-ref_statistics)

[返回目录](#目录) · [返回本类](#数组统计-cat_array_stats)

#### 频数统计 (ref_frequency)

[头文件源码](exam.h#L697) · 搜索标记：`GROUP:frequency`

**使用要点**：`values` 为输入，`frequency` 为写入的计数数组，`max_value` 为允许的最大值，`capacity` 为计数数组容量。

值域 0..max_value，频数数组容量至少 max_value+1；max_value 小于 INT_MAX。

**函数接口**

```c
void frequency_ints(const int *values, int n, int *frequency, int max_value, size_t capacity);
```

**调用示例**（在 `main` 中使用）

```c
int a[] = {1, 2, 1}, f[101];
frequency_ints(a, 3, f, 100, 101);
```

**相关操作**：[线性查找与计数](#线性查找与计数-ref_linear) · [冒泡排序与去重](#冒泡排序与去重-ref_unique)

[返回目录](#目录) · [返回本类](#数组统计-cat_array_stats)

### 数组排序与查找 (cat_array_order)

#### 数组排序 (ref_sort)

[头文件源码](exam.h#L715) · 搜索标记：`GROUP:sort`

**使用要点**：使用时按升序或降序选择相应函数；提取时把对应比较器的完整定义放在排序函数前。

原地排序；默认升序，desc 降序。浮点输入必须有限。比较器与函数一起复制。

**函数接口**

```c
void sort_ints(int *a, int n);
void sort_ints_desc(int *a, int n);
void sort_lls(long long *a, int n);
void sort_lls_desc(long long *a, int n);
void sort_doubles(double *a, int n);
void sort_doubles_desc(double *a, int n);
```

**调用示例**（在 `main` 中使用）

```c
int a[] = {3, 1, 2};
sort_ints(a, 3);
```

示例采用 int 版本；long long 与 double 按完整签名使用同类接口。

**相关操作**：[有序数组查找](#有序数组查找-ref_search) · [冒泡排序与去重](#冒泡排序与去重-ref_unique) · [间接排序](#间接排序-ref_argsort)

[返回目录](#目录) · [返回本类](#数组排序与查找-cat_array_order)

#### 冒泡排序与去重 (ref_unique)

[头文件源码](exam.h#L778) · 搜索标记：`GROUP:unique`

**使用要点**：去重后使用返回值更新有效长度；`unique_sorted_*` 只合并相邻重复元素，需先排序；普通 `unique_*` 不要求排序。

冒泡排序升序；unique_sorted 要求已排序，unique 保留首次出现顺序，返回去重后的有效长度。浮点有限。

**函数接口**

```c
void bubble_sort_ints(int *a, int n);
int unique_sorted_ints(int *a, int n);
int unique_ints(int *a, int n);
int unique_sorted_lls(long long *a, int n);
int unique_lls(long long *a, int n);
int unique_sorted_doubles(double *a, int n);
int unique_doubles(double *a, int n);
void bubble_sort_lls(long long *a, int n);
void bubble_sort_doubles(double *a, int n);
```

冒泡排序的三种类型均为升序，最坏 O(n²)；浮点必须不含 NaN。普通去重保留首次出现顺序，O(n²)；有序去重 O(n)。

**调用示例**（在 `main` 中使用）

```c
int a[] = {3, 1, 3};
bubble_sort_ints(a, 3);
int n = unique_sorted_ints(a, 3);
```

示例采用 int 版本；long long 与 double 按完整签名使用同类接口。

**相关操作**：[数组排序](#数组排序-ref_sort) · [频数统计](#频数统计-ref_frequency)

[返回目录](#目录) · [返回本类](#数组排序与查找-cat_array_order)

#### 间接排序 (ref_argsort)

[头文件源码](exam.h#L878) · 搜索标记：`GROUP:argsort`

**使用要点**：`order` 是输出下标数组，不是排序后的值；可通过 `a[order[i]]` 访问排序结果。

不改原数组；order 为原下标，按值升序，同值按原下标。容量至少 n。

**函数接口**

```c
void argsort_ints(const int *a, int n, int *order, size_t capacity);
```

**调用示例**（在 `main` 中使用）

```c
int a[] = {8, 3, 8, 2}, order[4];
argsort_ints(a, 4, order, 4);
```

**相关操作**：[数组排序](#数组排序-ref_sort) · [结构体排序与查找框架](#结构体排序与查找框架-ref_records)

[返回目录](#目录) · [返回本类](#数组排序与查找-cat_array_order)

#### 线性查找与计数 (ref_linear)

[头文件源码](exam.h#L971) · 搜索标记：`GROUP:linear`

不要求数组有序，也不改变数组。`key` 为待匹配的值；`n` 为有效长度，`begin`、`end` 为左闭右开区间，调用者保证 `0 <= begin <= end <= n`。首次/末次查找返回原数组下标，不存在返回 -1；计数返回匹配数量，空区间返回 0。浮点采用精确比较。

时间复杂度 O(n) 或 O(end-begin)，额外空间 O(1)。查找无需先排序，适合一次查询、动态数据及需要原始位置的题目。

##### 首次与末次查找

首次从左向右，末次从右向左。

**函数接口**

```c
int find_ints(const int *a, int n, int key);
int find_lls(const long long *a, int n, long long key);
int find_doubles(const double *a, int n, double key);
int find_uints(const unsigned int *a, int n, unsigned int key);
int find_ulls(const unsigned long long *a, int n, unsigned long long key);
int find_chars(const char *a, int n, char key);
int find_last_ints(const int *a, int n, int key);
int find_last_lls(const long long *a, int n, long long key);
int find_last_doubles(const double *a, int n, double key);
int find_last_uints(const unsigned int *a, int n, unsigned int key);
int find_last_ulls(const unsigned long long *a, int n, unsigned long long key);
int find_last_chars(const char *a, int n, char key);
```

**调用示例**

```c
int a[] = {3, 1, 3, 5};
int first = find_ints(a, 4, 3);
int last = find_last_ints(a, 4, 3);
```

##### 区间查找

直接返回原数组下标。查找第二次出现时从首次位置加一开始。

**函数接口**

```c
int find_range_ints(const int *a, int begin, int end, int key);
int find_range_lls(const long long *a, int begin, int end, long long key);
int find_range_doubles(const double *a, int begin, int end, double key);
int find_range_uints(const unsigned int *a, int begin, int end, unsigned int key);
int find_range_ulls(const unsigned long long *a, int begin, int end, unsigned long long key);
int find_range_chars(const char *a, int begin, int end, char key);
int find_last_range_ints(const int *a, int begin, int end, int key);
int find_last_range_lls(const long long *a, int begin, int end, long long key);
int find_last_range_doubles(const double *a, int begin, int end, double key);
int find_last_range_uints(const unsigned int *a, int begin, int end, unsigned int key);
int find_last_range_ulls(const unsigned long long *a, int begin, int end, unsigned long long key);
int find_last_range_chars(const char *a, int begin, int end, char key);
```

**调用示例**

```c
int a[] = {3, 1, 3, 5};
int first = find_ints(a, 4, 3);
int second = first == -1 ? -1 : find_range_ints(a, first + 1, 4, 3);
int last = find_last_range_ints(a, 1, 4, 3);
```

##### 出现次数

无需排序；如果已经有序，可改用 `count_sorted_*`。

**函数接口**

```c
int count_ints(const int *a, int n, int key);
int count_lls(const long long *a, int n, long long key);
int count_doubles(const double *a, int n, double key);
int count_uints(const unsigned int *a, int n, unsigned int key);
int count_ulls(const unsigned long long *a, int n, unsigned long long key);
int count_chars(const char *a, int n, char key);
int count_range_ints(const int *a, int begin, int end, int key);
int count_range_lls(const long long *a, int begin, int end, long long key);
int count_range_doubles(const double *a, int begin, int end, double key);
int count_range_uints(const unsigned int *a, int begin, int end, unsigned int key);
int count_range_ulls(const unsigned long long *a, int begin, int end, unsigned long long key);
int count_range_chars(const char *a, int begin, int end, char key);
```

**调用示例**

```c
int a[] = {3, 1, 3, 5};
int total = count_ints(a, 4, 3);
int part = count_range_ints(a, 1, 4, 3);
```

**相关操作**：[有序数组查找](#有序数组查找-ref_search) · [频数统计](#频数统计-ref_frequency)

[返回目录](#目录) · [返回本类](#数组排序与查找-cat_array_order)

#### 有序数组查找 (ref_search)

[头文件源码](exam.h#L1200) · 搜索标记：`GROUP:search`

要求数组或指定区间已升序排列；浮点键与元素必须不含 NaN，精确比较。不会自动排序。`n` 为有效元素数量；`begin`、`end` 为左闭右开范围，调用者保证合法。所有位置均为原数组下标。查询 O(log n) 或 O(log(end-begin))，空区间 O(1)，额外空间 O(1)。

##### 上下界

lower 返回首个不小于 key 的下标，upper 返回首个大于 key 的下标；没有满足条件的元素时返回 n（区间版本返回 end）。两者之间的 `[l,r)` 即相等元素范围。

**函数接口**

```c
int lower_bound_ints(const int *a, int n, int key);
int lower_bound_lls(const long long *a, int n, long long key);
int lower_bound_doubles(const double *a, int n, double key);
int lower_bound_uints(const unsigned int *a, int n, unsigned int key);
int lower_bound_ulls(const unsigned long long *a, int n, unsigned long long key);
int lower_bound_chars(const char *a, int n, char key);
int upper_bound_ints(const int *a, int n, int key);
int upper_bound_lls(const long long *a, int n, long long key);
int upper_bound_doubles(const double *a, int n, double key);
int upper_bound_uints(const unsigned int *a, int n, unsigned int key);
int upper_bound_ulls(const unsigned long long *a, int n, unsigned long long key);
int upper_bound_chars(const char *a, int n, char key);
int lower_bound_range_ints(const int *a, int begin, int end, int key);
int lower_bound_range_lls(const long long *a, int begin, int end, long long key);
int lower_bound_range_doubles(const double *a, int begin, int end, double key);
int lower_bound_range_uints(const unsigned int *a, int begin, int end, unsigned int key);
int lower_bound_range_ulls(const unsigned long long *a, int begin, int end, unsigned long long key);
int lower_bound_range_chars(const char *a, int begin, int end, char key);
int upper_bound_range_ints(const int *a, int begin, int end, int key);
int upper_bound_range_lls(const long long *a, int begin, int end, long long key);
int upper_bound_range_doubles(const double *a, int begin, int end, double key);
int upper_bound_range_uints(const unsigned int *a, int begin, int end, unsigned int key);
int upper_bound_range_ulls(const unsigned long long *a, int begin, int end, unsigned long long key);
int upper_bound_range_chars(const char *a, int begin, int end, char key);
```

**调用示例**

```c
int a[] = {1, 3, 3, 5};
int l = lower_bound_ints(a, 4, 3);
int r = upper_bound_ints(a, 4, 3);
```

##### 有序首次与末次查找

返回首次或末次匹配的位置，不存在返回 -1。

**函数接口**

```c
int find_sorted_ints(const int *a, int n, int key);
int find_sorted_lls(const long long *a, int n, long long key);
int find_sorted_doubles(const double *a, int n, double key);
int find_sorted_uints(const unsigned int *a, int n, unsigned int key);
int find_sorted_ulls(const unsigned long long *a, int n, unsigned long long key);
int find_sorted_chars(const char *a, int n, char key);
int find_last_sorted_ints(const int *a, int n, int key);
int find_last_sorted_lls(const long long *a, int n, long long key);
int find_last_sorted_doubles(const double *a, int n, double key);
int find_last_sorted_uints(const unsigned int *a, int n, unsigned int key);
int find_last_sorted_ulls(const unsigned long long *a, int n, unsigned long long key);
int find_last_sorted_chars(const char *a, int n, char key);
```

**调用示例**

```c
int a[] = {1, 3, 3, 5};
int first = find_sorted_ints(a, 4, 3);
int last = find_last_sorted_ints(a, 4, 3);
```

##### 有序区间查找

在指定区间二分查找，返回原数组下标。

**函数接口**

```c
int find_sorted_range_ints(const int *a, int begin, int end, int key);
int find_sorted_range_lls(const long long *a, int begin, int end, long long key);
int find_sorted_range_doubles(const double *a, int begin, int end, double key);
int find_sorted_range_uints(const unsigned int *a, int begin, int end, unsigned int key);
int find_sorted_range_ulls(const unsigned long long *a, int begin, int end, unsigned long long key);
int find_sorted_range_chars(const char *a, int begin, int end, char key);
int find_last_sorted_range_ints(const int *a, int begin, int end, int key);
int find_last_sorted_range_lls(const long long *a, int begin, int end, long long key);
int find_last_sorted_range_doubles(const double *a, int begin, int end, double key);
int find_last_sorted_range_uints(const unsigned int *a, int begin, int end, unsigned int key);
int find_last_sorted_range_ulls(const unsigned long long *a, int begin, int end, unsigned long long key);
int find_last_sorted_range_chars(const char *a, int begin, int end, char key);
```

**调用示例**

```c
int a[] = {1, 3, 3, 5};
int pos = find_sorted_range_ints(a, 2, 4, 3);
```

##### 有序出现次数

使用两次二分获得出现次数，不遍历匹配元素；不存在或空区间返回 0。

**函数接口**

```c
int count_sorted_ints(const int *a, int n, int key);
int count_sorted_lls(const long long *a, int n, long long key);
int count_sorted_doubles(const double *a, int n, double key);
int count_sorted_uints(const unsigned int *a, int n, unsigned int key);
int count_sorted_ulls(const unsigned long long *a, int n, unsigned long long key);
int count_sorted_chars(const char *a, int n, char key);
int count_sorted_range_ints(const int *a, int begin, int end, int key);
int count_sorted_range_lls(const long long *a, int begin, int end, long long key);
int count_sorted_range_doubles(const double *a, int begin, int end, double key);
int count_sorted_range_uints(const unsigned int *a, int begin, int end, unsigned int key);
int count_sorted_range_ulls(const unsigned long long *a, int begin, int end, unsigned long long key);
int count_sorted_range_chars(const char *a, int begin, int end, char key);
```

**调用示例**

```c
int a[] = {1, 3, 3, 5};
int total = count_sorted_ints(a, 4, 3);
int part = count_sorted_range_ints(a, 2, 4, 3);
```

**选择方法**：仅一次无序查询用线性查找；多次查询且可改变顺序时，可先排序；需要原始位置时不应直接排序。

**相关操作**：[数组排序](#数组排序-ref_sort) · [线性查找与计数](#线性查找与计数-ref_linear)

[返回目录](#目录) · [返回本类](#数组排序与查找-cat_array_order)

### 数组区间与序列 (cat_array_range)

#### 连续子段与序列 (ref_sequence)

[头文件源码](exam.h#L1947) · 搜索标记：`GROUP:sequence`

**使用要点**：`max_subarray_sum_ints` 返回最大连续子段和；两个 longest 函数返回长度；`max_forward_diff_ints` 返回满足 i<j 的最大差值。

最大连续子段和要求非空；最长相等/递增 1 连续段允许空数组。max_forward_diff_ints 最大化 a[i]-a[j]（i<j）。 max_forward_diff 至少两个元素。

**函数接口**

```c
long long max_subarray_sum_ints(const int *a, int n);
int longest_equal_run_ints(const int *a, int n);
int longest_plus_one_run_ints(const int *a, int n);
long long max_forward_diff_ints(const int *a, int n);
long long max_subarray_sum_lls(const long long *a, int n);
double max_subarray_sum_doubles(const double *a, int n);
int longest_equal_run_lls(const long long *a, int n);
int longest_equal_run_doubles(const double *a, int n);
int longest_plus_one_run_lls(const long long *a, int n);
long long max_forward_diff_lls(const long long *a, int n);
double max_forward_diff_doubles(const double *a, int n);
```

整数中间结果必须可表示于 long long；浮点输入及计算结果应有限，按精确相等判断连续段。连续递增 1 仅提供整数版本。各算法 O(n)，额外 O(1) 空间。

**调用示例**（在 `main` 中使用）

```c
int a[] = {-2, 3, 4, -1};
long long best = max_subarray_sum_ints(a, 4);
```

**相关操作**：[前缀和](#前缀和-ref_prefix) · [差分数组](#差分数组-ref_difference)

[返回目录](#目录) · [返回本类](#数组区间与序列-cat_array_range)

#### 前缀和 (ref_prefix)

[头文件源码](exam.h#L2071) · 搜索标记：`GROUP:prefix`

**使用要点**：`prefix` 为 long long 缓冲区，容量至少 n+1。先建表，再按 `[begin,end)` 查询。

原版整数前缀和。prefix 容量至少 n+1；区间为左闭右开 [begin,end)，end 不超过原数组长度。

**函数接口**

```c
void build_prefix_ints(const int *a, int n, long long *prefix, size_t capacity);
long long prefix_range_sum(const long long *prefix, int begin, int end);
```

**调用示例**（在 `main` 中使用）

```c
int a[] = {1, 2, 3};
long long p[4];
build_prefix_ints(a, 3, p, 4);
long long s = prefix_range_sum(p, 1, 3);
```

**相关操作**：[差分数组](#差分数组-ref_difference) · [连续子段与序列](#连续子段与序列-ref_sequence)

[返回目录](#目录) · [返回本类](#数组区间与序列-cat_array_range)

#### 差分数组 (ref_difference)

[头文件源码](exam.h#L2109) · 搜索标记：`GROUP:difference`

**使用要点**：`difference` 存放差分，`delta` 是区间增量；所有修改完成后用 `diff_to_lls` 恢复数组。

差分数组容量至少 n+1，更新区间左闭右开；所有中间整数计算须在 long long 范围内。

**函数接口**

```c
void build_diff_ints(const int *a, int n, long long *difference, size_t capacity);
void diff_range_add(long long *difference, int n, int begin, int end, long long delta);
void diff_to_lls(const long long *difference, int n, long long *out, size_t capacity);
```

**调用示例**（在 `main` 中使用）

```c
int a[] = {1, 2, 3};
long long d[4], b[3];
build_diff_ints(a, 3, d, 4);
diff_range_add(d, 3, 1, 3, 5);
diff_to_lls(d, 3, b, 3);
```

**相关操作**：[前缀和](#前缀和-ref_prefix)

[返回目录](#目录) · [返回本类](#数组区间与序列-cat_array_range)

### 字符串操作 (cat_string)

#### 字符串基础操作 (ref_strings)

[头文件源码](exam.h#L2179) · 搜索标记：`GROUP:strings`

**使用要点**：修改字符串的接口要求可写 NUL 结尾缓冲区；只读接口可接收字符串常量。`needle` 是非空子串，`overlapping` 控制重叠匹配。`str_unique_chars` 返回去重后的长度。

按字节处理 NUL 结尾字符串。子串查找可选择重叠计数；模式非空。去重保留首次出现顺序。

**函数接口**

```c
void str_reverse(char *s);
void str_lower(char *s);
void str_upper(char *s);
void str_trim(char *s);
bool str_is_palindrome(const char *s);
int str_count_char(const char *s, char key);
int str_count_substr(const char *s, const char *needle, bool overlapping);
int str_longest_char_run(const char *s, char target);
void str_sort_chars(char *s);
int str_unique_chars(char *s);
```

**调用示例**（在 `main` 中使用）

```c
char s[] = "  AbC  ";
str_trim(s);
str_lower(s);
```

**相关操作**：[字符串编辑](#字符串编辑-ref_stringedit) · [字符串拆分与连接](#字符串拆分与连接-ref_split)

[返回目录](#目录) · [返回本类](#字符串操作-cat_string)

#### 字符串编辑 (ref_stringedit)

[头文件源码](exam.h#L2265) · 搜索标记：`GROUP:stringedit`

**使用要点**：`pos` 为从 0 起的修改位置，`count` 为删除长度；replace/remove 类函数返回实际处理的次数。`capacity` 为目标缓冲区容量。

插入、删除、替换均原地修改，容量含 NUL；text、needle、replacement 不得与目标重叠。替换按非重叠匹配。

**函数接口**

```c
void str_insert(char *s, int pos, const char *text, size_t capacity);
void str_erase(char *s, int pos, int count);
int str_replace_char(char *s, char old_char, char new_char);
int str_remove_char(char *s, char key);
int str_replace_all(char *s, const char *needle, const char *replacement, size_t capacity);
```

**调用示例**（在 `main` 中使用）

```c
char s[100] = "abc";
str_insert(s, 1, "XY", 100);
```

**相关操作**：[字符串基础操作](#字符串基础操作-ref_strings) · [字符串拆分与连接](#字符串拆分与连接-ref_split)

[返回目录](#目录) · [返回本类](#字符串操作-cat_string)

#### 字符串拆分与连接 (ref_split)

[头文件源码](exam.h#L2340) · 搜索标记：`GROUP:split`

**使用要点**：`rows`/`row_capacity` 为二维字符数组的行数，`width` 为每行容量；用 `(char *)rows` 或 `(const char *)rows` 传入。拆分返回写入行数，连接的 `n` 为有效行数。

二维字符数组显式提供行数与行宽，传入 (char *)rows；按分隔符拆分保留空字段，按空白拆分忽略连续空白；连接容量含 NUL。 输出各行必须有足够空间；连接输入必须以 NUL 结尾，且不与目标重叠。

**函数接口**

```c
int str_split(const char *text, const char *delimiter, char *out_rows, size_t rows, size_t width);
int str_split_whitespace(const char *text, char *out_rows, size_t rows, size_t width);
void str_join(const char *rows, int n, size_t row_capacity, size_t width, const char *delimiter, char *output, size_t capacity);
```

**调用示例**（在 `main` 中使用）

```c
char rows[10][20], s[100];
int n = str_split("a,b", ",", (char *)rows, 10, 20);
str_join((const char *)rows, n, 10, 20, "-", s, 100);
```

**相关操作**：[字符串基础操作](#字符串基础操作-ref_strings) · [字符串编辑](#字符串编辑-ref_stringedit)

[返回目录](#目录) · [返回本类](#字符串操作-cat_string)

### 整数与数位 (cat_integer_math)

#### 整数运算 (ref_integer)

[头文件源码](exam.h#L2421) · 搜索标记：`GROUP:integer`

gcd/lcm 支持负数；普通幂中间乘积须可表示；阶乘 n 为 0..20。模快速幂保留防中间乘积溢出的算法。

##### 最大公约数与最小公倍数

计算非负的最大公约数、最小公倍数。

**函数接口**

```c
unsigned long long gcd(long long a, long long b);
unsigned long long lcm(long long a, long long b);
```

**使用条件**：最小公倍数须可由 unsigned long long 表示；任一为 0 时 lcm 为 0。

**调用示例**（在 `main` 中使用）

```c
unsigned long long g = gcd(-12, 18);
unsigned long long l = lcm(12, 18);
```

##### 整数幂与阶乘

整数快速幂与普通阶乘。

**函数接口**

```c
long long int_pow(long long base, unsigned int exponent);
long long factorial_basic(int n);
```

**使用条件**：幂的中间乘积须可表示；阶乘 n 为 0..20。

**调用示例**（在 `main` 中使用）

```c
long long p = int_pow(2, 10);
long long f = factorial_basic(10);
```

##### 质数判断

试除判断一个整数是否为质数。

**函数接口**

```c
bool is_prime(long long n);
```

**返回值**：n 小于 2 时为 false。

**复杂度**：O(sqrt(n))

**调用示例**（在 `main` 中使用）

```c
bool p = is_prime(97);
```

##### 模快速幂

计算 base 的 exponent 次幂对 modulus 的非负余数。

**函数接口**

```c
long long mod_pow(long long base, unsigned long long exponent, long long modulus);
```

**使用条件**：modulus > 0；保留避免中间乘积溢出的模乘算法。

**调用示例**（在 `main` 中使用）

```c
long long x = mod_pow(2, 10, 1000);
```

**相关操作**：[埃氏筛](#埃氏筛-ref_sieve) · [数值计算](#数值计算-ref_numeric) · [高精度整数](#高精度整数-ref_bigint)

[返回目录](#目录) · [返回本类](#整数与数位-cat_integer_math)

#### 埃氏筛 (ref_sieve)

[头文件源码](exam.h#L2500) · 搜索标记：`GROUP:sieve`

**使用要点**：`flags[i]` 表示 i 是否为质数（0/非零）；查阅范围为 0 到 limit（含）。

flags 容量至少 limit+1，0 与 1 非质数；limit 非负且小于 INT_MAX。

**函数接口**

```c
void sieve_primes(unsigned char *flags, int limit, size_t capacity);
```

**调用示例**（在 `main` 中使用）

```c
unsigned char flags[101];
sieve_primes(flags, 100, 101);
```

**相关操作**：[整数运算](#整数运算-ref_integer)

[返回目录](#目录) · [返回本类](#整数与数位-cat_integer_math)

#### 位运算 (ref_bits)

[头文件源码](exam.h#L2515) · 搜索标记：`GROUP:bits`

**使用要点**：`bit` 为从最低位起的位下标；set/clear/toggle/rotate 返回修改后的数，不原地修改参数。

按 64 位无符号整数处理，位下标 0..63。最低/最高置位对 0 返回 -1。

**函数接口**

```c
int bit_get(unsigned long long x, int bit);
unsigned long long bit_set(unsigned long long x, int bit);
unsigned long long bit_clear(unsigned long long x, int bit);
unsigned long long bit_toggle(unsigned long long x, int bit);
int bit_count(unsigned long long x);
bool is_power_of_two(unsigned long long x);
int bit_lowest_set_index(unsigned long long x);
int bit_highest_set_index(unsigned long long x);
unsigned long long bit_rotate_left(unsigned long long x, int count);
```

**调用示例**（在 `main` 中使用）

```c
unsigned long long x = bit_set(0, 3);
```

**相关操作**：[进制转换与数位](#进制转换与数位-ref_base) · [整数运算](#整数运算-ref_integer)

[返回目录](#目录) · [返回本类](#整数与数位-cat_integer_math)

#### 进制转换与数位 (ref_base)

[头文件源码](exam.h#L2566) · 搜索标记：`GROUP:base`

**使用要点**：`base` 为进制；`position` 从最低位开始。`out` 为结果缓冲区，`capacity` 为容量。

进制 2..36，字符支持大小写；转换输出须有足够容量。数位按绝对值处理；int_digit_at 从低位开始。digits_to_int 接受非负数位。

**函数接口**

```c
long long base_to_int(const char *s, int base);
void int_to_base(long long value, int base, char *out, size_t capacity);
int int_digit_count(long long n, int base);
int int_digit_sum(long long n, int base);
int int_digit_at(long long n, int base, int position);
int int_to_digits(long long value,int base, int *out,size_t capacity);
long long digits_to_int(const int *digits,int n,int base);
long long int_reverse_digits(long long n);
```

**调用示例**（在 `main` 中使用）

```c
char s[70];
int_to_base(-255, 16, s, 70);
```

**相关操作**：[位运算](#位运算-ref_bits) · [整数运算](#整数运算-ref_integer)

[返回目录](#目录) · [返回本类](#整数与数位-cat_integer_math)

### 数值与高精度 (cat_numeric_math)

#### 数值计算 (ref_numeric)

[头文件源码](exam.h#L2687) · 搜索标记：`GROUP:numeric`

浮点比较支持绝对和相对误差；round_digits 保留 -15..15 位；求根要求连续函数与异号端点；first_true 在左闭右开区间查找单调判定首次为真。多项式系数从常数项起，中间整数运算须可表示。

##### 浮点比较与四舍五入

使用绝对/相对误差比较；按十进制小数位舍入。

**函数接口**

```c
bool nearly_equal(double a, double b, double absolute_tolerance, double relative_tolerance);
double round_digits(double value, int digits);
```

**使用条件**：输入有限，容差非负；digits 为 -15..15。

**调用示例**（在 `main` 中使用）

```c
bool b = nearly_equal(1, 1.00001, 0.001, 0);
double x = round_digits(3.14159, 2);
```

##### 二分求根

在异号端点之间二分逼近连续函数的零点。

**函数接口**

```c
double bisect_root(double (*f)(double), double left, double right, double tolerance, int iterations);
```

**参数**：f 为函数指针，tolerance 为容差，iterations 为最大迭代次数。

**使用条件**：连续函数，端点夹根，容差为正，迭代次数为正。

**在 `main` 前定义辅助函数**

```c
double f(double x) { return x*x - 2; }
```

**调用示例**（在 `main` 中使用）

```c
double x = bisect_root(f, 0, 2, 1e-8, 100);
```

##### 二分答案

在左闭右开区间内查找单调判定首次为真。

**函数接口**

```c
int first_true_int(int begin, int end, bool (*predicate)(int));
```

**返回值**：首个满足条件的整数；无解时返回 end。

**使用条件**：predicate 在区间内先假后真。

**复杂度**：O(log(end-begin)) 次判定

**在 `main` 前定义辅助函数**

```c
bool predicate(int x) { return x >= 3; }
```

**调用示例**（在 `main` 中使用）

```c
int x = first_true_int(-10, 10, predicate);
```

##### 多项式求值

使用 Horner 法求值，系数从常数项到最高次。

**函数接口**

```c
long long poly_eval_lls(const long long *coefficients, int count, long long x);
```

**使用条件**：count > 0；中间整数乘加须可表示。

**复杂度**：O(count)

**调用示例**（在 `main` 中使用）

```c
long long a[] = {1, 2, 3};
long long y = poly_eval_lls(a, 3, 2);
```

**相关操作**：[整数运算](#整数运算-ref_integer) · [有序数组查找](#有序数组查找-ref_search)

[返回目录](#目录) · [返回本类](#数值与高精度-cat_numeric_math)

#### 复数运算 (ref_complex)

[头文件源码](exam.h#L2758) · 搜索标记：`GROUP:complex`

**使用要点**：先复制 `Complex` 类型及所用运算；`complex_print` 另外需要 `print_double`，不使用输出时不要复制它。

实部 re、虚部 im；除数非零。输出为实部、空格、虚部。 complex_print 依赖浮点数 IO 的 print_double，实部和虚部均消除舍入后的负零。只使用复数运算时可不复制输出函数。

**函数接口**

```c
Complex complex_new(double real, double imaginary);
Complex complex_add(Complex a, Complex b);
Complex complex_sub(Complex a, Complex b);
Complex complex_mul(Complex a, Complex b);
Complex complex_div(Complex a, Complex b);
double complex_abs(Complex z);
void complex_print(Complex z, int digits, const char *end);
```

**调用示例**（在 `main` 中使用）

```c
Complex a = complex_new(1, 2);
Complex b = complex_mul(a, a);
```

**相关操作**：[浮点数 IO](#浮点数-io-ref_double_io) · [数值计算](#数值计算-ref_numeric)

[返回目录](#目录) · [返回本类](#数值与高精度-cat_numeric_math)

#### 高精度整数 (ref_bigint)

[头文件源码](exam.h#L2800) · 搜索标记：`GROUP:bigint`

带符号十进制，EXAM_BIGINT_CAP 为最大位数；运算容量不足终止。先初始化；支持输出与输入别名，divmod 的商与余数必须不同，除数非零；商向零截断。读取功能依赖字符串输入板子的 read_word。 零的 sign=0、len=1；d 从低位起存储，每位 0..9。

**使用要点**：`out` 为结果对象的地址，输入大整数通常传 `&变量`；需要从输入直接读大整数时再复制 `read_word`。类型、容量宏和所用内部辅助函数请按 IDE 诊断补齐。

##### 高精度构造与输入

构造带符号十进制大整数或从输入读取。

**函数接口**

```c
void bigint_zero(BigInt *out);
void bigint_from_str(BigInt *out, const char *text);
void bigint_from_ll(BigInt *out, long long value);
bool try_read_bigint(BigInt *out);
void read_bigint(BigInt *out);
```

**详细说明**：BigInt 的 sign 为 -1/0/1，len 为有效位数，d 从低位起存储。零为 sign=0、len=1。若复制完整源码组，另复制字符串输入板子的 read_word（置于高精度源码前）。

**返回值**：try_read_bigint 在正常 EOF 时返回 false。

**使用条件**：EXAM_BIGINT_CAP 为最大位数；输入为十进制整数，可带正负号。

**调用示例**（在 `main` 中使用）

```c
BigInt a, b;
bigint_from_str(&a, "12345678901234567890");
bigint_from_ll(&b, -2);
```

##### 高精度转换与输出

转换成字符串或直接输出。

**函数接口**

```c
void bigint_to_str(const BigInt *a, char *out, size_t capacity);
void bigint_print(const BigInt *a, const char *end);
```

**详细说明**：完整源码组包含输入函数，需先复制 read_word；若只复制运算所需函数，则无此依赖。

**使用条件**：字符串容量包含负号与 NUL。

**调用示例**（在 `main` 中使用）

```c
BigInt a;
bigint_from_ll(&a, -123);
char s[32];
bigint_to_str(&a, s, 32);
bigint_print(&a, "\n");
```

##### 高精度比较

比较两个带符号高精度整数。

**函数接口**

```c
int bigint_compare(const BigInt *a, const BigInt *b);
```

**详细说明**：完整源码组包含输入函数，需先复制 read_word；若只复制运算所需函数，则无此依赖。

**返回值**：小于为负，相等为 0，大于为正。

**调用示例**（在 `main` 中使用）

```c
BigInt a, b;
bigint_from_ll(&a, -2);
bigint_from_ll(&b, 3);
int p = bigint_compare(&a, &b);
```

##### 高精度加减法

带符号加减，结果写入 out。

**函数接口**

```c
void bigint_add(BigInt *out, const BigInt *a, const BigInt *b);
void bigint_sub(BigInt *out, const BigInt *a, const BigInt *b);
```

**详细说明**：完整源码组包含输入函数，需先复制 read_word；若只复制运算所需函数，则无此依赖。

**使用条件**：输入已初始化，容量足够；输出允许与输入同一对象。

**调用示例**（在 `main` 中使用）

```c
BigInt a, b, c;
bigint_from_str(&a, "12345678901234567890");
bigint_from_ll(&b, 2);
bigint_add(&c, &a, &b);
bigint_sub(&c, &c, &b);
```

##### 高精度乘法

高精度相乘或乘 int。

**函数接口**

```c
void bigint_mul(BigInt *out, const BigInt *a, const BigInt *b);
void bigint_mul_small(BigInt *out, const BigInt *a, int factor);
```

**详细说明**：完整源码组包含输入函数，需先复制 read_word；若只复制运算所需函数，则无此依赖。

**使用条件**：结果位数不得超过 EXAM_BIGINT_CAP；允许输出别名。

**复杂度**：普通乘法 O(a.len × b.len)，乘小整数近似线性。

**调用示例**（在 `main` 中使用）

```c
BigInt a, b, c;
bigint_from_ll(&a, 123);
bigint_from_ll(&b, -45);
bigint_mul(&c, &a, &b);
bigint_mul_small(&c, &c, 2);
```

##### 高精度除法

求商与余数；商向零截断，余数符号同被除数或为零。

**函数接口**

```c
void bigint_div_small(BigInt *quotient, int *remainder, const BigInt *a, int divisor);
void bigint_divmod(BigInt *quotient, BigInt *remainder, const BigInt *a, const BigInt *b);
```

**详细说明**：完整源码组包含输入函数，需先复制 read_word；若只复制运算所需函数，则无此依赖。

**使用条件**：除数非零；商与余数必须是不同对象。

**调用示例**（在 `main` 中使用）

```c
BigInt a, b, q, r;
bigint_from_ll(&a, -17);
bigint_from_ll(&b, 5);
bigint_divmod(&q, &r, &a, &b);
```

##### 高精度阶乘

计算非负整数的阶乘。

**函数接口**

```c
void bigint_factorial(BigInt *out, int n);
```

**详细说明**：完整源码组包含输入函数，需先复制 read_word；若只复制运算所需函数，则无此依赖。

**使用条件**：n >= 0，结果位数须在容量内。

**调用示例**（在 `main` 中使用）

```c
BigInt a;
bigint_factorial(&a, 100);
bigint_print(&a, "\n");
```

**相关操作**：[字符串输入](#字符串输入-ref_string_io) · [整数运算](#整数运算-ref_integer)

[返回目录](#目录) · [返回本类](#数值与高精度-cat_numeric_math)

### 日期与时刻 (cat_calendar)

#### 日期计算 (ref_date)

[头文件源码](exam.h#L3101) · 搜索标记：`GROUP:date`

公历 1..9999 年；序号从 0001-01-01 的 0 开始。date_diff 为 b-a，打印支持 %Y %m %d、%-Y %-m %-d 和 %%；read 依赖模板。

**使用要点**：`Date` 为日期类型；先复制类型及所需函数。`delta` 为天数偏移，格式与输出后缀由 format/end 指定。

##### 日期构造与合法性

判断闰年、月天数，构造或读取日期。

**函数接口**

```c
bool date_is_leap(int year);
int date_days_in_month(int year, int month);
bool date_valid(Date x);
Date date_new(int year, int month, int day);
Date date_read(void);
```

**使用条件**：公历 1..9999 年。date_read 读取年、月、日三个整数。

**调用示例**（在 `main` 中使用）

```c
Date d = date_new(2024, 2, 29);
bool ok = date_valid(d);
```

##### 日期序号与加减

计算年内日序、日期序号、偏移和比较。

**函数接口**

```c
int date_day_of_year(Date x);
int date_to_serial(Date x);
Date date_from_serial(int serial);
Date date_add_days(Date x, int delta);
int date_diff(Date a, Date b);
int date_compare(Date a, Date b);
```

**返回值**：年内日序从 1 开始；日期序号从 0001-01-01 的 0 开始；diff 为 b-a。

**调用示例**（在 `main` 中使用）

```c
Date a = date_new(2024, 2, 28);
Date b = date_add_days(a, 1);
int n = date_diff(a, b);
```

##### 日期格式化输出

按照指定格式输出日期。

**函数接口**

```c
void date_print(Date x, const char *format, const char *end);
```

**详细说明**：支持 %Y %m %d、%-Y %-m %-d 和 %%；带减号的格式不补零。

**调用示例**（在 `main` 中使用）

```c
Date d = date_new(2024, 2, 29);
date_print(d, "%Y-%m-%d", "\n");
```

**相关操作**：[时刻计算](#时刻计算-ref_time)

[返回目录](#目录) · [返回本类](#日期与时刻-cat_calendar)

#### 时刻计算 (ref_time)

[头文件源码](exam.h#L3192) · 搜索标记：`GROUP:time`

24 小时制；加秒按日循环，diff 为 b-a，不自动跨日。打印支持 %H %M %S、%-H %-M %-S 和 %%；read 依赖模板。

**使用要点**：`Time` 为时刻类型；`delta` 为秒数偏移，`seconds` 为秒数；输出格式与后缀由 format/end 指定。

##### 时刻构造与转换

构造、读取时刻或与当日秒数转换。

**函数接口**

```c
bool time_valid(Time t);
Time time_new(int h, int m, int s);
Time time_read(void);
int time_to_seconds(Time t);
Time time_from_seconds(int seconds);
```

**使用条件**：24 小时制，秒数 0..86399。

**调用示例**（在 `main` 中使用）

```c
Time t = time_new(12, 30, 0);
int s = time_to_seconds(t);
```

##### 时刻加减

时刻偏移或求差。

**函数接口**

```c
int time_diff(Time a, Time b);
Time time_add_seconds(Time t, int delta);
Time time_next_second(Time t);
Time time_next_minute(Time t);
```

**返回值**：加秒按日循环；diff 为 b-a，不自动跨日。

**调用示例**（在 `main` 中使用）

```c
Time t = time_new(23, 59, 59);
t = time_next_second(t);
```

##### 时刻格式化输出

按照指定格式输出时刻。

**函数接口**

```c
void time_print(Time t, const char *format, const char *end);
```

**详细说明**：支持 %H %M %S、%-H %-M %-S 和 %%；带减号不补零。

**调用示例**（在 `main` 中使用）

```c
Time t = time_new(12, 30, 0);
time_print(t, "%H:%M:%S", "\n");
```

**相关操作**：[日期计算](#日期计算-ref_date)

[返回目录](#目录) · [返回本类](#日期与时刻-cat_calendar)

### 枚举、结构体与算法框架 (cat_algorithm)

#### 排列与组合迭代 (ref_enumeration)

[头文件源码](exam.h#L3257) · 搜索标记：`GROUP:enumeration`

**使用要点**：`n` 为候选数，`r` 为选取数；构造迭代器后用 `while (combination_next(&it))` 或 `while (permutation_next(&it))`，读取 `it.indices[0..r-1]`。需要复制对应类型及 `EXAM_ENUM_CAP`。

0 <= r <= n <= EXAM_ENUM_CAP；indices 为下标序列，next 返回是否存在下一项，首次调用获得第一项。

**函数接口**

```c
Combination combination_new(int n, int r);
bool combination_next(Combination *it);
Permutation permutation_new(int n, int r);
bool permutation_next(Permutation *it);
```

**调用示例**（在 `main` 中使用）

```c
Combination it = combination_new(5, 2);
while (combination_next(&it)) {
    for (int i = 0; i < it.r; ++i)
        print_int(it.indices[i], i+1==it.r ? "\n" : " ");
}
```

**相关操作**：[算法框架：全排列](#算法框架全排列-ref_dfs)

[返回目录](#目录) · [返回本类](#枚举结构体与算法框架-cat_algorithm)

#### 结构体排序与查找框架 (ref_records)

[跳到可复制框架](#结构体排序与查找框架源码-frame_records)。该框架按题意修改，不在通用头文件中定义。

结构体框架：根据题目替换 Student、字段与比较规则；排序直接 qsort，不再需要 Record 或通用包装。查找返回首个匹配下标，二分要求按 id 升序。

**函数接口**

```c
int cmp(const void *pa, const void *pb);
int find_records_by(const Student *a, int n, int id);
int binary_search_records_by(const Student *a, int n, int id);
```

**详细说明**：修改位置：Student 定义、cmp 比较字段以及查找键；多关键字排序在主关键字相等时继续比较次关键字。

**调用示例**（在 `main` 中使用）

```c
Student a[] = {{3, 90}, {1, 95}, {2, 80}};
qsort(a, 3, sizeof a[0], cmp);
int p = binary_search_records_by(a, 3, 2);
```

##### 结构体排序与查找框架源码 (frame_records)

复制以下完整定义至 `main` 前；保留模板的标准库头文件，按题目修改。调用示例见上。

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

**相关操作**：[数组排序](#数组排序-ref_sort) · [有序数组查找](#有序数组查找-ref_search)

[返回目录](#目录) · [返回本类](#枚举结构体与算法框架-cat_algorithm)

#### 算法框架：全排列 (ref_dfs)

[跳到可复制框架](#算法框架全排列源码-frame_dfs)。该框架按题意修改，不在通用头文件中定义。

典型实现：枚举 0 至 n-1 的全排列。修改候选、终止条件、剪枝与结果处理。n 不超过 100，实际规模应远小于容量。多组数据须重置 used。

**函数接口**

```c
void dfs(int depth);
```

**详细说明**：修改位置：n 与 path/used 为状态；depth==n 为终止条件；循环与 used 判断为候选及剪枝；输出处替换为计数或更新最优值；递归后恢复状态。

**调用示例**（在 `main` 中使用）

```c
n = 3;
memset(used, 0, sizeof used);
dfs(0);
```

##### 算法框架：全排列源码 (frame_dfs)

复制以下完整定义至 `main` 前；保留模板的标准库头文件，按题目修改。调用示例见上。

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

**相关操作**：[排列与组合迭代](#排列与组合迭代-ref_enumeration) · [算法框架：地图最短路](#算法框架地图最短路-ref_bfs)

[返回目录](#目录) · [返回本类](#枚举结构体与算法框架-cat_algorithm)

#### 算法框架：地图最短路 (ref_bfs)

[跳到可复制框架](#算法框架地图最短路源码-frame_bfs)。该框架按题意修改，不在通用头文件中定义。

典型实现：0 可通行，非零为障碍；起点终点必须位于地图内。修改状态、相邻点与通行条件。不可达返回 -1。

**函数接口**

```c
int bfs(int a[100][100], int n, int m, Point start, Point goal);
```

**详细说明**：修改位置：Point 为状态；dx/dy 定义邻接关系；边界、障碍和 dist 判断为通行条件；入队时标记，避免重复入队。

**调用示例**（在 `main` 中使用）

```c
int a[100][100] = {{0}};
int d = bfs(a, 3, 3, (Point){0,0}, (Point){2,2});
```

##### 算法框架：地图最短路源码 (frame_bfs)

复制以下完整定义至 `main` 前；保留模板的标准库头文件，按题目修改。调用示例见上。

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

**相关操作**：[算法框架：全排列](#算法框架全排列-ref_dfs)

[返回目录](#目录) · [返回本类](#枚举结构体与算法框架-cat_algorithm)

### 映射与数据结构 (cat_map)

#### Map 使用方法与选型

Map 将键映射为从 0 开始的连续整数 ID，按首次插入顺序分配。不是任意 value 容器：使用 ID 作为外部数组下标即可存储任意类型数据。

| 需求 | 建议 |
| --- | --- |
| 小整数值域、字符计数 | 直接用数组下标 |
| 极少量任意键 | 线性查找普通数组 |
| 所有键预先已知，且希望按值排序 | 排序、去重、二分查找（离散化） |
| 大量未知键、边读边插入 | Map |

**共同接口约定**：`find` 不插入，缺失返回 -1；`get_or_add` 返回已有 ID 或新建 ID；`m.keys[id]` 反查键（只读），`m.size` 为不同键数量。禁止直接修改 keys、slots 或 size。`{0}` 初始化，`memset(&m, 0, sizeof(m))` 清空，清空后旧 ID 失效。无删除、扩容或动态分配。容量满后已有键仍可查询，插入新键终止。建议大容量对象声明为 `static`，外部数据数组容量至少等于 Map 的键容量。

除字符外各组 `*_MAP_CAP` 默认为 10000，`*_MAP_SLOTS` 自动取 2 * CAP + 1，容量可修改但必须为正且槽数不溢出 int。平均查找与插入 O(1)，最坏 O(n)；字符串还需计入键长度。字符采用直接寻址 O(1)。反查 O(1)。每种 Map 独立复制：复制对应 `GROUP:map_*` 整组（包括宏、类型和辅助函数），无需其他 Map 或自定义依赖。

**统计单词频数**

```c
static StringMap m = {0};
static int count[STRING_MAP_CAP] = {0};
char word[STRING_MAP_WIDTH];
while (try_read_word(word, sizeof(word))) {
    int id = string_map_get_or_add(&m, word);
    count[id]++;
}
for (int i = 0; i < m.size; i++) {
    print_text(m.keys[i], " ");
    print_int(count[i], "\n");
}
```

**静态离散化**（不需要 Map）

```c
int a[] = {100, 5, 100, 9};
int n = 4;
sort_ints(a, n);
n = unique_sorted_ints(a, n);
int id = find_sorted_ints(a, n, 100);
```

[返回目录](#目录)

#### 整数 Map (ref_map_int)

[头文件源码](exam.h#L3331) · 搜索标记：`GROUP:map_int`

键类型：`int`；结构体：`IntMap`。

支持该整数类型的完整取值范围，包括合法的极值。

**函数接口**

```c
int int_map_find(const IntMap *m, int key);
int int_map_get_or_add(IntMap *m, int key);
```

**调用示例**

```c
static IntMap m = {0};
int id = int_map_get_or_add(&m, 123);
int same = int_map_find(&m, 123);
int key = m.keys[id];
int size = m.size;
```

[返回目录](#目录) · [返回本类](#映射与数据结构-cat_map)

#### 长整数 Map (ref_map_ll)

[头文件源码](exam.h#L3366) · 搜索标记：`GROUP:map_ll`

键类型：`long long`；结构体：`LLMap`。

支持该整数类型的完整取值范围，包括合法的极值。

**函数接口**

```c
int ll_map_find(const LLMap *m, long long key);
int ll_map_get_or_add(LLMap *m, long long key);
```

**调用示例**

```c
static LLMap m = {0};
int id = ll_map_get_or_add(&m, 1234567890123LL);
int same = ll_map_find(&m, 1234567890123LL);
long long key = m.keys[id];
int size = m.size;
```

[返回目录](#目录) · [返回本类](#映射与数据结构-cat_map)

#### 无符号整数 Map (ref_map_uint)

[头文件源码](exam.h#L3401) · 搜索标记：`GROUP:map_uint`

键类型：`unsigned int`；结构体：`UIntMap`。

支持该整数类型的完整取值范围，包括合法的极值。

**函数接口**

```c
int uint_map_find(const UIntMap *m, unsigned int key);
int uint_map_get_or_add(UIntMap *m, unsigned int key);
```

**调用示例**

```c
static UIntMap m = {0};
int id = uint_map_get_or_add(&m, 123u);
int same = uint_map_find(&m, 123u);
unsigned int key = m.keys[id];
int size = m.size;
```

[返回目录](#目录) · [返回本类](#映射与数据结构-cat_map)

#### 无符号长整数 Map (ref_map_ull)

[头文件源码](exam.h#L3436) · 搜索标记：`GROUP:map_ull`

键类型：`unsigned long long`；结构体：`ULLMap`。

支持该整数类型的完整取值范围，包括合法的极值。

**函数接口**

```c
int ull_map_find(const ULLMap *m, unsigned long long key);
int ull_map_get_or_add(ULLMap *m, unsigned long long key);
```

**调用示例**

```c
static ULLMap m = {0};
int id = ull_map_get_or_add(&m, 1234567890123ULL);
int same = ull_map_find(&m, 1234567890123ULL);
unsigned long long key = m.keys[id];
int size = m.size;
```

[返回目录](#目录) · [返回本类](#映射与数据结构-cat_map)

#### 浮点 Map (ref_map_double)

[头文件源码](exam.h#L3471) · 搜索标记：`GROUP:map_double`

键类型：`double`；结构体：`DoubleMap`。

仅接受有限值，正负零视为同一键；精确比较，不做近似匹配。NaN、无穷值终止。若需要按精度归类，先量化再映射。

**函数接口**

```c
int double_map_find(const DoubleMap *m, double key);
int double_map_get_or_add(DoubleMap *m, double key);
```

**调用示例**

```c
static DoubleMap m = {0};
int id = double_map_get_or_add(&m, 1.25);
int same = double_map_find(&m, 1.25);
double key = m.keys[id];
int size = m.size;
```

[返回目录](#目录) · [返回本类](#映射与数据结构-cat_map)

#### 字符 Map (ref_map_char)

[头文件源码](exam.h#L3511) · 搜索标记：`GROUP:map_char`

键类型：`char`；结构体：`CharMap`。

支持全部 unsigned char 字节值对应的 char 键（包含 NUL），通过 unsigned char 直接索引。容量固定为 UCHAR_MAX+1（通常 256）。

**函数接口**

```c
int char_map_find(const CharMap *m, char key);
int char_map_get_or_add(CharMap *m, char key);
```

**调用示例**

```c
static CharMap m = {0};
int id = char_map_get_or_add(&m, 'a');
int same = char_map_find(&m, 'a');
char key = m.keys[id];
int size = m.size;
```

[返回目录](#目录) · [返回本类](#映射与数据结构-cat_map)

#### 字符串 Map (ref_map_string)

[头文件源码](exam.h#L3534) · 搜索标记：`GROUP:map_string`

键类型：`const char *`；结构体：`StringMap`。

复制字符串内容而非保存外部指针。`STRING_MAP_WIDTH` 默认 100 字节（含 NUL），键最长 99 字节；超长键终止。可以重复使用同一个输入缓冲区。按字节区分大小写。

**函数接口**

```c
int string_map_find(const StringMap *m, const char *key);
int string_map_get_or_add(StringMap *m, const char *key);
```

**调用示例**

```c
static StringMap m = {0};
int id = string_map_get_or_add(&m, "hello");
int same = string_map_find(&m, "hello");
const char *key = m.keys[id];
int size = m.size;
```

[返回目录](#目录) · [返回本类](#映射与数据结构-cat_map)


---

资料来源：原 C Exam Handbook 的功能组、参考说明、源码及 C99 语言速查；静态交付快照，可直接在本地修改。未引入自动组装程序。
