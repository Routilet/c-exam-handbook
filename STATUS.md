# 第一阶段：样板

本分支仅覆盖初始模板、IO 扩展、代表性数组操作与两个算法框架；不代表全量迁移。其余原版条目待逐项审查。

初始模板：读取 int/long long/double、三类数组、单词、非空白字符；三类数组输出。
可选：EOF 读数、整行和本行剩余、原始字符与跳过行、标量输出。
数组：填充/复制、求和/极值、排序、查找、前缀和；后续补齐其他条目。
框架：全排列 DFS、二维地图 BFS（典型实现，需根据题意修改）。

开发构建：安装 requirements.txt 中依赖和 Noto Sans CJK、DejaVu Sans Mono；运行
`python build.py`、`python test.py`。预览输出 dist/handbook-preview.pdf，不发布正式版。

初始模板第三轮：数值输入直接使用 scanf，检查返回值；不再严格验证完整数值 token 或溢出。调用者须保证格式和类型范围。单词与行读取保留容量保护；输出使用普通 printf/fputs。保留一个行状态变量，仅为兼容 read_line。
