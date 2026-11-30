#include "freertos_hooks.h"

/* 应用级故障处理独立于示例任务，替换或删除 app_freertos.c 时保留此文件。
 * 官方内核负责检查并调用钩子；这里决定记录哪些信息以及如何停止应用。
 */
volatile AppFreeRTOS_Fault g_freertos_fault;
const char * volatile g_freertos_assert_file;
volatile uint32_t g_freertos_assert_line;
TaskHandle_t volatile g_freertos_failed_task;

void AppFreeRTOS_FaultStop(AppFreeRTOS_Fault fault)
{
    __disable_irq();
    g_freertos_fault = fault;
    /* 在此设置断点，检查故障码以及下面各钩子保存的诊断信息。 */
    for (;;)
    {
        __NOP();
    }
}

/* vApplicationAssert 是本工程为 configASSERT 选用的名称，不是官方固定钩子名。 */
void vApplicationAssert(const char *file, uint32_t line)
{
    __disable_irq();
    g_freertos_assert_file = file;
    g_freertos_assert_line = line;
    AppFreeRTOS_FaultStop(APP_FREERTOS_FAULT_ASSERT);
}

/* 官方约定的应用钩子；configUSE_MALLOC_FAILED_HOOK=1 时由应用提供实现。 */
void vApplicationMallocFailedHook(void)
{
    AppFreeRTOS_FaultStop(APP_FREERTOS_FAULT_MALLOC);
}

/* 官方约定的应用钩子；开启任务栈溢出检查时由应用提供实现。 */
void vApplicationStackOverflowHook(TaskHandle_t task, char *task_name)
{
    __disable_irq();
    (void)task_name;
    g_freertos_failed_task = task;
    AppFreeRTOS_FaultStop(APP_FREERTOS_FAULT_STACK_OVERFLOW);
}
