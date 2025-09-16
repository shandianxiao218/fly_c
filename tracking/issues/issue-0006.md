Title: 统一错误码定义与头文件
Status: Done
Owner: codex
Labels: core,utils
Priority: P1
DependsOn: issue-0005

## Summary
- 设计统一的错误码枚举，覆盖通用成功/失败、参数非法、数据不存在、迭代未收敛等场景
- 新增公共头文件暴露错误码接口，同时提供错误描述转换工具函数
- 梳理现有模块返回值，先更新utils_math与utils_time采用统一错误码

## Context
- 当前各模块返回0/-1等魔法值，影响调试与日志判定
- 需要在M1阶段完成基础设施统一，便于后续核心模块复用

## Acceptance Criteria
- `include/`新增错误码头文件，Doxygen中文注释完整，提供`typedef enum`与字符串转换函数
- utils_math、utils_time返回值替换为错误码常量，原有逻辑保持
- CuTest新增针对错误码映射的单元测试，回归全部测试用例

## Validation
- gcc -std=c11 -Wall -Wextra -Werror -pedantic -Iinclude src/*.c -o build/flyc
- gcc -std=c11 -Wall -Wextra -Werror -pedantic -Iinclude -I Cutest tests/*_test.c src/log.c src/utils_config.c src/utils_time.c src/utils_math.c Cutest/CuTest.c -o build/tests && build/tests
- clang-format -i src/*.c include/*.h tests/*_test.c

## Notes
- 2025-09-16: 完成错误码头文件与模块改造，命令: gcc -std=c11 -Wall -Wextra -Werror -pedantic -Iinclude src/*.c -o build/flyc；gcc -std=c11 -Wall -Wextra -Werror -pedantic -Iinclude -I Cutest tests/*_test.c src/log.c src/utils_config.c src/utils_time.c src/utils_math.c src/utils_error.c Cutest/CuTest.c -o build/tests && build/tests。
- 完成后需在开发计划文档中引用统一错误码方案
