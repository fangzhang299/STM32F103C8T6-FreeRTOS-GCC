#ifndef FREERTOS_CONFIG_H
#define FREERTOS_CONFIG_H

#include "stm32f1xx.h"

/* 本文件是工程专用配置，不属于官方内核源码。
 * 除特别说明外，功能开关通常为 1：启用，0：关闭。
 * 注意区分：任务优先级数值越大越优先；NVIC 中断优先级数值越小越优先。
 */

/* -------------------- CPU 时钟与任务调度 -------------------- */

/* CPU/HCLK 频率，单位 Hz，供移植层计算 SysTick 重装值。
 * 使用运行时变量 SystemCoreClock：复位初值为 8 MHz，时钟初始化后为 72 MHz。
 * 必须先完成 SystemClock_Config()，再启动调度器；不要只修改变量来改变硬件时钟。
 */
#define configCPU_CLOCK_HZ                       (SystemCoreClock)

/* 系统节拍频率，单位 Hz：1000 Hz 表示每个 tick 为 1 ms。
 * 本工程 HAL 和 FreeRTOS 共用 SysTick，必须保持 1000，文件末尾有编译期检查。
 * 在任务中用 pdMS_TO_TICKS(毫秒数) 换算等待时间，不要把毫秒数直接当作 tick。
 */
#define configTICK_RATE_HZ                       1000U

/* tick 计数器使用 32 位：1 ms 节拍约 49.7 天回绕一次。
 * 内核延时接口会处理回绕；业务代码自行比较 tick 时也要考虑溢出。
 */
#define configTICK_TYPE_WIDTH_IN_BITS            TICK_TYPE_WIDTH_32_BITS

/* 抢占调度：更高优先级任务就绪时，可抢占当前较低优先级任务。 */
#define configUSE_PREEMPTION                     1

/* 时间片轮转：允许同优先级的就绪任务在 tick 到来时轮换运行。
 * 它不会让较低优先级任务抢占持续就绪的较高优先级任务。
 */
#define configUSE_TIME_SLICING                   1

/* 使用 Cortex-M3 的位图/CLZ 指令优化最高就绪优先级查找。
 * 当前 ARM_CM3 端口启用此优化时，configMAX_PRIORITIES 不能大于 32。
 */
#define configUSE_PORT_OPTIMISED_TASK_SELECTION  1

/* 任务优先级数量，不是最大任务数：5 表示可使用 0～4。
 * 0 是空闲任务优先级，数值越大任务优先级越高；它与 NVIC 优先级不是一套编号。
 */
#define configMAX_PRIORITIES                     5U

/* 空闲任务的栈深度，不是所有应用任务的默认栈大小。
 * 单位为 StackType_t；Cortex-M3 每个单位 4 字节，因此 128 表示 512 字节。
 * xTaskCreate() 创建的应用任务仍需单独指定自己的栈深度。
 */
#define configMINIMAL_STACK_SIZE                 128U

/* 每个任务名称缓冲区的字节数，包含字符串结尾的 '\0'。
 * 16 最多保存 15 字节的名称正文；中文 UTF-8 字符通常占用多个字节。
 */
#define configMAX_TASK_NAME_LEN                  16U

/* 空闲任务发现还有同为优先级 0 的就绪任务时，主动让出 CPU。
 * 建议业务任务使用高于空闲任务的优先级，并通过阻塞接口等待事件。
 */
#define configIDLE_SHOULD_YIELD                  1

/* 关闭 tickless idle：空闲时仍周期性产生 SysTick。
 * 当前与 HAL 共用时基，不能直接开启；低功耗改造时需要同时处理 HAL 计时。
 */
#define configUSE_TICKLESS_IDLE                  0

/* -------------------- 内存分配与 C 库 -------------------- */

/* 关闭静态对象创建接口，例如 xTaskCreateStatic()。
 * 此处的“静态分配”是调用者提供任务栈/控制块等内存，不是普通 C 的 static 变量。
 */
#define configSUPPORT_STATIC_ALLOCATION          0

/* 开启动态对象创建接口，例如 xTaskCreate()、xQueueCreate()。
 * 对象所需内存由 pvPortMalloc() 分配；本工程只编译 heap_4.c。
 */
