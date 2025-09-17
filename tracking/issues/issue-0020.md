Title: 轨迹姿态字段支持
Status: Done
Owner: codex
Labels: core,tracking
Priority: P1
DependsOn: issue-0019

## Summary
- 在轨迹 CSV 解析中加入 pitch/roll/yaw 字段读取与校验，确保时间戳单调
- 扩展 track_point_t 存储姿态信息，并提供插值接口 track_sequence_sample
- 更新样例数据与单元测试，覆盖姿态读取与插值场景

## Context
- requirement.md 轨迹记录要求包含 pitch/roll/yaw（第 23 行）
- 现有实现此前仅处理经纬高与速度分量

## Acceptance Criteria
- track_point_t 包含姿态字段，CSV 加载正确写入
- 提供 1 Hz 线性插值能力，输出姿态与速度
- tests/track_test.c 覆盖姿态解析与插值

## Validation
- 2025-09-17: clang-format -i include/track.h src/track.c tests/track_test.c
- 2025-09-17: gcc -std=c11 -Wall -Wextra -Werror -pedantic -Iinclude src/*.c -o build/flyc
- 2025-09-17: gcc -std=c11 -Wall -Wextra -Werror -pedantic -Iinclude -I Cutest tests/*_test.c src/log.c src/nav.c src/track.c src/visibility.c src/utils_config.c src/utils_time.c src/utils_math.c src/utils_error.c Cutest/CuTest.c -o build/tests && build/tests
