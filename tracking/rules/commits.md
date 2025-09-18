# 提交规则（Testing Gate）

- 每次提交（commit）必须在本地通过完整编译与全部单元测试（CuTest）。
  - 构建命令：`gcc -std=c11 -Wall -Wextra -Werror -pedantic -Iinclude src/*.c -o build/flyc`
  - 测试命令：`gcc -std=c11 -Wall -Wextra -Werror -pedantic -Iinclude -I Cutest tests/*_test.c src/*.c Cutest/CuTest.c -o build/tests && build/tests`
- 禁止提交会导致构建失败或测试不通过的变更（包括临时占位代码）。
- 原则：小步提交、原子性变更；每次提交后仓库应处于可构建、可测试、测试全绿的状态。
- 若新增功能或修复缺陷，必须同步补充/更新对应测试用例，并确保通过。

