Title: 信号功率与质量评估实现
Status: Done
Owner: codex
Labels: core,signal
Priority: P1
DependsOn: issue-0019

## Summary\n- 实现 signal_estimate_power 计算接收功率（基准 -130 dBm）并返回质量枚举\n- 提供 signal_classify_quality 分级逻辑，为可视化/报表输出提供字段\n- 增加 signal_test 覆盖非法输入和典型功率场景，并更新总测试套件\n
## Context
- requirement.md 4. 信号处理要求基于 -130 dBm 计算功率与质量
- 现有代码缺少 signal 模块实现

## Acceptance Criteria
- 新增 signal 模块/头文件，输出功率与质量标签
- 可与可视化数据管线集成，生成 rx_p_dbm/quality 字段
- 测试覆盖正常/边界功率案例

## Validation
- clang-format -i src/signal.c include/signal.h tests/signal_test.c
- gcc -std=c11 -Wall -Wextra -Werror -pedantic -Iinclude src/*.c -o build/flyc
- gcc -std=c11 -Wall -Wextra -Werror -pedantic -Iinclude -I Cutest tests/*_test.c src/*.c Cutest/CuTest.c -o build/tests && build/tests


