#ifndef APP_FREERTOS_H
#define APP_FREERTOS_H

#include "FreeRTOS.h"
#include "task.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum
{
    APP_FREERTOS_FAULT_NONE = 0,
    APP_FREERTOS_FAULT_ASSERT,
    APP_FREERTOS_FAULT_MALLOC,
    APP_FREERTOS_FAULT_STACK_OVERFLOW,
    APP_FREERTOS_FAULT_TASK_CREATE,
    APP_FREERTOS_FAULT_SCHEDULER_RETURN
} AppFreeRTOS_Fault;

/* Watch these symbols in the debugger; each counter has a single writer. */
extern volatile uint32_t g_freertos_counter_500ms;
extern volatile uint32_t g_freertos_counter_1000ms;
extern TaskHandle_t g_freertos_counter_500ms_handle;
extern TaskHandle_t g_freertos_counter_1000ms_handle;
extern volatile AppFreeRTOS_Fault g_freertos_fault;
extern const char * volatile g_freertos_assert_file;
extern volatile uint32_t g_freertos_assert_line;
extern TaskHandle_t volatile g_freertos_failed_task;

/* Create the demo tasks and start scheduling. A failure stops with IRQs off. */
void AppFreeRTOS_Start(void);

#ifdef __cplusplus
}
#endif

#endif /* APP_FREERTOS_H */
