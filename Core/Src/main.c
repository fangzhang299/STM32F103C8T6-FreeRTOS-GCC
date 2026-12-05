/* USER CODE BEGIN Header */
/**
 ******************************************************************************
 * @file           : main.c
 * @brief          : 初始化 HAL、系统时钟和外设，创建 FreeRTOS 任务并启动调度器
 ******************************************************************************
 * @attention
 *
 * Copyright (c) 2026 STMicroelectronics.
 * All rights reserved.
 *
 * This software is licensed under terms that can be found in the LICENSE file
 * in the root directory of this software component.
 * If no LICENSE file comes with this software, it is provided AS-IS.
 *
 * 上述版权与许可声明的中文说明（英文原文保留）：
 * 版权所有 (c) 2026 STMicroelectronics，保留所有权利。
 * 本软件的许可条款见本软件组件根目录中的 LICENSE 文件。
 * 如果未随附 LICENSE 文件，则本软件按“原样”提供。
 *
 * 本文件的代码放置顺序：
 * Includes：头文件；PTD：类型；PD/PM：宏；PV：变量；PFP：函数声明。
 * 区域 0 或 4：函数实现；main 的区域 2：应用初始化、创建任务和启动调度器。
 * 当前模板的周期业务放在任务循环中，不放在 main 的 while (1) 中。
 * 下文注释中的示例仅说明放置位置，不是已经加入工程的可执行代码。
 *
 ******************************************************************************
 */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
/* Includes（头文件）：在这里 #include 自己使用的模块头文件。
 * 当前 app_freertos.h 声明了示例的 AppFreeRTOS_Start()，并引入所需内核类型。
 * 新增业务可包含自己在 Core/Inc 下维护的 led_task.h 等头文件。
 * 这里不实现函数、不创建任务，也不要通过 #include 某个 .c 文件来调用它。
 *
 * CubeMX 根据固定的 USER CODE 标记保留用户代码，不要删除、改名或嵌套这些标记。
 * 开启“保留用户代码”后，用户区域可在重新生成时保留；区域外的注释仍可能被覆盖。
 */
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
/* PTD = Private Type Definitions（类型定义）：放 typedef、struct、enum 等类型。
 * 例如：typedef struct { GPIO_TypeDef *port; uint16_t pin; uint32_t periodMs; } LEDInfoTypeDef;
 * 这只是定义 LEDInfoTypeDef 类型；LEDInfoTypeDef led1Info 才是在定义变量，通常放 PV。
 * 写成 struct { ... } led1Info 则连变量一起创建了，不应误认为它也是 typedef。
 * 类型若要让多个 .c 文件共用，应放到 Core/Inc 中自己的头文件，并避免重复定义。
 * “Private”仅是生成器分类；本文件专用的变量、函数还应按需要使用 static。
 */
/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
/* PD = Private Defines（宏定义）：放常量型 #define，例如 APP_LED_PERIOD_MS 为 500U。
 * 常用于任务周期、数组容量、功能开关等；类型定义放 PTD，变量定义放 PV。
 * periodMs 这样的名称可明确单位为毫秒；FreeRTOS 延时需要用 pdMS_TO_TICKS() 换算。
 * CubeMX 已在 main.h 等文件生成的引脚宏不需要在这里重复定义。
 */
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */
/* PM = Private Macros（操作宏）：放带参数的计算宏或简单操作封装。
 * 例如：#define ARRAY_COUNT(a) (sizeof(a) / sizeof((a)[0]))，仅用于真正的数组。
 * 宏参数应正确加括号；复杂逻辑优先写成 static 函数，避免参数重复求值。
 * PD 与 PM 都是宏的用途分类，不是 C 语言强制区分的两种语法。
 */
/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
/* PV = Private Variables（文件作用域变量）：放任务句柄、结构体实例、队列句柄等。
 * 例如：static TaskHandle_t ledTaskHandle = NULL;
 * 若 PTD 已定义 LEDInfoTypeDef，可在这里定义 static LEDInfoTypeDef led1Info;
 * 变量只供本 .c 文件使用时加 static；跨文件访问需在头文件中 extern 声明，并只定义一次。
 *
 * 传给任务的结构体/缓冲区必须在任务使用期间一直有效，优先使用全局或 static 对象。
 * 不要把临时对象地址作为长期任务参数；本 Cortex-M 端口启动首个任务时会重置主栈，
 * main 的普通局部变量不适合继续被任务当作长期数据使用，static 局部对象则不在主栈上。
 * volatile 便于表达可能被异步修改的数据，但不能替代多任务访问所需的互斥或同步。
 */
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */
/* PFP = Private Function Prototypes（函数声明）：告诉编译器函数的名称、返回值和参数。
 * 例如：static void LEDTask(void *argument);
 * 声明以分号结束，不带函数体；对应实现放区域 0、区域 4 或自己维护的 .c 文件。
 * 任务函数需符合 void 函数名(void *参数) 的入口形式；普通函数按自己的接口声明。
 * 对外接口放模块头文件，本文件内部辅助函数通常声明为 static。
 */
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
/* 区域 0：main 之前的文件作用域代码，适合放任务函数和辅助函数的实现。
 * 例如在这里实现 LEDTask(void *argument)，函数内部使用 for (;;) 或 while (1) 处理业务。
 * 也可以把实现放在区域 4，或拆到自己的模块；同一个函数只实现一次。
 * 函数定义不能直接嵌套在 main 内部；main 中需要执行的是函数调用。
 * 当前两个计数任务的实现位于 Core/Src/app_freertos.c，不在此处重复实现。
 */
