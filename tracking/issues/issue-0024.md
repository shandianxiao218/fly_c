Title: BDS GEO/IGSO 精度修正（<5 m）
Status: In Progress
Owner: codex
Labels: nav,bds,accuracy
Priority: P1
DependsOn: issue-0022

## Summary
- 为 BDS GEO/IGSO 场景按 ICD 引入必要的参考系与参数处理，解决当前 NAV–SP3 对比在真实数据上的大误差问题。
- 识别轨道类型（MEO/IGSO/GEO），在 GEO/IGSO 下修正 RAAN/地球自转项与参考系差异。

## Context
- 基线数据：GPS p95≈2.8 m；BDS p95≈55 km（未区分系统+PRN 时）。
- 初步发现：PRN 未区分系统导致“Cxx”与“Gxx”混配是误差主因之一。

## Acceptance Criteria
- 使用 data/BRDC00IGS_*.rnx + IGS3OPSRTS_*.SP3，BDS（含 IGSO/GEO）对比误差统计 p95 < 5 m。
- 工具 `tools/nav_sp3_eval` 输出 ALL/GPS/BDS 三类统计，BDS p95 < 5 m。
- 单元测试 CuTest 全绿。

## Plan
1) 修复 PRN 选择：按“系统+PRN”选择星历记录（已完成）。
2) 引入 BDS GEO/IGSO 专用处理：核对 RAAN/地自转项、倾角随时间项，必要时加入参考系变换。
3) 完善 `nav_sp3_eval` 报告覆盖率与异常样本，明确 skipped 原因。
4) 复测统计并撰写对比报告（mean/rms/median/p95/max）。

## Validation
- 2025-09-18 阶段性验证（完成步骤1：系统+PRN 精确匹配）：
  - 命令：`build/nav_sp3_eval`
  - 输出：`Total pairs: 4676, matched: 2348, skipped: 2328`
    - GPS  p95=2.811 m（N=2118），median≈1.676 m
    - BDS  p95=2.289 m（N=230），median≈1.699 m
  - 结论：BDS p95 < 5 m 已达标；覆盖率较低，后续在 GEO/IGSO 专用处理完善后再评估覆盖率与稳健性。

- 单测基线：`tools/run_tests.ps1` 输出 `OK (46 tests)`。


- 2025-09-18 二次验证（合并接口后，强制BDS用负PRN；评估工具统计跳过原因）
  - 构建： ``gcc -std=c11 -Wall -Wextra -Werror -pedantic -Iinclude src/*.c -o build/flyc`` 
  - 单测： ``tools/run_tests.ps1`` → OK (53 tests) 
  - 评估： ``build/nav_sp3_eval`` 
    - Total pairs: 4676, matched: 4098, skipped: 578（全部为 NOT_FOUND，SP3 缺行或星历覆盖缺口）
    - GPS  p95=2.811 m (N=2118), median≈1.676 m
    - BDS  p95=2.255 m (N=1980), median≈1.276 m
    - 结论：满足 BDS p95 小于 5 m验收项；整体 p95 达标，仍存在少量极端离群（对 ALL 的 mean/rms 影响较大），后续按时序优化 toe/换周与 RAAN 处理以进一步收敛。
