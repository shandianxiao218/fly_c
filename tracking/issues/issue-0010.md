Title: 修正RINEX星历定宽解析
Status: Done
Owner: codex
Labels: bug,nav
Priority: P1
DependsOn: issue-0009

## Summary
- 更新 nav 模块解析逻辑，按 RINEX 定宽19字符字段读取数值
- 调整测试样例，使其覆盖定宽格式与字段截断场景
- 确认容量溢出、格式错误等路径仍返回准确错误码

## Context
- 目前解析使用 strtod 顺序扫描，对定宽字段处理不严谨
- 用户指出RINEX数据为等宽格式，需要逐字段截取

## Acceptance Criteria
- nav_parse_line_values 采用定宽切片转换，并正确跳过前导空格
- 单元测试覆盖成功解析、字段截断、容量溢出、格式错误
- 构建与测试通过，无额外警告

## Validation
- clang-format -i src/nav.c tests/nav_test.c
- gcc -std=c11 -Wall -Wextra -Werror -pedantic -Iinclude src/*.c -o build/flyc
- gcc -std=c11 -Wall -Wextra -Werror -pedantic -Iinclude -I Cutest tests/*_test.c src/log.c src/nav.c src/track.c src/utils_config.c src/utils_time.c src/utils_math.c src/utils_error.c Cutest/CuTest.c -o build/tests && build/tests
