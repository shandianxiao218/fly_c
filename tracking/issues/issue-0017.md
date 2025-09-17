Title: 可见性仰角阈值配置化
Status: Done
Owner: codex
Labels: core,visibility
Priority: P1
DependsOn: issue-0016

## Summary
- 在 visibility_input_t 中新增仰角阈值配置字段
- 让 visibility_eval 使用传入阈值控制可见性判定
- 为不同阈值场景补充测试覆盖

## Context
- 目前算法使用固定 5° 阈值，不利于不同任务调参
- 上层业务需要根据环境与设备需求调整阈值

## Acceptance Criteria
- visibility_input_t 暴露仰角阈值字段，支持自定义角度
- visibility_eval 支持在阈值缺省时回退到默认值，并对非法输入报错
- tests/visibility_test.c 增加/更新用例，验证自定义阈值行为

## Validation
- clang-format -i src/visibility.c include/visibility.h tests/visibility_test.c
- gcc -std=c11 -Wall -Wextra -Werror -pedantic -Iinclude src/*.c -o build/flyc
- gcc -std=c11 -Wall -Wextra -Werror -pedantic -Iinclude -I Cutest tests/*_test.c src/log.c src/nav.c src/track.c src/visibility.c src/utils_config.c src/utils_time.c src/utils_math.c src/utils_error.c Cutest/CuTest.c -o build/tests && build/tests
- 2025-09-17: 按清单执行 clang-format、构建与测试命令，全部通过
