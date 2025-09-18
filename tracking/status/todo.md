# 模块函数待办清单（2025-09-17）

## 日志模块（src/log.c / include/log.h）
| 函数 | 状态 | 说明 |
| --- | --- | --- |
| log_level_is_valid | 完成 | 内部校验日志等级枚举值。 |
| log_level_to_text | 完成 | 将日志等级转换为字符串。 |
| log_should_print | 完成 | 判定当前等级是否需要输出。 |
| log_ensure_stream | 完成 | 确保日志输出流已初始化。 |
| log_format_timestamp | 完成 | 生成日志时间戳。 |
| log_set_level | 完成 | 设置全局日志等级。 |
| log_get_level | 完成 | 读取当前日志等级。 |
| log_set_stream | 完成 | 配置日志输出目标。 |
| log_message | 完成 | 核心日志打印接口。 |

## 主程序（src/main.c）
| 函数 | 状态 | 说明 |
| --- | --- | --- |
| main | 待扩展 | 仅输出占位日志，尚未串联导航/可见性/输出流程。 |

## 导航模块（src/nav.c / include/nav.h）
| 函数 | 状态 | 说明 |
| --- | --- | --- |
| nav_parse_prn | 完成 | 解析 RINEX 记录中的 PRN。 |
| nav_replace_d_with_e | 完成 | 将 D 指数记号转换为 E。 |
| nav_zero_state | 完成 | 复位卫星状态结构体。 |
| nav_parse_line_values | 完成 | 解析 RINEX 数值字段。 |
| nav_ephemeris_store_init | 完成 | 初始化星历存储。 |
| nav_ephemeris_store_reset | 完成 | 清空星历存储。 |
| nav_load_broadcast_ephemeris | 部分完成 | 仅抓取少量轨道参数，未覆盖全部广播星历字段。 |
| nav_propagate_satellite | 已完成 | 基于 ICD 公式输出卫星 ECEF 位置与速度，并处理 RINEX(UTC)/SP3(GPST) 时间差异 |
| nav_compare_with_sp3 | 已完成 | 对比广播星历与 SP3 轨道，提供米级误差统计 |
| nav_sp3_load_ephemeris（拟新增） | 待新增 | 解析 SP3 文件并缓存轨迹点。 |
| nav_handle_geo_modes（拟新增） | 待新增 | 区分 GEO/非 GEO 轨道计算流程。 |

## 轨迹模块（src/track.c / include/track.h）
| 函数 | 状态 | 说明 |
| --- | --- | --- |
| track_zero_timestamp | 完成 | 清零轨迹时间戳。 |
| track_sequence_init | 完成 | 初始化轨迹序列缓冲。 |
| track_sequence_reset | 完成 | 清空已载入轨迹。 |
| track_parse_line | 完成 | 解析 CSV 行为数值数组。 |
| track_sequence_load_csv | 完成 | 已读取 time/pitch/roll/yaw 以及三轴速度字段。 |
| track_parse_attitude_fields（拟新增） | 完成 | 解析姿态字段并写入轨迹点。 |
| track_pose_interpolation（拟新增） | 完成 | 提供 track_sequence_sample 线性插值接口。 |

## 配置模块（src/utils_config.c / include/utils_config.h）
| 函数 | 状态 | 说明 |
| --- | --- | --- |
| utils_config_trim | 完成 | 去除字符串首尾空白。 |
| utils_config_to_lower | 完成 | 转换为小写。 |
| utils_config_parse_log_level | 完成 | 解析日志等级配置。 |
| utils_config_init_defaults | 完成 | 写入默认配置。 |
| utils_config_apply_key | 完成 | 应用配置键值对。 |
| utils_config_load | 完成 | 从文件读取配置。 |

## 错误模块（src/utils_error.c / include/utils_error.h）
| 函数 | 状态 | 说明 |
| --- | --- | --- |
| utils_error_to_string | 完成 | 错误码转字符串。 |

