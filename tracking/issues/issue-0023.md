Title: 可视化报表与数据导出
Status: In Progress
Owner: codex
Labels: visualization,report
Priority: P2
DependsOn: issue-0019

## Summary
- 设计并实现可见性报表导出（time,sat,visible,az_deg,el_deg,rx_p_dbm,quality,nav_sp3_err_m）
- 建立 Qt/渲染接口占位，绘制可见性时间轴与 3D 轨迹
- 增强测试，验证 CSV 字段与可视化数据管线

## Context
- requirement.md 5. 指定报表字段与图形展示要求
- 现有代码缺少报表及可视化实现

## Acceptance Criteria
- 提供数据导出模块 viz_export_csv，生成指定字段 CSV
- 搭建可视化占位接口，演示 2D 时间轴 + 3D 航迹框架
- 测试/脚本验证导出字段完整性

## Validation
- clang-format -i src/viz.c include/viz.h tests/viz_test.c
- 运行报表导出脚本验证字段
