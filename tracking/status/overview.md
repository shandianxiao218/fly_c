Current:
- issue-0024 连续时序（IGSO/GEO）误差排查：第一步已完成——toe 选择策略改为'epoch 绝对时间优先，其次 toe 最近，且平局优先历史 toe'，减少周界与中点抖动。
  - 代码: src/nav.c:nav_find_best_by_tow_system
  - 构建与测试已通过 (53 tests)

Next:
- 使用 tools/nav_sp3_eval 打印的 BDS 最差样本（集中在 12:01:30〜12:02:30）继续定位，排除 RAAN 公式与时间系统差异的可能性。
- 若确认是数据覆盖空洞或混合源导致，则在 tests/ 增补 IGSO/GEO 针对性用例（窄窗连续时间切片，断言不出现>500 m 的突跳；SP3 不在则降级为 WARN）。

Blocked:
- None