#define configSUPPORT_DYNAMIC_ALLOCATION         1

/* heap_4 的 RTOS 堆容量，单位字节：10 * 1024 = 10240 字节。
 * 任务栈、任务控制块、队列、软件定时器等共同使用这块堆，并包含分配管理开销。
 * 它不是 C 库 malloc 的堆，也不包含链接脚本预留的主栈/MSP 空间。
 * 此配置含义依赖堆方案：heap_3 使用 C 库堆，heap_5 使用显式定义的内存区域。
 */
#define configTOTAL_HEAP_SIZE                    (10U * 1024U)

/* 0：由 heap_4.c 自行定义 ucHeap 数组。
 * 改为 1 时，需要应用自己提供符合大小和对齐要求的 ucHeap，常用于指定内存位置。
 */
#define configAPPLICATION_ALLOCATED_HEAP         0

/* 不为每个任务单独维护 Newlib 的 _reent 状态，节省 RAM。
 * 多任务使用依赖 C 库内部状态的函数前需评估重入问题；改为 1 也不等于自动解决
 * printf 输出竞争、malloc/free 的分配器锁以及外设驱动互斥。
 */
#define configUSE_NEWLIB_REENTRANT               0

/* -------------------- 任务同步与通信 -------------------- */

/* 开启互斥锁，用于任务之间保护共享资源，并提供优先级继承。
 * 互斥锁不能用于中断；中断与任务之间的通知应选择适合的 ...FromISR() 接口。
 */
#define configUSE_MUTEXES                       1

/* 开启递归互斥锁：同一任务可以重复获取，但必须按获取次数逐次释放。
 * 需要使用递归互斥锁专用的 TakeRecursive/GiveRecursive 接口。
 */
#define configUSE_RECURSIVE_MUTEXES              1

/* 开启计数信号量，可表示多个可用资源或累计发生的事件数量。 */
#define configUSE_COUNTING_SEMAPHORES            1

/* 调试用队列注册表可登记 8 个条目，供内核感知调试器显示对象名称。
 * 使用 vQueueAddToRegistry() 登记；这不是工程最多可创建的队列数量。
 */
#define configQUEUE_REGISTRY_SIZE               8U

/* 开启任务通知：可向指定任务传递事件、计数或一个通知值。
 * 它通常比另建信号量/队列更轻量，但不是可直接替代任意消息队列的通用容器。
 */
#define configUSE_TASK_NOTIFICATIONS             1

/* -------------------- 软件定时器 -------------------- */

/* 开启软件定时器；调度器启动时会创建定时器服务任务及其命令队列。
 * 回调在该服务任务中执行，应简短且避免阻塞，否则会延误其他定时器和命令处理。
 */
#define configUSE_TIMERS                        1

/* 定时器服务任务优先级为 3，必须小于 configMAX_PRIORITIES。
 * 当前高于两个计数任务的优先级 1 和 2，因此服务任务就绪时可抢占它们。
 */
#define configTIMER_TASK_PRIORITY                3U

/* 定时器命令队列可容纳 5 条待处理命令，例如启动、停止、修改周期。
 * 这是命令积压容量，不是最多只能创建 5 个软件定时器。
 */
#define configTIMER_QUEUE_LENGTH                 5U

/* 定时器服务任务的栈深度：256 个 32 位字，即 1024 字节。
 * 所有定时器回调共用该任务的栈，复杂回调可能需要增加此值。
 */
#define configTIMER_TASK_STACK_DEPTH              256U

/* -------------------- 钩子、故障检查与统计 -------------------- */

/* 关闭空闲钩子。开启后需实现 vApplicationIdleHook()，且不能在钩子中阻塞。 */
#define configUSE_IDLE_HOOK                      0

/* 关闭 tick 钩子。开启后需实现 vApplicationTickHook()；它运行在节拍中断中，
 * 必须简短、不能阻塞，调用内核接口时只能使用允许的 ...FromISR() 版本。
 */
#define configUSE_TICK_HOOK                      0

