# LeetCode

C / C++ 算法练习，保留题号与原文件名。当前回归检查覆盖第 14 题“最长公共前缀”、第 76 题“最小覆盖子串”、第 501 题“二叉搜索树的众数”、第 589 题“N 叉树的前序遍历”、第 1021 题“删除最外层的括号”和第 1108 题“IP 地址无效化”。

## 构建与测试

需要 C99、C++11 编译器及 CMake 3.20+，不需要第三方库。

```sh
git clone https://github.com/weeweetan/LeetCode.git
cd LeetCode
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

保留原来的 `LeetCode` C 演示目标，并补齐其 `removeDuplicates` 链接依赖。[026-removeDuplicates.c](026-removeDuplicates.c) 的独立 main 在定义 `LEETCODE_NO_DEMO` 时不参与编译，单独编译该文件仍保留原演示。

## 第 14 题：最长公共前缀

[014-longestCommonPrefix.c](014-longestCommonPrefix.c) 返回需要调用者 `free` 的新字符串。原实现按首个字符串长度分配，没有为结尾零字节留空间；所有字符串相同时会越界写入，空字符串也会写入零字节分配。现在先计算实际公共前缀长度，再分配 `长度 + 1` 字节；零个字符串返回新分配的空字符串，内存分配失败时返回 `NULL`。

## 第 76 题：最小覆盖子串

[076-minWindow.cpp](076-minWindow.cpp) 保留 `Solution::minWindow(string s, string t)` 接口和滑动窗口实现，按 `std::string` 的字节比较：

- 窗口必须包含目标的全部字节及其重复次数。
- 无解或任一输入为空时返回空字符串；目标比来源长时直接返回空字符串。
- 多个最短窗口等长时返回最先出现的一个。

例如 `ADOBECODEBANC / ABC` 返回 `BANC`，`abc / z` 返回空字符串，`abc / 空目标` 也返回空字符串。旧实现无解时错误地返回整个来源串；空目标时收缩条件始终成立，会越界读取。修复统一了无解标记，提前处理空目标，并使用与字符串长度匹配的索引和计数类型。

## 第 589 题：N 叉树的前序遍历

[589-preorder.cpp](589-preorder.cpp) 保留递归接口 `Solution::preorder(Node*)` 和栈实现 `preorderTraversal1(Node*)`。两者先访问当前节点，再按 `children` 中从左到右的顺序访问子树；空树返回空数组。

递归版本原来仅在空树路径返回数组，非空树遍历结束后没有返回值，会触发未定义行为，启用 UBSan 时直接报错。现在返回已收集的结果。例如根节点 `1` 的子节点为 `3, 2, 4`，而 `3` 的子节点为 `5, 6`，结果为 `1, 3, 5, 6, 2, 4`。遍历不修改节点连接，同一个 `Solution` 可以反复遍历不同树。

## 第 501 题：二叉搜索树的众数

[501-findMode.cpp](501-findMode.cpp) 使用中序遍历统计有序节点值的连续频次。`Solution` 现在在每次调用前清空上一次的结果并重置计数状态；首次访问节点也不会读取未初始化的基准值。这样空树、单节点、多众数以及复用同一个 `Solution` 的调用都能得到独立结果。

## 第 1021 题“删除最外层的括号”

[1021-removeOuterParentheses.c](1021-removeOuterParentheses.c) 接收有效的括号字符串，删除每个独立括号组最外层的一对括号。返回值是以零字节结尾的新字符串，调用者需用 `free` 释放。输入为空或结果为空时返回可释放的空字符串，分配失败时返回 `NULL`。

## 第 1108 题：IP 地址无效化

[1108-defangIPaddr.c](1108-defangIPaddr.c) 把地址中的每个 `.` 替换为 `[.]`，返回以零字节结尾的新字符串，调用者需用 `free` 释放，分配失败时返回 `NULL`；输入字符串本身不被修改。

原实现固定按 `strlen + 6` 分配，只够三个 `.` 带来的 6 个额外字节，没有为结尾零字节留空间，任何含三个点的地址都会在末尾 `strcpy` 时越界写入 1 字节（ASan 报堆缓冲区溢出）。现在先统计 `.` 的个数，按 `长度 + 2 × 点数 + 1` 精确分配，并统一用 `string.h` 声明。输入不含点或为空时原样复制。

## 覆盖范围

共 22 组 CTest，断言在 Release 下也生效：

- [最长公共前缀](tests/test_longest_common_prefix.c) 的 4 组检查：部分匹配、无共同前缀、全部相同、单字符串，以及空字符串和零字符串输入。
- [最小覆盖子串](tests/test_min_window.cpp) 的 6 组检查：常规示例、空输入与无解、重复字符、NUL / 高位字节、14,560 对短字符串穷举、20 万字节长输入。穷举使用独立的子串枚举算法作参照。
- [N 叉树前序遍历](tests/test_nary_preorder.cpp) 的 4 组检查：分支示例、空树/叶子/重复值/空子节点、512 层单链和 2,048 个子节点的宽树、同一对象多次遍历和先前结果的独立性。递归与栈实现均与预期顺序比较，测试以 `-Werror` 构建，缺失返回值会在编译时被拦截。
- [二叉搜索树的众数](tests/test_find_mode.cpp) 的 3 组检查：重复值众数、空树/单节点/多众数，以及同一 `Solution` 连续处理不同树时的状态独立性。
- 原 C 驱动的一组基本运行检查。
- [删除最外层的括号](tests/test_remove_outer_parentheses.c) 的一组检查，覆盖拼接、嵌套、空结果和空输入。
- [IP 地址无效化](tests/test_defang_ipaddr.c) 的 3 组检查：常规示例、四段全边界值、空字符串 / 无点 / 连续点等字面量输入，并确认原输入未被修改。

```sh
cmake -S . -B build-asan -DCMAKE_BUILD_TYPE=Debug -DENABLE_SANITIZERS=ON
cmake --build build-asan --parallel
ASAN_OPTIONS=detect_leaks=0 UBSAN_OPTIONS=halt_on_error=1 \
  ctest --test-dir build-asan --output-on-failure
```

CI 在 Linux / macOS 上运行 Clang ASan、UBSan，Linux 额外启用泄漏检查。原 C 驱动的基本检查不代表所有历史 C 题解均正确；新增题解回归时应使用独立目标，避免不同题目的 `Solution` 或 main 相互冲突。
