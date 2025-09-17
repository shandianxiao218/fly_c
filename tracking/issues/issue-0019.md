Title: 需求对齐梳理
Status: In Progress
Owner: codex
Labels: planning,tracking
Priority: P1
DependsOn: issue-0018

## Summary
- 缺口：节点判定（<1° 阈值）、信号功率/质量评估（-130 dBm）、可视化报表输出目前均无实现或 TODO；
- 轨迹模块标记完成但未处理 pitch/roll/yaw 姿态字段，也缺少 1 Hz 位姿插值；
- 导航模块缺乏 GEO/非 GEO 区分、跨系统时间转换与 NAV-SP3 误差验证的落地方案；
- 需补充数学/时间等工具函数，以及信号、可视化、测试套件等配套计划。

## Context
- requirement.md 明确列出了信号、可视化、姿态、误差验证等需求；
- 现有 tracking/status/todo.md 与 docs/software_design.md 仅覆盖部分能力；

## Acceptance Criteria
- 缺口项目在 todo 清单中完整列出（含新增条目与状态调整）；
- 明确后续需要新增/扩展的模块、函数和测试套件；
- 梳理这些缺口对代码、数据与文档的影响，为后续 issue 提供输入。

## Validation
- 2025-09-17: 人工复核需求、todo 与设计差异列表。

