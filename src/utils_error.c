#include "utils_error.h"

#include <stddef.h>

static const char* k_error_messages[] = {"成功",       "未分类错误", "无效参数", "超出范围",
                                         "未找到数据", "未收敛",     "IO失败",   "输入退化"};

const char* utils_error_to_string(utils_error_t code)
{
    size_t index = (size_t)code;
    size_t count = sizeof(k_error_messages) / sizeof(k_error_messages[0]);
    if (index < count)
    {
        return k_error_messages[index];
    }
    return k_error_messages[UTILS_ERROR_UNKNOWN];
}