/* 栈溢出检查：0 为关闭，1 检查保存的栈指针，2 还检查栈边界的填充值。
 * 当前 ARM_CM3 端口在任务切换时检测，异常时调用 vApplicationStackOverflowHook()。
 * 它是软件诊断措施，不能保证在任何内存破坏发生之前拦截溢出。
 */
#define configCHECK_FOR_STACK_OVERFLOW           2

/* RTOS 堆分配失败时调用 vApplicationMallocFailedHook()。
 * 本工程在 freertos_hooks.c 中记录故障并停机；不等同于拦截 C 库 malloc 的失败。
 */
#define configUSE_MALLOC_FAILED_HOOK             1

/* 保留任务状态收集等跟踪支持，例如 uxTaskGetSystemState() 所需的信息。
 * 便于调试和诊断；设为 1 不会自动输出日志，也不等于已配置完整跟踪工具。
 */
#define configUSE_TRACE_FACILITY                 1

/* 不编译 vTaskList()、vTaskGetRunTimeStats() 等字符串格式化统计辅助接口。
 * 需要文字形式的统计时再开启，并同时满足相应跟踪/运行时间统计的依赖。
 */
#define configUSE_STATS_FORMATTING_FUNCTIONS     0

/* 关闭任务 CPU 运行时间统计。
 * 开启后还需提供运行时间统计计时源，不能仅凭这个开关获得可靠的 CPU 占用率。
 */
#define configGENERATE_RUN_TIME_STATS            0

/* 启动调度器时检查向量表中的 SVC、PendSV 是否直接指向 FreeRTOS 处理函数。
 * 当前 ARM_CM3 端口不在此项中检查 SysTick；检查失败会触发 configASSERT。
 */
#define configCHECK_HANDLER_INSTALLATION         1

/* -------------------- 可选任务 API 的编译开关 -------------------- */

/* 编译 vTaskDelay()：让当前任务阻塞指定 tick 数，适合相对延时。 */
#define INCLUDE_vTaskDelay                       1

/* 编译 xTaskDelayUntil()：以基准唤醒时间安排周期，适合固定周期任务。
 * 当前两个计数任务使用此接口，减少“执行耗时 + 相对延时”造成的周期漂移。
 */
#define INCLUDE_xTaskDelayUntil                  1

/* 编译 vTaskDelete()：删除任务；任务函数不能直接 return 退出。
 * 删除自身后，相关内存需要空闲任务获得运行机会才能完成回收。
 */
#define INCLUDE_vTaskDelete                      1

/* 编译任务挂起/恢复接口；也允许部分阻塞接口将 portMAX_DELAY 视为无限等待。
 * 挂起任务不同于 vTaskSuspendAll() 暂停调度器，两者不要混淆。
 */
#define INCLUDE_vTaskSuspend                     1

/* 编译 vTaskPrioritySet()：运行时修改任务优先级，范围为 0～4。 */
#define INCLUDE_vTaskPrioritySet                 1

/* 编译 uxTaskPriorityGet()：读取任务当前的优先级。 */
#define INCLUDE_uxTaskPriorityGet                1

/* 编译 xTaskGetSchedulerState()：查询调度器未启动、运行或暂停状态。
 * SysTick_Handler() 依赖它来避免在调度器启动前调用内核 tick 处理函数。
 */
#define INCLUDE_xTaskGetSchedulerState           1

/* 编译 xTaskGetCurrentTaskHandle()：取得当前正在运行任务的句柄。 */
#define INCLUDE_xTaskGetCurrentTaskHandle        1

/* 编译 uxTaskGetStackHighWaterMark()：返回任务自创建以来最少剩余的栈空间。
 * 单位为 StackType_t；本芯片返回 100 表示约 400 字节，越小越接近栈边界。
 */
#define INCLUDE_uxTaskGetStackHighWaterMark       1

/* 编译 eTaskGetState()：查询任务的运行、就绪、阻塞、挂起等状态。
 * 返回值只是查询时的快照，不能依靠它替代任务之间的同步。
 */
#define INCLUDE_eTaskGetState                    1

/* -------------------- Cortex-M3 中断优先级 -------------------- */

