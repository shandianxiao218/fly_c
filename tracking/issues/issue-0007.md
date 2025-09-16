Title: 文档更新记录统一错误码方案
Status: Done
Owner: codex
Labels: documentation
Priority: P2
DependsOn: issue-0006

## Summary
- 在软件设计文档中新增错误码章节，说明统一错误码枚举、含义及使用规范
- 在开发计划文档中补充错误码落地的任务安排及后续模块迁移计划
- 确认文档引用与现有章节结构一致，保持中文叙述与doxygen约定

## Context
- 错误码已在工具层代码中完成，缺乏文档化说明
- 需要指引后续模块迁移与维护

## Acceptance Criteria
- `docs/software_design.md` 增加错误处理/错误码描述段落
- `docs/development_plan.md` 更新里程碑或任务表，体现错误码推广计划
- 文档新增内容语言符合要求，无拼写/格式错误

## Validation
- 人工审阅两份文档，确认链接、目录及条目格式
- git diff 确认仅文档与跟踪文件发生变化

## Notes
- 2025-09-16: 更新软件设计与开发计划文档，补充错误码章节与推广计划。
- 后续若扩展核心模块，需要在对应issue中引用本文档段落
