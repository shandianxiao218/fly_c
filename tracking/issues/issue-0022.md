Title: 导航传播与 SP3 精度校核
Status: New
Owner: codex
Labels: core,nav
Priority: P1
DependsOn: issue-0019

## Summary
- 扩展 nav_load_broadcast_ephemeris 存储完整参数，区分 GEO/非 GEO 模式
- 实现 nav_propagate_satellite，支持系统时间转换（UTC → GPST/BDT）并计算 ECEF 位置/速度
- 解析 SP3，执行 NAV-SP3 误差评估，目标 <5 m

## Context
- requirement.md 1.(1)-(3) 规定广播星历传播与 SP3 校核；13 行说明 SP3 时间为 GPST
- 当前 nav 模块返回 NOT_IMPLEMENTED，缺乏 SP3 支持

## Acceptance Criteria
- nav_propagate_satellite 根据星历输出位置/速度，含 GEO 处理
- sp3_load_file + nav_compare_with_sp3 提供误差统计，并生成报告
- 测试覆盖传播正确性与误差阈值断言（含 SP3 数据）

## Validation
- clang-format -i src/nav.c include/nav.h src/sp3.c include/sp3.h tests/nav_test.c tests/sp3_test.c
- gcc -std=c11 -Wall -Wextra -Werror -pedantic -Iinclude src/*.c -o build/flyc
- gcc -std=c11 -Wall -Wextra -Werror -pedantic -Iinclude -I Cutest tests/*_test.c src/*.c Cutest/CuTest.c -o build/tests && build/tests
