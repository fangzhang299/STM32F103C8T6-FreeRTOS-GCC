#include "app_freertos.h"

typedef struct
{
    volatile uint32_t *counter;
    TickType_t period;
} CounterTaskConfig;

volatile uint32_t g_freertos_counter_500ms;
volatile uint32_t g_freertos_counter_1000ms;
TaskHandle_t g_freertos_counter_500ms_handle;
TaskHandle_t g_freertos_counter_1000ms_handle;

static const CounterTaskConfig counter_500ms = {
    &g_freertos_counter_500ms, pdMS_TO_TICKS(500U)
};
static const CounterTaskConfig counter_1000ms = {
    &g_freertos_counter_1000ms, pdMS_TO_TICKS(1000U)
};

static void CounterTask(void *argument)
{
    const CounterTaskConfig *config = (const CounterTaskConfig *)argument;
    TickType_t last_wake = xTaskGetTickCount();

    for (;;)
    {
        (void)xTaskDelayUntil(&last_wake, config->period);
        ++(*config->counter);
    }
}

void AppFreeRTOS_Start(void)
{
    BaseType_t result;

    result = xTaskCreate(CounterTask, "Count500ms", 256U,
                         (void *)&counter_500ms, tskIDLE_PRIORITY + 2U,
                         &g_freertos_counter_500ms_handle);
    if (result != pdPASS)
    {
        AppFreeRTOS_FaultStop(APP_FREERTOS_FAULT_TASK_CREATE);
    }

    result = xTaskCreate(CounterTask, "Count1000ms", 256U,
                         (void *)&counter_1000ms, tskIDLE_PRIORITY + 1U,
                         &g_freertos_counter_1000ms_handle);
    if (result != pdPASS)
    {
        AppFreeRTOS_FaultStop(APP_FREERTOS_FAULT_TASK_CREATE);
    }

    vTaskStartScheduler();
    /* Insufficient heap for the idle/timer task can prevent scheduler startup. */
    AppFreeRTOS_FaultStop(APP_FREERTOS_FAULT_SCHEDULER_RETURN);
}
