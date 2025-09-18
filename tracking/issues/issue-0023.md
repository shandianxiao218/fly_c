Title: 可视化数据导出
Status: Done
Owner: codex
Labels: visualization,report
Priority: P2
DependsOn: issue-0019

## Summary
- 实现可视化数据导出：time,sat,visible,az_deg,el_deg,rx_p_dbm,quality,nav_sp3_err_m
- 添加可视化占位接口：时间线与 3D 场景渲染 API（占位）
- 增强可验证性：提供 CSV 校验 API 与 CLI 工具

## Context
- requirement.md 第 5 节要求导出字段并支持可视化展示
- 初始实现缺少导出与可视化接口及验证工具

## Acceptance Criteria
- 提供导出模块 viz_export_csv 生成指定字段 CSV
- 提供可视化占位 API：viz_render_timelines / viz_render_3d_scene
- 提供工具/脚本验证 CSV 字段与格式

## Validation
- clang-format -i src/viz.c include/viz.h tests/viz_test.c
- make format && make tests → OK (46 tests)
- make tools && build/validate_viz_csv build/test_viz_validate.csv → OK

## Result
- 完成 CSV 导出 `viz_export_csv`，新增验证 API `viz_csv_validate_file` 与 CLI 工具 `build/validate_viz_csv`；
- 新增占位渲染接口：`viz_render_timelines`、`viz_render_3d_scene`，参数校验完善；
- 单元测试覆盖导出、验证、占位接口，当前 46 个用例全部通过。

