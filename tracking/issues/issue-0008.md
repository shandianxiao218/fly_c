Title: 导航与轨迹模块错误码接入
Status: Done
Owner: codex
Labels: core
Priority: P1
DependsOn: issue-0006

## Summary
- 在即将实现的导航(nav)与轨迹(track)模块中定义公共接口，统一返回 `utils_error_t`
- 建立核心数据结构头文件，明确输入输出与错误处理策略
- 规划最小可行的单元测试骨架，确保错误分支可验证

## Context
- 工具层已完成错误码框架，需要在业务层落地
- 文档已描述推广计划，本任务为M2阶段首个实现步骤

## Acceptance Criteria
- 新增 `include/nav.h`、`include/track.h` 以及对应 `src/nav.c`、`src/track.c` 占位实现，函数返回 `utils_error_t`
- 为导航星历加载、轨迹读写接口设计输入/输出结构并提供参数校验，错误路径覆盖核心异常
- 新增 `tests/nav_test.c`、`tests/track_test.c` 骨架，至少验证空指针/非法参数返回

## Validation
- clang-format -i src/*.c include/*.h tests/*_test.c
- gcc -std=c11 -Wall -Wextra -Werror -pedantic -Iinclude src/*.c -o build/flyc
- gcc -std=c11 -Wall -Wextra -Werror -pedantic -Iinclude -I Cutest tests/*_test.c src/*.c Cutest/CuTest.c -o build/tests && build/tests

## Notes
- 2025-09-16: 完成nav/track骨架与错误码接入，占位实现返回UTLIS_ERROR_NOT_FOUND，命令: gcc -std=c11 -Wall -Wextra -Werror -pedantic -Iinclude src/*.c -o build/flyc；gcc -std=c11 -Wall -Wextra -Werror -pedantic -Iinclude -I Cutest tests/*_test.c src/log.c src/nav.c src/track.c src/utils_config.c src/utils_time.c src/utils_math.c src/utils_error.c Cutest/CuTest.c -o build/tests && build/tests。
- 后续将逐步填充实际星历解析与轨迹存取逻辑