## 数学模块（src/utils_math.c / include/utils_math.h）
| 函数 | 状态 | 说明 |
| --- | --- | --- |
| utils_math_is_valid_number | 完成 | 校验数值有效性。 |
| utils_math_deg_to_rad | 完成 | 角度→弧度。 |
| utils_math_rad_to_deg | 完成 | 弧度→角度。 |
| utils_math_vec3_set | 完成 | 设置三维向量。 |
| utils_math_vec3_add | 完成 | 向量相加。 |
| utils_math_vec3_sub | 完成 | 向量相减。 |
| utils_math_vec3_dot | 完成 | 向量点乘。 |
| utils_math_vec3_cross | 完成 | 向量叉乘。 |
| utils_math_vec3_scale | 完成 | 向量缩放。 |
| utils_math_vec3_norm2 | 完成 | 向量平方范数。 |
| utils_math_vec3_norm | 完成 | 向量范数。 |
| utils_math_vec3_normalize | 完成 | 向量归一化。 |
| utils_math_vec3_distance | 完成 | 计算两点距离。 |
| utils_math_mat3_identity | 完成 | 单位矩阵生成。 |
| utils_math_mat3_transpose | 完成 | 矩阵转置。 |
| utils_math_mat3_multiply | 完成 | 矩阵乘法。 |
| utils_math_mat3_multiply_vec | 完成 | 矩阵乘向量。 |
| utils_math_mat3_determinant | 完成 | 行列式。 |
| utils_math_lla_to_ecef | 完成 | LLA→ECEF。 |
| utils_math_ecef_to_lla | 完成 | ECEF→LLA。 |
| utils_math_ecef_to_enu_rotation | 完成 | 生成 ECEF→ENU 旋转矩阵。 |
| utils_math_ecef_to_enu | 完成 | 坐标转换至 ENU。 |
| utils_math_solve_kepler（拟新增） | 待新增 | 求解开普勒方程，支持广播星历传播。 |
| utils_math_orbital_to_ecef（拟新增） | 待新增 | 将轨道根数转换为卫星 ECEF 位置/速度。 |

## 时间模块（src/utils_time.c / include/utils_time.h）
| 函数 | 状态 | 说明 |
| --- | --- | --- |
| utils_time_is_leap_year | 完成 | 判定闰年。 |
| utils_time_days_in_month | 完成 | 计算当月天数。 |
| utils_time_point_is_valid | 完成 | 校验时间点合法性。 |
| utils_time_date_to_jdn | 完成 | 日期→儒略日。 |
| utils_time_jdn_to_date | 完成 | 儒略日→日期。 |
| utils_time_point_to_seconds_since | 完成 | 转换为相对秒。 |
| utils_time_seconds_to_point | 完成 | 秒数→时间点。 |
| utils_time_compare_points | 完成 | 比较时间点。 |
| utils_time_lookup_leap_seconds_table | 完成 | 查找闰秒表。 |
| utils_time_context_init | 完成 | 初始化时间上下文。 |
| utils_time_resolve_context | 完成 | 解析时间上下文。 |
| utils_time_get_leap_seconds | 完成 | 基于时间点获取闰秒。 |
| utils_time_get_leap_seconds_by_seconds | 完成 | 基于秒数获取闰秒。 |
| utils_time_get_gpst_minus_bdt | 完成 | 计算 GPST 与 BDT 差值。 |
| utils_time_apply_leap_second_format | 完成 | 处理闰秒表示。 |
| utils_time_convert_to_gpst_seconds | 完成 | 将各系统时间转换至 GPST 秒。 |
| utils_time_gpst_seconds_to_utc_seconds | 完成 | GPST 秒转 UTC 秒。 |
| utils_time_convert_from_gpst_seconds | 完成 | GPST 秒转换至目标系统。 |
| utils_time_convert | 完成 | 通用时间系统转换。 |
| utils_time_resolve_system_context（拟新增） | 待新增 | 根据卫星系统选择 GPST/BDT 并考虑闰秒。 |

