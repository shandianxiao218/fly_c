Title: 可见性评估返回码修正
Status: Done
Owner: codex
Labels: core,visibility
Priority: P1
DependsOn: issue-0015

## Summary
- 调整 visibility_eval 在成功完成计算时返回 UTILS_ERROR_OK
- 同步更新接口文档说明和单元测试断言
- 复核输出计数与可见性标记行为保持一致

## Context
- 当前可见性算法已完成仰角计算，但返回值仍为未实现错误码
- 上游调用需要根据返回值判断是否成功生成可见性列表

## Acceptance Criteria
- visibility_eval 在无错误情况下返回 UTILS_ERROR_OK
- tests/visibility_test.c 中相关断言更新，覆盖成功路径与结果内容
- 代码注释与头文件文档同步

## Validation
- clang-format -i src/visibility.c include/visibility.h tests/visibility_test.c
- gcc -std=c11 -Wall -Wextra -Werror -pedantic -Iinclude src/*.c -o build/flyc
- gcc -std=c11 -Wall -Wextra -Werror -pedantic -Iinclude -I Cutest tests/*_test.c src/log.c src/nav.c src/track.c src/visibility.c src/utils_config.c src/utils_time.c src/utils_math.c src/utils_error.c Cutest/CuTest.c -o build/tests && build/tests
- 2025-09-17: 按照清单执行 clang-format、构建与测试命令，全部通过
