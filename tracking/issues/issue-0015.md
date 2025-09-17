Title: 可见性算法仰角计算实现
Status: Done
Owner: codex
Labels: core,visibility
Priority: P1
DependsOn: issue-0014

## Summary
- 将 visibility 模块中仰角占位替换为基于轨迹和卫星状态的真实计算
- 引入 ENU 转换，计算仰角并根据阈值判定可见性
- 完善测试，覆盖高仰角、低仰角与遮挡场景

## Context
- 当前可见性仅返回未实现，需要具备基本功能以支撑后续逻辑
- 依赖 utils_math 数学库，可扩展 ENU 转换辅助函数

## Acceptance Criteria
- visibility_eval 调用新的仰角计算（轨迹点转ECEF、卫星状态转ENU）
- 新增/修改测试覆盖仰角 > 阈值返回可见，仰角 < 阈值返回不可见
- 构建测试通过，代码格式符合规范

## Validation
- clang-format -i src/visibility.c tests/visibility_test.c
- gcc -std=c11 -Wall -Wextra -Werror -pedantic -Iinclude src/*.c -o build/flyc
- gcc -std=c11 -Wall -Wextra -Werror -pedantic -Iinclude -I Cutest tests/*_test.c src/log.c src/nav.c src/track.c src/visibility.c src/utils_config.c src/utils_time.c src/utils_math.c src/utils_error.c Cutest/CuTest.c -o build/tests && build/tests
