Title: 工程功能梳理与函数级待办清单
Status: Done
Owner: codex
Labels: planning,tracking
Priority: P1
DependsOn: 

## Summary
- 全面梳理现有模块与函数，确认完成度与缺口
- 建立模块/函数粒度的待办清单并标记状态
- 将“完成事项需同步 todo、tracking、提交”的规则写入 AGENTS.md，并同步跟踪文件

## Context
- 导航与可见性模块存在占位代码，需要明确后续开发顺序
- 用户要求更新待办、tracking 与 git 提交流程必须保持同步

## Acceptance Criteria
- tracking/status/todo.md 覆盖全部模块函数，标明完成/待办状态
- AGENTS.md 与 tracking/status/overview.md 反映新增规则与当前工作
- 变更完整提交并保持工作树干净

## Validation
- 2025-09-17: 人工检查 todo 清单、AGENTS.md 与 overview.md 内容正确
- 2025-09-17: git status 验证提交前工作树干净
