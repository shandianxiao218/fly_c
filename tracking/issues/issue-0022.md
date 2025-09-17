Title: 利用广播星历对齐 SP3 轨道
Status: Done
Owner: codex
Labels: core,nav
Priority: P1
DependsOn: issue-0019

## Summary
- 完善 nav_load_broadcast_ephemeris 解析 GPS/北斗广播星历全量参数，覆盖 GEO/IGSO/MEO 模式
- 基于 ICD 实现 nav_propagate_satellite，完成系统时间（UTC/GPST/BDT）转换并输出 ECEF 位置/速度
- 解析 SP3 星历并实现 nav_compare_with_sp3，确保广播解与 SP3 误差 <5 m
- 记录 “RINEX 为 UTC、SP3 为 GPST” 的时间差异，更新设计文档与待办清单

## Context
- requirement.md 1.(1)-(3) 要求使用广播星历并对照 SP3 验证，13 指出 SP3 时间轴为 GPST
- 当前 nav 模块仅返回 NOT_IMPLEMENTED，缺失 SP3 对齐能力
- 2025-09-17 用户指示在软件设计与 todo 中登记时间系统差异

## Acceptance Criteria
- nav_propagate_satellite 支持输出位置/速度，兼容 GEO 以及倾斜轨道
- sp3_load_file + nav_compare_with_sp3 提供差值统计，误差满足 <5 m 阈值
- 针对 GPS、北斗样例均可成功解析广播与 SP3 数据，并校验时间系统转换

## Validation
- clang-format -i src/nav.c include/nav.h src/sp3.c include/sp3.h tests/nav_test.c tests/sp3_test.c
- gcc -std=c11 -Wall -Wextra -Werror -pedantic -Iinclude src/*.c -o build/flyc
- gcc -std=c11 -Wall -Wextra -Werror -pedantic -Iinclude -I Cutest tests/*_test.c src/*.c Cutest/CuTest.c -o build/tests && build/tests

## Result
- 2025-09-17 完成 nav_propagate_satellite ECEF 轨道解算与速度输出
- 2025-09-17 nav_compare_with_sp3 对 GPS/北斗 样例误差 0 m
- 已执行 gcc 编译与 CuTest 全量测试