/* NVIC 实际实现的优先级位数，由芯片头文件给出；STM32F103 为 4 位。
 * 保持 NVIC_PRIORITYGROUP_4，使用全部 4 位作为抢占优先级。
 */
#define configPRIO_BITS                          __NVIC_PRIO_BITS

/* 供 HAL/CMSIS 使用的未移位优先级编号：15 是当前最低中断优先级。
 * 再次注意：中断编号越小越优先，与任务优先级的数值方向相反。
 */
#define configLIBRARY_LOWEST_INTERRUPT_PRIORITY  15U

/* 允许调用内核 ...FromISR() API 的最高中断紧迫度，对应未移位编号 5。
 * 当前规则：NVIC 优先级 0～4 不能调用 FreeRTOS API；5～15 可调用适用的 ...FromISR() API。
 * 这是“哪些中断允许访问内核”的边界，不是中断始终能够立即响应的保证。
 * 中断中不能因优先级处于 5～15，就改用普通任务 API，例如 vTaskDelay()。
 */
#define configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY 5U

/* 内核中断优先级的寄存器编码：15 左移 4 位 = 0xF0。
 * ARM_CM3 端口将 PendSV、SysTick 设为最低优先级；不能把此移位值传给 HAL 优先级接口。
 */
#define configKERNEL_INTERRUPT_PRIORITY \
    (configLIBRARY_LOWEST_INTERRUPT_PRIORITY << (8U - configPRIO_BITS))

/* 内核临界区 BASEPRI 屏蔽阈值的编码：5 左移 4 位 = 0x50，不能设为 0。
 * 内核使用 BASEPRI 保护临界区时：
 *   优先级 0～4：不受此 BASEPRI 阈值屏蔽，仍可抢占，因此禁止调用 FreeRTOS API。
 *   优先级 5～15：暂时不能进入中断；若中断被挂起，解除屏蔽后可按条件响应。
 * 正常退出临界区并恢复屏蔽状态后，5～15 的中断可运行并调用适用的 ...FromISR() API。
 * “允许调用 API”与“临界区中暂时屏蔽”相互配合，避免中断访问内核修改到一半的数据。
 * 这里仅讨论 BASEPRI；应用使用 __disable_irq() 时会通过 PRIMASK 屏蔽全部可配置中断。
 */
#define configMAX_SYSCALL_INTERRUPT_PRIORITY \
    (configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY << (8U - configPRIO_BITS))

/* -------------------- 异常入口映射与断言 -------------------- */

/* 将官方端口函数名映射成启动向量表使用的名称。
 * 对应 FreeRTOS/portabl-GCC/port.c 中的汇编异常处理函数；应用不能再定义同名函数。
 */
#define vPortSVCHandler                          SVC_Handler
#define xPortPendSVHandler                       PendSV_Handler

/* 不将 xPortSysTickHandler 直接映射为 SysTick_Handler。
 * stm32f1xx_it.c 的 SysTick_Handler 需要先更新 HAL 时基，再按调度器状态调用内核。
 */

#ifdef __cplusplus
extern "C" {
#endif
/* 工程断言处理函数，实现在 Core/Src/freertos_hooks.c 中，记录出错文件和行号。
 * vApplicationAssert 是本工程自行选用的名称，不是官方强制要求的函数名。
 */
void vApplicationAssert(const char *file, uint32_t line);
#ifdef __cplusplus
}
#endif

/* configASSERT 是官方配置入口，具体故障响应策略由应用决定。
 * 本工程选择在表达式为假时记录位置并停机，便于调试优先级、异常入口等配置错误。
 * 这是 FreeRTOS 内核断言，独立于 HAL 的 USE_FULL_ASSERT 开关。
 */
#define configASSERT(expression) \
    do { if (!(expression)) { vApplicationAssert(__FILE__, __LINE__); } } while (0)

/* 当前共用时基要求每次 HAL_IncTick() 对应 1 ms，防止误改 tick 频率后时间失准。 */
#if configTICK_RATE_HZ != 1000U
#error "Shared HAL/FreeRTOS SysTick requires configTICK_RATE_HZ == 1000"
#endif

#endif /* FREERTOS_CONFIG_H */
