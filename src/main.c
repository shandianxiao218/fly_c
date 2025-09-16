#include <stdio.h>

#include "log.h"

/**
 * @brief 应用程序入口的占位实现。
 * @return 返回状态码，0 表示成功。
 */
int main(void)
{
    log_message(LOG_LEVEL_INFO, "flyc 框架初始化完成。");
    log_message(LOG_LEVEL_DEBUG, "默认日志级别为 DEBUG，将输出详细调试信息。");
    return 0;
}
