Title: 轨迹CSV加载骨架实现
Status: Done
Owner: codex
Labels: track
Priority: P1
DependsOn: issue-0008

## Summary
- 在 track 模块中实现 `track_sequence_load_csv` 基础读取流程，支持定长缓存
- 解析时间戳以及经纬高、速度字段，沿用统一错误码
- 更新测试用例，覆盖成功读取、容量不足、格式异常与缺失文件

## Context
- nav 模块已具备基础能力，轨迹模块仍返回占位错误码
- 需要形成最小可用数据流以供后续可见性计算阶段使用

## Acceptance Criteria
- 支持读取 UTF-8 CSV 文件，首行为表头，后续列为 time_s, lat_deg, lon_deg, h_m, vn_mps, ve_mps, vu_mps
- 成功解析后 `sequence->count` 与缓存内容正确；容量不足返回 `UTILS_ERROR_OUT_OF_RANGE`
- 异常场景（列数不足、非法数值、文件缺失）返回对应错误码

## Validation
- clang-format -i src/track.c tests/track_test.c
- gcc -std=c11 -Wall -Wextra -Werror -pedantic -Iinclude src/*.c -o build/flyc
- gcc -std=c11 -Wall -Wextra -Werror -pedantic -Iinclude -I Cutest tests/*_test.c src/log.c src/nav.c src/track.c src/utils_config.c src/utils_time.c src/utils_math.c src/utils_error.c Cutest/CuTest.c -o build/tests && build/tests
