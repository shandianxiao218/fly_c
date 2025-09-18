Title: 北斗 GEO/IGSO 传播模型修正（<5 m）
Status: In Progress
Owner: codex
Labels: nav,bds,accuracy
Priority: P1
DependsOn: issue-0022

## Summary
- 为 BDS GEO/IGSO 引入符合 ICD 的传播与参考系处理，解决当前 NAV–SP3 误差达 10^4–10^5 m 的问题。
- 识别轨道类型（MEO/IGSO/GEO），对 GEO 使用地固系参考与正确的 RAAN/地球自转处理，必要时引入专用修正项。

## Context
- data 评估：GPS p95≈2.8 m，BDS p95≈55 km，GEO/IGSO 偏差显著。
- 现实现仍按 GPS 通用公式传播，缺少 BDS GEO 专有处理。

## Acceptance Criteria
- 使用 data/BRDC00IGS_*.rnx + IGS3OPSRTS_*.SP3，BDS（含 IGSO/GEO）在多数历元误差 <5 m，统计 p95 <5 m。
- tools/nav_sp3_eval 对 ALL/GPS/BDS 输出统计，BDS p95 <5 m。
- 单元与集成测试通过（CuTest 全绿）。

## Plan
1) 轨道类型识别：基于 sqrt(A) 与 n0 判别 GEO/IGSO/MEO。
2) GEO 处理：去耦 ECI/ECEF，按 BDS-2/3 ICD 应用 RAAN/地球自转项；验证单位/符号。
3) IGSO 验证：在现有模型上细化 Ωdot/iDot 影响。
4) 评估：运行 nav_sp3_eval，记录 mean/rms/median/p95/max。
5) 测试：增加 BDS 专项用例与门限。

## Validation
- build/tests 全绿。
- build/nav_sp3_eval 输出 BDS p95 <5 m 日志。
