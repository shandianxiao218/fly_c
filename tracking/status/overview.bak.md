Current:
- issue-0024 BDS GEO/IGSO 精度对齐推进中；已完成：
  - 评估工具按“系统+PRN”传播（避免跨系统 PRN 冲突）
  - BDS 数值微分速度与位置计算保持一致（GEO/IGSO 近零倾角更稳）
  - 合并 nav_propagate_satellite2 至 nav_propagate_satellite（通过负 PRN 强制 BDS）

Next:
- issue-0024 连续时序（IGSO/GEO）误差排查与收敛：
  - 复核 RAAN/换周处理与 toe 选择策略，削减少数极端离群
  - 若仍存在异常，补充 IGSO/GEO 针对性单元测试用例

Blocked:
- None

