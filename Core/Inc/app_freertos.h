#ifndef APP_FREERTOS_H
#define APP_FREERTOS_H

#include "FreeRTOS.h"
#include "task.h"
#include "freertos_hooks.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Watch these symbols in the debugger; each counter has a single writer. */
extern volatile uint32_t g_freertos_counter_500ms;
extern volatile uint32_t g_freertos_counter_1000ms;
extern TaskHandle_t g_freertos_counter_500ms_handle;
extern TaskHandle_t g_freertos_counter_1000ms_handle;

/* Create the demo tasks and start scheduling. A failure stops with IRQs off. */
void AppFreeRTOS_Start(void);

#ifdef __cplusplus
}
#endif

#endif /* APP_FREERTOS_H */
