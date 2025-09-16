Title: 基础工具与时间模块
Status: Done
Owner: codex
Labels: utils
Priority: P1
DependsOn: issue-0002

## Summary
- 创建 utils 相关模块，包括配置解析与时间转换
- 实现 UTC/GPST/BDT 时间系的基本转换 API
- 提供水平存储和日志设置的配置加载功能

## Context
- 时间和配置是后续导航计算和数据流模块的前置
- 需保持开发代码和测试引用的时区一致

## Acceptance Criteria
- 时间转换 API 支持 UTC<->GPST<->BDT 两方向转换，处理间歇
- 时间测试包含间歇和回通场景
- 配置加载支持非必填项默认值
- 打通 utils 单元测试，保证极端场景

## Validation
- mkdir -p build && gcc -std=c11 -Wall -Wextra -Werror -pedantic -Iinclude src/*.c -o build/flyc
- gcc -std=c11 -Wall -Wextra -Werror -pedantic -Iinclude -I Cutest tests/*_test.c src/log.c Cutest/CuTest.c -o build/tests && build/tests
- 时间转换功能附加对照结果给 issue 备注

## Notes
- 2025-09-16: 完成时间转换与配置模块，验证 UTC<->GPST (18s)、UTC<->BDT (4s) 以及 2016-12-31 闰秒场景。
