Title: 初始整体设计与开发计划
Status: Done
Owner: codex
Labels: planning
Priority: P2
DependsOn: 

## Summary
- 扫描现有仓库结构、需求文档与项目约束
- 形成阶段性整体架构设计与开发排期方案
- 明确后续模块划分、数据流与测试策略

## Context
- 用户提供基础需求说明见 requirement.md
- 仓库当前尚未创建 src/ 与 include/ 目录
- 需依托 CuTest 进行单元测试，数据位于 data/

## Acceptance Criteria
- 给出覆盖系统各子模块的顶层架构设计
- 定义关键数据结构、输入输出接口、误差预算或精度目标
- 制定按阶段推进的开发计划，包含任务拆分、优先级与验证方式
- 更新 tracking/status/overview.md 并记录验证命令

## Validation
- n/a（仅文档输出）

## Notes
- 初步模块划分草案：core(流程控制)、nav(RINEX/SP3解析)、geom(坐标变换)、track(航迹读写)、visibility(可视性与节点判定)、signal(信号强度估算)、viz(数据输出与可视化桥接)、utils(日志、时间)
- 预期以阶段性交付（导航解析→航迹管线→信号模型→可视化）迭代，每阶段配套 CuTest 单元与集成测试