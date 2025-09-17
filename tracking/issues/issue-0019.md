Title: 需求对齐梳理
Status: New
Owner: codex
Labels: planning,tracking
Priority: P1
DependsOn: issue-0018

## Summary
- 差异：需求涉及节点判定、信号功率 (-130 dBm)、可视化输出等在代码和 todo 中缺失
- TODO 清单将轨迹模块标为完成，但未处理 pitch/roll/yaw 与姿态字段
- 软件设计缺乏 NAV-SP3 误差验证、信号模型与可视化数据流的细化描述
- 需补全 TODO 和设计以覆盖需求规范，并调整已完成状态

## Context
- requirement.md 明确列出信号、可视化、姿态等要求
- 现有 tracking/status/todo.md 与 docs/software_design.md 未覆盖上述内容

## Acceptance Criteria
- 列出所有缺口项目，形成整改事项
- 更新的 TODO 与设计草案初稿（可在后续 issue 中推进）
- 初步评估影响范围与所需数据/模块

## Validation
- 人工复核需求与 TODO/设计差异列表
