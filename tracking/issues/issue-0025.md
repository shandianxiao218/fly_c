Title: 统一轨迹 CSV 时间字段规范（UTC 文本 vs 数值秒）
Status: New
Owner: codex
Labels: track,format,io
Priority: P2
DependsOn: 

## Summary
- 现实现与样例采用 `time_s` 数值秒（`src/track.c` 校验头为 `time_s,...`）。
- 需求与 `data/README.md` 描述为 UTC 文本（`time (UTC, YYYY-MM-DD HH:MM:SS)`）。
- 需统一规范，避免数据/实现/文档不一致，减少集成歧义与转换负担。

## Context
- requirement.md 与 data/README.md 指向 UTC 文本时间；tests/fixtures 与解析器实现采用数值秒。

## Acceptance Criteria
- 明确并记录选用的一种时间字段规范（建议：UTC 文本）。
- 更新解析器与样例数据、测试；或在文档中明确仅支持 `time_s` 并给出转换指引。
- `tools/` 增加轻量校验/转换脚本或在现有校验中覆盖该规范。

## Validation
- 构建与全部单测通过（CuTest）。
- `tests/track_test.c` 覆盖新/旧格式的期望行为（至少覆盖被选规范）。

