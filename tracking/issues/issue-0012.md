Title: 导航传播接口占位设计
Status: Done
Owner: codex
Labels: core,nav
Priority: P1
DependsOn: issue-0010

## Summary
- 设计导航传播接口 `nav_propagate_satellite`，定义输入状态与输出位置/速度
- 实现占位逻辑返回未实现错误码，为后续算法铺路
- 补充测试覆盖空指针、未找到星历、未实现占位

## Context
- 星历解析已完成，但缺少传播接口阻塞后续可见性算法
- 需要统一错误码并约定接口结构

## Acceptance Criteria
- `include/nav.h` 新增传播相关结构体与接口声明
- `src/nav.c` 提供占位实现，返回 `UTILS_ERROR_NOT_IMPLEMENTED`
- `tests/nav_test.c` 增加传播占位测试

## Validation
- clang-format -i src/nav.c include/nav.h tests/nav_test.c
- gcc -std=c11 -Wall -Wextra -Werror -pedantic -Iinclude src/*.c -o build/flyc
- gcc -std=c11 -Wall -Wextra -Werror -pedantic -Iinclude -I Cutest tests/*_test.c src/log.c src/nav.c src/track.c src/utils_config.c src/utils_time.c src/utils_math.c src/utils_error.c Cutest/CuTest.c -o build/tests && build/tests
