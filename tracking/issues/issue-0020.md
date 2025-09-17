Title: 轨迹姿态字段支持
Status: New
Owner: codex
Labels: core,tracking
Priority: P1
DependsOn: issue-0019

## Summary
- 在轨迹 CSV 解析中加入 pitch/roll/yaw 字段读取与校验
- 扩展 track_point_t 存储姿态信息，提供 1 Hz 位姿插值能力
- 更新相关测试覆盖姿态数据

## Context
- requirement.md 轨迹记录要求包含 pitch/roll/yaw（23 行）
- 当前实现仅处理经纬高与速度，输出缺少姿态

## Acceptance Criteria
- track_point_t 包含姿态字段，解析 CSV 时正确赋值
- 提供姿态插值/访问接口，保证 1 Hz 数据完整
- tests/track_test.c 等新增姿态用例

## Validation
- clang-format -i src/track.c include/track.h tests/track_test.c
- gcc -std=c11 -Wall -Wextra -Werror -pedantic -Iinclude src/*.c -o build/flyc
- gcc -std=c11 -Wall -Wextra -Werror -pedantic -Iinclude -I Cutest tests/*_test.c src/*.c Cutest/CuTest.c -o build/tests && build/tests
