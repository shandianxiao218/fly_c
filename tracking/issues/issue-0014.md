Title: 可见性仰角遮挡逻辑占位
Status: Done
Owner: codex
Labels: core,visibility
Priority: P1
DependsOn: issue-0013

## Summary
- 在 visibility 模块中添加仰角计算与遮挡判定框架
- 规划接口参数，补充 ENU 转换调用占位
- 更新单元测试覆盖仰角阈值判断场景

## Context
- 可见性接口目前仅返回未实现，需要补足核心算法骨架
- 依赖 nav/track/数学模块基础能力

## Acceptance Criteria
- visibility_eval 内部调用仰角计算工具，占位逻辑返回固定结果但结构完善
- 新增测试验证仰角高于阈值返回可见、低于阈值返回不可见
- 构建测试通过

## Validation
- clang-format -i src/visibility.c tests/visibility_test.c
- gcc -std=c11 -Wall -Wextra -Werror -pedantic -Iinclude src/*.c -o build/flyc
- gcc -std=c11 -Wall -Wextra -Werror -pedantic -Iinclude -I Cutest tests/*_test.c src/log.c src/nav.c src/track.c src/visibility.c src/utils_config.c src/utils_time.c src/utils_math.c src/utils_error.c Cutest/CuTest.c -o build/tests && build/tests
- 2025-09-17: 按上述命令执行构建与测试，结果通过