/* USER CODE END 0 */

/**
 * @brief  应用入口：按硬件初始化顺序完成准备，然后交由 FreeRTOS 调度任务。
 * @retval int，当前程序正常运行时不会退出 main。
 */
int main(void)
{

    /* USER CODE BEGIN 1 */
    /* 区域 1：放 main 初始化阶段使用的局部变量、纯数据准备等代码。
     * 例如保存 xTaskCreate() 返回结果的 BaseType_t 临时变量，不在这里定义任务函数。
     * 此时尚未 HAL_Init，且没有完成系统时钟和外设初始化，不要依赖 HAL_Delay 或外设通信。
     * 被任务长期引用的数据放 PV，或明确声明为 static；不要依赖 main 的普通局部变量。
     */
    /* USER CODE END 1 */

    /* MCU Configuration--------------------------------------------------------*/

    /* HAL 基础初始化：设置 Flash、NVIC 优先级分组、HAL 时基，并执行 MSP 基础初始化。
     * GPIO、串口、定时器等具体外设仍需要后面的 MX_xxx_Init()。
     */
    HAL_Init();

    /* USER CODE BEGIN Init */
    /* Init：HAL_Init() 之后、最终系统时钟配置之前的用户区域。
     * HAL 基础时基已经建立，但不能假设 CPU 已经是 72 MHz，也不能假设外设已配置好。
     * 只放确实需要在此阶段完成、且不依赖最终时钟和外设的准备；普通业务通常保持空白。
     */
    /* USER CODE END Init */

    /* 配置本工程的 HSE + PLL 时钟，将 HCLK 从启动阶段的频率切换到 72 MHz。 */
    SystemClock_Config();

    /* USER CODE BEGIN SysInit */
    /* SysInit：系统时钟已配置完成，此时 SystemCoreClock 应为 72000000。
     * 适合必须在外设初始化之前执行、且只依赖已稳定系统时钟的用户准备。
     * 下面的 MX_GPIO_Init() 尚未执行；调用 GPIO、UART 等业务前仍需完成相应初始化。
     */
    /* USER CODE END SysInit */

    /* 初始化 CubeMX 已启用的具体外设；新增 UART、TIM 等后，对应 MX_xxx_Init() 会在此生成。 */
    MX_GPIO_Init();
    /* USER CODE BEGIN 2 */
    /* 区域 2：外设初始化完成后的一次性应用入口，主要业务启动代码放这里。
     * 推荐顺序：自定义驱动/外设准备 -> 创建队列、互斥锁等 -> 创建任务 -> 启动调度器。
     * 依赖 HAL 超时或 HAL_Delay 的初始化尽量在创建 RTOS 对象之前完成，避免临界区影响时基。
     *
     * 当前 AppFreeRTOS_Start() 内部已经创建计数任务并调用 vTaskStartScheduler()，无需再调用一次。
     * 替换示例时，移除这个示例启动调用，再添加自己的 xTaskCreate() 和 vTaskStartScheduler()。
     * xTaskCreate() 的任务函数参数填写函数名，不加 ()；它会由调度器调用，不是在此直接运行。
     * 创建结果应检查是否为 pdPASS；任务栈深度以 32 位字为单位，不是字节。
     * 不在这里直接写无限业务循环，也不直接调用含无限循环的任务函数，否则后续启动无法执行。
     * 业务应使用 vTaskDelay()/xTaskDelayUntil() 等阻塞等待；HAL_Delay() 在任务中会忙等占用 CPU。
     * 更换示例任务时，按当前诊断配置保留独立的 freertos_hooks.c/.h 或提供等价实现。
     */
    AppFreeRTOS_Start();
    /* USER CODE END 2 */

    /* CubeMX 保留的主循环结构；当前启动接口设计为不返回，因此正常 FreeRTOS 运行不会到达此处。 */
    /* USER CODE BEGIN WHILE */
    /* 裸机程序可以在下面循环中轮询业务；本模板应在各任务的循环中编写周期业务。
     * 不要为了让这里执行而把 vTaskStartScheduler() 换成 vTaskEndScheduler()。
     */
    while (1)
    {
        /* USER CODE END WHILE */

        /* USER CODE BEGIN 3 */
        /* 区域 3：属于 main 的循环体，不属于任何 FreeRTOS 任务。
         * 当前默认流程到达不了这里，放在此处的 LED 闪烁等代码不会被正常调度执行。
         * 只有主动改成裸机流程或另行设计启动逻辑时，才在这里添加主循环业务。
         */
    }
    /* USER CODE END 3 */
}

