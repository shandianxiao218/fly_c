Title: 实现RINEX星历解析骨架
Status: Done
Owner: codex
Labels: core,nav
Priority: P1
DependsOn: issue-0008

## Summary
- 在 nav 模块中实现 `nav_load_broadcast_ephemeris` 对 RINEX 文件的基本解析流程
- 解析导航头部时间信息与单星历记录的关键参数（PRN、Toe、sqrtA、e、i0）
- 更新 nav 测试，覆盖成功加载与异常路径

## Context
- 当前 nav 接口仅返回占位错误码，需要具备最小可用能力以供后续传播逻辑使用
- 数据目录暂无样例，需构造简化 RINEX 片段

## Acceptance Criteria
- 支持读取 UTF-8 文本 RINEX 广播文件，跳过头部，至少解析 GPS/北斗记录中的 PRN、Toe、sqrtA、e、i0 字段
- store.count 正确反映写入条目，容量不足时返回 UTILS_ERROR_OUT_OF_RANGE
- 单元测试涵盖：成功解析、容量不足、格式错误、文件缺失

## Validation
- clang-format -i src/nav.c include/nav.h tests/nav_test.c
- gcc -std=c11 -Wall -Wextra -Werror -pedantic -Iinclude src/*.c -o build/flyc
- gcc -std=c11 -Wall -Wextra -Werror -pedantic -Iinclude -I Cutest tests/*_test.c src/*.c Cutest/CuTest.c -o build/tests && build/tests

## Notes
- 2025-09-16: 实现nav_load_broadcast_ephemeris解析RINEX记录并补充测试，命令: gcc -std=c11 -Wall -Wextra -Werror -pedantic -Iinclude src/*.c -o build/flyc；gcc -std=c11 -Wall -Wextra -Werror -pedantic -Iinclude -I Cutest tests/*_test.c src/log.c src/nav.c src/track.c src/utils_config.c src/utils_time.c src/utils_math.c src/utils_error.c Cutest/CuTest.c -o build/tests && build/tests。
- 如需样例数据，可将精简 RINEX 文件置于 tests/fixtures/
