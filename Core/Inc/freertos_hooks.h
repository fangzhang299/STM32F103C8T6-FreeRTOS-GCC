#ifndef FREERTOS_HOOKS_H
#define FREERTOS_HOOKS_H

#include "FreeRTOS.h"
#include "task.h"

#ifdef __cplusplus
extern "C" {
#endif

/* 工程自定义的故障码和诊断状态；与可替换的示例任务无关。 */
typedef enum
{
    APP_FREERTOS_FAULT_NONE = 0,
    APP_FREERTOS_FAULT_ASSERT,
    APP_FREERTOS_FAULT_MALLOC,
    APP_FREERTOS_FAULT_STACK_OVERFLOW,
    APP_FREERTOS_FAULT_TASK_CREATE,
    APP_FREERTOS_FAULT_SCHEDULER_RETURN
} AppFreeRTOS_Fault;

extern volatile AppFreeRTOS_Fault g_freertos_fault;
extern const char * volatile g_freertos_assert_file;
extern volatile uint32_t g_freertos_assert_line;
extern TaskHandle_t volatile g_freertos_failed_task;

/* 本工程的停机策略，供故障钩子或业务初始化失败时使用；不是官方内核 API。 */
void AppFreeRTOS_FaultStop(AppFreeRTOS_Fault fault) __attribute__((noreturn));

#ifdef __cplusplus
}
#endif

#endif /* FREERTOS_HOOKS_H */
