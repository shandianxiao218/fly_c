#ifndef UTILS_ERROR_H
#define UTILS_ERROR_H

#ifdef __cplusplus
extern "C"
{
#endif

    /**
     * @brief 错误码统一定义，数值越小代表越常见的基础情况。
     */
    typedef enum utils_error_t
    {
        UTILS_ERROR_OK = 0,               /**< 表示操作成功。 */
        UTILS_ERROR_UNKNOWN = 1,          /**< 未分类的通用失败。 */
        UTILS_ERROR_INVALID_ARGUMENT = 2, /**< 输入参数无效或为空。 */
        UTILS_ERROR_OUT_OF_RANGE = 3,     /**< 参数或数据超出允许范围。 */
        UTILS_ERROR_NOT_FOUND = 4,        /**< 所需数据缺失或未找到。 */
        UTILS_ERROR_NOT_CONVERGED = 5,    /**< 迭代或求解过程未收敛。 */
        UTILS_ERROR_IO = 6,               /**< 文件或IO操作失败。 */
        UTILS_ERROR_DEGENERATE_INPUT = 7, /**< 输入数据退化，如零向量。 */
        UTILS_ERROR_NOT_IMPLEMENTED = 8   /**< 功能尚未实现。 */
    } utils_error_t;

    /**
     * @brief 将错误码转换为可读字符串描述。
     * @param code 错误码数值。
     * @return 指向常量字符串的指针，永不返回 NULL。
     */
    const char* utils_error_to_string(utils_error_t code);

#ifdef __cplusplus
}
#endif

#endif
