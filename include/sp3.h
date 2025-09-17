#ifndef SP3_H
#define SP3_H

#include "nav.h"
#include "utils_error.h"
#include "utils_time.h"

#ifdef __cplusplus
extern "C"
{
#endif

    /**
     * @brief 从 SP3 精密轨道文件查找指定卫星在目标时刻的 ECEF 位置（米）。
     * @param file_path SP3 文件路径。
     * @param system 卫星系统（GPS/BDS）。
     * @param prn 卫星 PRN。
     * @param target_time 目标时间（UTC）。
     * @param position_ecef 输出 ECEF 坐标（m）。
     * @return 成功返回 UTILS_ERROR_OK，未找到记录或输入非法时返回错误码。
     */
    utils_error_t sp3_find_position(const char* file_path, nav_system_t system, int prn,
                                    const utils_time_point_t* target_time,
                                    double position_ecef[3]);

#ifdef __cplusplus
}
#endif

#endif
