Current:
- nav: 去除“负 PRN=北斗(BDS)”约定，改为显式 system+prn 入参；已完成并测试通过。
  - 变更 API: nav_propagate_satellite(store, system, prn, ...)
  - 变更 API: nav_compare_with_sp3(store, system, prn, ...)
  - 同步修改 tests 与 tools/nav_sp3_eval.c，测试全绿

Next:
- data: 复核 C01(GEO) at 12:00 在样例 SP3 是否存在记录；若无，保留宽松判定并记录数据差异。

Blocked:
- None