/**
 * @brief 配置系统时钟；通常在 CubeMX 时钟树中调整，然后重新生成对应代码。
 * @retval 无。
 */
void SystemClock_Config(void)
{
    RCC_OscInitTypeDef RCC_OscInitStruct = {0};
    RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

    /** 设置振荡器和 PLL：本工程外部 HSE 为 8 MHz，预分频为 1，PLL 倍频为 9。
     * PLL 输出为 8 MHz / 1 * 9 = 72 MHz。下面保留 HSI 开启，不表示最终 CPU 使用 HSI。
     * 最终时钟源还要由后面的 SYSCLKSource 选择；失败时进入 Error_Handler()。
     */
    RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
    RCC_OscInitStruct.HSEState = RCC_HSE_ON;
    RCC_OscInitStruct.HSEPredivValue = RCC_HSE_PREDIV_DIV1;
    RCC_OscInitStruct.HSIState = RCC_HSI_ON;
    RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
    RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
    RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL9;
    if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
    {
        Error_Handler();
    }

    /** 选择 PLL 为系统时钟：AHB /1 得 HCLK 72 MHz，APB1 /2 得 36 MHz，APB2 /1 得 72 MHz。
     * HAL_RCC_ClockConfig() 成功后会更新 SystemCoreClock 并重新配置 HAL 时基。
     * FreeRTOS 随后按更新后的时钟计算节拍；不能只把 SystemCoreClock 变量手改成期望频率。
     */
    RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
    RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
    RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
    RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
    RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

    if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
    {
        Error_Handler();
    }
}

/* USER CODE BEGIN 4 */
/* 区域 4：main 和时钟函数之后的用户函数实现区，与区域 0 的用途相同。
 * 适合实现前面 PFP 声明的 static 辅助函数或任务函数；不要在 0、4 两处重复定义同一函数。
 * 模块增多后建议拆到 Core/Src 下的独立 .c 文件，由 Core/Inc 下的 .h 文件提供接口。
 * 外设中断入口放 stm32f1xx_it.c 的对应用户区域，不在这里复制 SVC、PendSV 等内核异常处理。
 */
/* USER CODE END 4 */

/**
 * @brief  初始化失败等错误的停机入口，可在此设置断点检查调用栈。
 * @retval 无，当前实现不返回。
 */
void Error_Handler(void)
{
    /* USER CODE BEGIN Error_Handler_Debug */
    /* Error_Handler_Debug：放错误记录、断点或确认可用的故障指示。
     * 它可能在时钟或外设尚未初始化成功时调用，因此不能假设 LED、串口等一定可用。
     * 当前策略是关闭可屏蔽中断并停在死循环；可在此查看调试器的调用堆栈定位来源。
     * 此后 SysTick 不再通过中断推进，不调用 HAL_Delay；也不在这里使用任务阻塞等待接口。
     * 若要调整复位、日志等策略，应在这个用户区域内按系统需求实现。
     */
    __disable_irq();
    while (1)
    {
    }
    /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
 * @brief  HAL 参数断言回调；仅定义 USE_FULL_ASSERT 时编译，用于定位 HAL 参数检查失败。
 * @param  file 触发断言的文件名。
 * @param  line 对应源文件行号。
 * @retval 无。
 */
void assert_failed(uint8_t *file, uint32_t line)
{
    /* USER CODE BEGIN 6 */
    /* 区域 6：HAL assert_param() 检查失败时的用户处理区，适合记录 file、line 或设置断点。
     * 当前函数只预留接口，没有主动停机；需要停机时，可按需求添加自己的处理。
     * printf 不是天然可用，必须先配置输出通道、重定向，并考虑当前外设是否已初始化。
     * HAL 的 USE_FULL_ASSERT 与 FreeRTOS 的 configASSERT 是两套检查；后者由 freertos_hooks.c 处理。
     */
    /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