## 可见性模块（src/visibility.c / include/visibility.h）
| 函数 | 状态 | 说明 |
| --- | --- | --- |
| visibility_compute_elevation | 完成 | 计算卫星仰角。 |
| visibility_validate | 完成 | 校验输入输出。 |
| visibility_eval | 完成 | 阈值判定可见性。 |
| visibility_detect_node（拟新增） | 待新增 | 基于 <1度 阈值的节点遮挡判定。 |

## 信号模块（待新增）
| 函数 | 状态 | 说明 |
| --- | --- | --- |
| signal_estimate_power | 完成 | 基于 -130 dBm 基准估算接收功率。 |
| signal_classify_quality | 待新增 | 结合功率/可见性输出质量等级。 |
| signal_export_metrics | 待新增 | 生成 time、sat、rx_p_dbm、quality 等字段。 |

## 可视化与报表模块（待新增）
| 功能 | 状态 | 说明 |
| --- | --- | --- |
| viz_export_csv | 待新增 | 输出 time,sat,visible,az_deg,el_deg,rx_p_dbm,quality,nav_sp3_err_m。 |
| viz_render_timelines | 待新增 | 绘制可见性时间轴。 |
| viz_render_3d_scene | 待新增 | Qt 3D 展示轨迹与卫星。 |

## 测试套件（tests/）
| 函数 | 状态 | 说明 |
| --- | --- | --- |
| LogModuleGetSuite | 完成 | 覆盖日志模块并聚合其它套件。 |
|| NavGetSuite | 完成 | 广播传播、SP3 对比、data/ 集成测试通过。 | | 待扩展 | 缺少对传播与 SP3 对比的验证。 |
| TrackGetSuite | 完成 | 验证轨迹 CSV 加载。 |
| UtilsConfigGetSuite | 完成 | 验证配置解析。 |
| UtilsErrorGetSuite | 完成 | 验证错误码消息。 |
| UtilsMathGetSuite | 完成 | 覆盖数学基础函数。 |
| UtilsTimeGetSuite | 完成 | 验证时间转换。 |
| VisibilityGetSuite | 完成 | 验证可见性判定。 |
|| Sp3GetSuite | 完成 | 解析 SP3 格式与集成测试通过。 |（拟新增） | 待新增 | 针对 SP3 解析与 5 m 精度对比的测试。 |
| SignalGetSuite（拟新增） | 待新增 | 验证信号功率与质量评估逻辑。 |
| VizGetSuite（拟新增） | 待新增 | 验证报表/可视化输出结构。 |

## 支撑模块（规划中）
| 模块/函数 | 状态 | 说明 |
| --- | --- | --- |
| sp3_load_file | 待新增 | 解析 SP3 头信息与轨道点。 |
| sp3_find_epoch | 待新增 | 基于 GPST 时间查询/插值卫星轨道。 |
| nav_satellite_residual_report | 待新增 | 输出导航解与 SP3 差值统计。 |
| validation_compare_nav_sp3 | 待新增 | 报告导航/精密轨道误差并生成摘要。 |



 
## 更新 2025-09-18
- 可视化：viz_export_csv 完成；新增 tests/viz_test.c，并集成至总测试（OK 44）。
 - 可视化：新增占位接口 viz_render_timelines / viz_render_3d_scene；已添加单元测试（OK 45）。
 - 可视化：新增 CSV 验证工具 build/validate_viz_csv，支持静态字段/格式校验。（2025-09-18）
- 数据集成测试：新增 BDS GEO(C01)/IGSO(C10) at noon 比对 SP3（未纳入默认聚合）。
 - 导航：加入 BDS 轨道类型识别与传播分支占位，准备 GEO/IGSO 精化实现（默认用例通过）。
 - 导航：在 BDS 分支加入 GEO 小角度稳定（2025-09-18）；下一步核对 IGSO iDot/OmegaDot 对误差影响。
