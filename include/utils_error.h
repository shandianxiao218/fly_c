/**
 * @file utils_error.h
 * @brief 统一错误码与错误描述。
 */
#ifndef UTILS_ERROR_H
#define UTILS_ERROR_H

#ifdef __cplusplus
extern "C"
{
#endif

    /**
     * @brief 统一错误码，数值越小表示越常见的返回。
     */
    typedef enum utils_error_t
    {
        UTILS_ERROR_OK = 0,               /**< 成功 */
        UTILS_ERROR_UNKNOWN = 1,          /**< 未知错误 */
        UTILS_ERROR_INVALID_ARGUMENT = 2, /**< 参数非法或为空 */
        UTILS_ERROR_OUT_OF_RANGE = 3,     /**< 越界或容量不足 */
        UTILS_ERROR_NOT_FOUND = 4,        /**< 缺失或未找到 */
        UTILS_ERROR_NOT_CONVERGED = 5,    /**< 迭代/求解未收敛 */
        UTILS_ERROR_IO = 6,               /**< I/O 失败 */
        UTILS_ERROR_DEGENERATE_INPUT = 7, /**< 退化输入导致运算无意义 */
        UTILS_ERROR_NOT_IMPLEMENTED = 8   /**< 尚未实现 */
    } utils_error_t;

    /**
     * @brief 将错误码转换为可读字符串（静态常量）。
     * @param code 错误码。
     * @return 对应的字符串指针，未知返回 NULL。
     */
    const char* utils_error_to_string(utils_error_t code);

#ifdef __cplusplus
}
#endif

#endif

