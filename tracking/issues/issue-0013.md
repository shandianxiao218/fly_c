Title: 可见性评估接口占位设计
Status: Done
Owner: codex
Labels: core,visibility
Priority: P1
DependsOn: issue-0012

## Summary
- 设计 visibility 模块接口，定义输入轨迹点、卫星状态集合与输出可见卫星列表
- 实现占位逻辑返回未实现错误码，并进行参数校验
- 编写基础测试确保接口行为符合预期

## Context
- nav/track 已具备解析骨架，需要继续向可见性计算推进
- 输出结构需兼顾后续算法扩展示例

## Acceptance Criteria
- 新增 `include/visibility.h` 与 `src/visibility.c` 定义结构体与占位函数
- `tests/visibility_test.c` 验证空指针、空集合与占位返回
- 编译测试通过

## Validation
- clang-format -i src/visibility.c include/visibility.h tests/visibility_test.c
- gcc -std=c11 -Wall -Wextra -Werror -pedantic -Iinclude src/*.c -o build/flyc
- gcc -std=c11 -Wall -Wextra -Werror -pedantic -Iinclude -I Cutest tests/*_test.c src/log.c src/nav.c src/track.c src/visibility.c src/utils_config.c src/utils_time.c src/utils_math.c src/utils_error.c Cutest/CuTest.c -o build/tests && build/tests
