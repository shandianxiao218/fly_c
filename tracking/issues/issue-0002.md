Title: 系统脚手架与基础工具搭建
Status: Done
Owner: codex
Labels: setup
Priority: P1
DependsOn: issue-0001

## Summary
- 创建 src/ 与 include/ 目录结构及初始 CMake/构建脚本
- 引入基础日志模块与通用工具函数骨架
- 配置 CuTest 测试入口与占位测试用例

## Context
- 需要为后续导航解析与可视化功能提供可编译的骨架
- 需满足 UTF-8、中文注释且符合 doxygen 的注释规范

## Acceptance Criteria
- 成功构建基础可执行程序（占位功能）与测试二进制
- 日志模块支持多级别输出并默认打印详细信息
- 提供 clang-format 配置并应用到初始化文件

## Validation
- mkdir -p build && gcc -std=c11 -Wall -Wextra -Werror -pedantic -Iinclude src/*.c -o build/flyc
- gcc -std=c11 -Wall -Wextra -Werror -pedantic -Iinclude -I Cutest tests/*_test.c src/log.c Cutest/CuTest.c -o build/tests && build/tests
- clang-format -i src/*.c include/*.h tests/*_test.c

## Notes
- 2025-09-16: 完成脚手架搭建，测试和格式化命令通过。
