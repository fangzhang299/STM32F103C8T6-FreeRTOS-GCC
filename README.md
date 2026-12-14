# STM32F103C8T6 FreeRTOS GCC 模板

基于 STM32CubeMX、STM32 HAL 和 FreeRTOS 原生 API 的最小工程，使用 VS Code 的 Embedded IDE（EIDE）构建，也支持 CMake + Ninja。默认运行两个周期计数任务，通过调试器即可验证调度，无需 LED 或串口。

本项目从[普通 STM32 GCC 模板](https://github.com/fangzhang299/Initial-STM32CubeMX-STM32F103-Vscode-template)演进而来，作为独立的 FreeRTOS 模板维护。官方内核、自定义应用和构建集成分别存放，方便升级内核或替换业务任务。

## 1. 硬件与软件配置

| 项目 | 当前配置 |
| --- | --- |
| MCU | STM32F103C8T6，Cortex-M3，无硬件 FPU |
| 内存 | Flash 64 KB，RAM 20 KB |
| 时钟 | HSE 外部晶振 8 MHz，PLL ×9，HCLK 72 MHz |
| CubeMX 工程 | [Freertos-Model-GCC.ioc](Freertos-Model-GCC.ioc)，CubeMX 6.15.0 |
| HAL | STM32Cube FW_F1 V1.8.7 |
| 内核 | FreeRTOS Kernel V11.3.3，原生 API，GCC ARM_CM3 端口 |
| 调度 | 抢占式调度，开启同优先级时间片，默认 1 kHz tick |
| 时基 | TIM4 为 HAL 提供固定 1 ms 时基；SysTick 专供 FreeRTOS |
| 内存管理 | 默认 `heap_4.c`，RTOS 堆 10 KB；保留全部五种 heap 实现 |
| 示例任务 | 500 ms 计数任务，优先级 2；1000 ms 计数任务，优先级 1 |
| 调试接口 | ST-Link / SWD，PA13 为 SWDIO，PA14 为 SWCLK |
| 链接脚本 | [STM32F103XX_FLASH.ld](STM32F103XX_FLASH.ld) |
| 启动文件 | [startup_stm32f103xb.s](startup_stm32f103xb.s) |

使用其他开发板时，先核对实际晶振和供电；更换芯片时还需要匹配器件宏、启动文件、链接脚本和 FreeRTOS 移植端口。

## 2. 目录与文件来源

```text
Freertos-Model-GCC/
├── Core/
│   ├── Inc/FreeRTOSConfig.h      # 工程配置，逐项中文注释
│   ├── Inc/app_freertos.h       # 可替换示例的接口和计数变量
│   ├── Src/app_freertos.c       # 示例任务与调度启动
│   ├── Inc/freertos_hooks.h     # 独立故障诊断接口和状态
│   ├── Src/freertos_hooks.c     # 应用级断言和故障钩子
│   └── Src/stm32f1xx_hal_timebase_tim.c # CubeMX 生成的 TIM4 HAL 时基
├── FreeRTOS/                    # 仅包含未改动内容的官方文件
│   ├── Inc/                     # 内核头文件
│   ├── Src/                     # 内核源文件
│   ├── portabl-GCC/             # port.c、portmacro.h
│   ├── MemMang/                 # heap_1.c ～ heap_5.c
│   └── LICENSE.md
├── Drivers/
│   ├── CMSIS/Include/           # 内核与编译器支持头文件
│   ├── CMSIS/Device/            # STM32F103 器件头文件及许可证
│   └── STM32F1xx_HAL_Driver/    # 当前外设使用的 HAL/LL 文件
├── cmake/
│   ├── freertos/                # 自定义内核构建接入和来源说明
│   └── stm32cubemx/             # CubeMX 管理的构建文件
├── .eide/                       # EIDE 项目配置
├── .vscode/tasks.json           # EIDE 构建与烧录任务
├── .vscode/launch.example.json  # 可复制的 OpenOCD 调试示例
├── Freertos-Model-GCC.ioc
├── Freertos-Model-GCC.code-workspace
├── CMakeLists.txt
├── CMakePresets.json
├── startup_stm32f103xb.s
└── STM32F103XX_FLASH.ld
```

FreeRTOS 官方文件的内容没有修改，只调整了存放路径。版本、下载地址、归档 SHA-256 和原始路径映射见 [cmake/freertos/UPSTREAM.md](cmake/freertos/UPSTREAM.md)。

`Core/Inc/FreeRTOSConfig.h`、`app_freertos.c/.h`、`freertos_hooks.c/.h` 和构建接入代码是本工程自定义内容。新的业务代码继续放在 `Core`，不要写入 `FreeRTOS` 目录。

已移除当前工程未使用的 CMSIS DSP、NN、RTOS、RTOS2、Cortex-A 支持、重复 Core 头文件目录、预编译库、示例和测试。所需的 `CMSIS/Include`、STM32 器件支持及许可证保留；后续使用这些扩展组件时需按需引入。

## 3. 使用 EIDE 构建

准备 VS Code、Embedded IDE（`cl.eide`）、Arm GNU Toolchain。使用 ST-Link 烧录时还需要 STM32CubeProgrammer 及对应驱动；修改硬件配置时再使用 STM32CubeMX。

1. 从本仓库页面下载 ZIP，或使用本仓库的克隆地址获取代码，进入包含 `.ioc` 的工程根目录。
2. 在 VS Code 中选择“文件 → 从文件打开工作区”，打开 `Freertos-Model-GCC.code-workspace`。
3. 在 EIDE 面板确认项目为 `Model : Debug`，工具链为 GCC、CPU 为 Cortex-M3、无 FPU，链接脚本为 `STM32F103XX_FLASH.ld`。
4. 在 EIDE 用户设置中配置 `EIDE.ARM.GCC.InstallDirectory`；烧录使用的 `EIDE.STLink.ExePath` 指向本机 `STM32_Programmer_CLI.exe`。
5. 点击“构建”或“重新构建”，确认出现 `build successfully`。

内部构建目标名仍为 `Model`，因此输出名是 `Model.elf` 和 `Model.hex`。工程目录名、CubeMX 工程名与 GitHub 仓库名称不要求和这个目标名相同。

| 构建入口 | 产物 |
| --- | --- |
| EIDE Debug | `build/Debug/Model.elf`、`build/Debug/Model.hex` |
| CMake Debug | `build/cmake/Debug/Model.elf` |
| CMake Release | `build/cmake/Release/Model.elf` |

EIDE 源目录为 `Core/Src`、HAL 驱动源目录、`FreeRTOS/Src`、`FreeRTOS/portabl-GCC`、`FreeRTOS/MemMang`。启动文件通过 EIDE 虚拟文件列表单独加入；不要把整个 `Drivers` 作为源目录。

`.vscode/tasks.json` 中的 `build`、`rebuild`、`flash`、`build and flash` 调用的是 EIDE。使用 Microsoft C/C++ 扩展时，包含路径和芯片宏由工作区的 `cl.eide` 配置提供。

编辑器使用 Microsoft C/C++ + EIDE 的配置提供接口，无需手动维护编译数据库路径。在 VS Code 用户设置中启用 `C_Cpp.inlayHints.parameterNames.enabled`，并为 C/C++ 开启 `editor.inlayHints.enabled`，即可显示灰色参数名提示；该提示不写入源码，也不影响编译。

### 构建后段大小统计（Windows）

EIDE Debug 已在 `.eide/eide.yml` 的 `afterBuildTasks` 中启用“显示段大小”任务。构建完成后，任务使用 Windows PowerShell 和当前工具链的 `size.exe` 输出以下四列，单位均为字节：

```text
    text     data      bss    ._user_heap_stack
```

| 列名 | 统计内容 |
| --- | --- |
| `text` | `size` 汇总的代码和只读数据，通常包含 `.text`、`.rodata`、中断向量表等 |
| `data` | `size` 汇总的有初始内容的可写数据 |
| `bss` | ELF 中实际 `.bss` 段的大小，不包含单独列出的 `._user_heap_stack` |
| `._user_heap_stack` | 链接脚本中堆、主栈的最低空间预留，不代表运行时实际使用量 |

FreeRTOS 的 `ucHeap` 数组已经包含在 `.bss` 中，统计 RAM 时不要重复相加。这里的 `bss` 与 `size` 默认一行汇总中的同名列口径不同，默认汇总可能包含 `._user_heap_stack` 等其他段。

任务通过 `${ToolchainRoot}`、`${CompilerPrefix}`、`${OutDir}` 和 `${ProjectName}` 定位工具及 ELF，无需填写个人绝对路径。需要调整或关闭时，在 EIDE 的“构建配置 → 构建器选项 → 用户任务 → 构建后任务”中编辑“显示段大小”，并保存配置。

## 4. 使用 CMake 构建

安装 CMake 3.22 或更高版本、Ninja 和 Arm GNU Toolchain，并确保 `cmake`、`ninja`、`arm-none-eabi-gcc` 可在终端中调用。在工程根目录运行：

```powershell
cmake --preset Debug
cmake --build --preset Debug

cmake --preset Release
cmake --build --preset Release
```

CMake 与 EIDE 使用不同输出目录，避免缓存和固件互相覆盖。CMake 当前生成 ELF，EIDE 额外生成 HEX。

新增自定义源码时，同步维护 EIDE 和 CMake 的编译范围。FreeRTOS 接入位于 `cmake/freertos/CMakeLists.txt`，通过根 `CMakeLists.txt` 的 `add_subdirectory(cmake/freertos)` 加载，不写入 CubeMX 管理的构建文件。

### 链接后段大小统计（Windows）

根 `CMakeLists.txt` 已在 Windows 构建主机上为 `Model` 配置 `POST_BUILD` 命令，Debug、Release 链接完成后都会输出以下四列，单位和统计口径与上面的 EIDE 段大小统计一致：

```text
    text     data      bss    ._user_heap_stack
```

其中 `bss` 是 ELF 中实际 `.bss` 段的大小，`._user_heap_stack` 为单独列出的链接脚本最低堆栈预留。FreeRTOS 堆数组已包含在 `.bss` 内，不重复统计。

配置时从当前编译器目录查找 `arm-none-eabi-size`，并将内嵌的 PowerShell 命令编码为 `-EncodedCommand` 参数，避免 Windows/Ninja 链接后命令的多层引号冲突。ELF 路径由 `$<TARGET_FILE:Model>` 自动提供，无需个人绝对路径或额外的 `.ps1` 文件。其他构建主机跳过此打印步骤。

修改配置后先重新运行对应的 `cmake --preset Debug` 或 `cmake --preset Release`。统计只在实际执行链接时打印；增量构建提示 `ninja: no work to do` 时不会重复打印。

## 5. 烧录、调试与预期现象

### 烧录

给开发板供电，ST-Link 的 SWDIO、SWCLK、GND 分别连接 PA13、PA14、GND；按探针定义连接目标电压参考，需要复位连接时再接 NRST。BOOT0 保持为 0。

在 EIDE 中选择 ST-Link / SWD，Flash 起始地址为 `0x08000000`。构建成功后，使用“烧录”或“构建并烧录”写入 `build/Debug/Model.hex`。

### VS Code 调试

安装并启用 Cortex-Debug（`marus25.cortex-debug`），准备 OpenOCD 和工具链中的 `arm-none-eabi-gdb`。示例使用 ST-Link + OpenOCD，要求工具能从 PATH 找到；也可在本地调试配置中指定本机路径。

首次使用且没有 `.vscode/launch.json` 时，复制示例：

```powershell
Copy-Item .vscode/launch.example.json .vscode/launch.json
```

已有本地调试配置时保留原配置，核对 ELF 路径即可。`launch.json` 包含个人工具设置，已加入忽略规则；`launch.example.json` 随仓库提供，不包含本机绝对路径。

1. 先通过 EIDE 完成 Debug 构建；示例配置没有设置自动构建任务。
2. 按 `Ctrl+Shift+D` 打开“运行和调试”，选择 OpenOCD 的 STM32F103 配置，按 `F5` 启动。启动配置会加载 ELF，连接成功后停在 `main()`。
3. 在“监视 / WATCH”中点击 `+`，添加下表中的变量。
4. 按 `F5` 继续运行约 10 秒，再点击暂停，观察计数。普通 Watch 在暂停时更新，运行期间不刷新并不表示任务停止。
5. 如需单步观察，在 `Core/Src/app_freertos.c` 的 `++(*config->counter);` 行左侧设置断点。两个任务共用这个函数，可查看 `config->period` 区分任务。

| 监视变量 | 正常现象 |
| --- | --- |
| `g_freertos_counter_500ms` | 每 500 ms 加 1，运行约 10 秒后约为 20 |
| `g_freertos_counter_1000ms` | 每 1000 ms 加 1，运行约 10 秒后约为 10 |
| `g_freertos_fault` | 保持为 0 |
| `SystemCoreClock` | 时钟初始化后为 `72000000` |

复位及 `main()` 开头时，`SystemCoreClock` 初值为 `8000000`；`HAL_RCC_ClockConfig()` 完成 PLL 配置后会自动更新该变量，无需手动修改初值。周期边界处暂停时，计数可能相差一次。

常用操作：`F5` 继续、`F10` 单步跳过、`F11` 单步进入、`Shift+F5` 停止。`AppFreeRTOS_Start()` 正常运行不会返回；观察任务时，在任务中设置断点并继续运行。

连接失败时检查板卡供电、SWD 接线、驱动、工具路径及是否有其他程序占用 ST-Link。当前没有配置 LED 或串口输出。

## 6. 扩展任务与选择内存方案

`main()` 完成 HAL、系统时钟和 GPIO 初始化后，在 `USER CODE BEGIN 2` 中调用 `AppFreeRTOS_Start()`，创建两个任务并启动调度器。业务逻辑应放入任务，不放在 `main()` 中调度器启动之后的循环里。

### 替换或删除示例任务

`app_freertos.c/.h` 只承载可替换的计数示例。替换成 LED 等业务任务时：

1. 在 `main.c` 用户区域移除示例头文件和 `AppFreeRTOS_Start()` 调用，改为创建自己的任务并调用 `vTaskStartScheduler()`。
2. 删除或从 EIDE 构建中排除 `Core/Src/app_freertos.c`，同时在 `cmake/freertos/CMakeLists.txt` 中移除它的源文件项；示例头文件也可删除。
3. 保持当前诊断配置时，保留 `freertos_hooks.c/.h` 的编译与包含路径；也可以替换为你自己的同接口实现。它们不依赖示例文件。CMake 的 hooks 源文件项与示例项分别列出，EIDE 通过 `Core/Src` 扫描钩子文件。

### 可选诊断与应用故障钩子

以下检查是本模板主动开启的可选诊断，并非运行 FreeRTOS 的必备条件。官方内核负责检查并调用应用接口；应用决定如何记录、停机或采用其他故障响应策略，因此具体处理函数不写入官方内核文件。

| 官方配置入口 | 本模板当前设置 | 需要由应用提供的处理 |
| --- | --- | --- |
| `configASSERT(expression)` | 表达式为假时调用 `vApplicationAssert()` | 此函数名由本工程自行选用，不是官方固定 API；也可把处理直接写在宏中或调用其他函数 |
| `configUSE_MALLOC_FAILED_HOOK` | `1`，启用 RTOS 分配失败钩子 | `vApplicationMallocFailedHook()`，这是官方约定的回调名称 |
| `configCHECK_FOR_STACK_OVERFLOW` | `2`，启用任务栈检查 | `vApplicationStackOverflowHook()`，这是官方约定的回调名称 |

当前实现独立存放在 [Core/Src/freertos_hooks.c](Core/Src/freertos_hooks.c)，诊断状态和停机接口声明在 [Core/Inc/freertos_hooks.h](Core/Inc/freertos_hooks.h)。它们属于工程支持代码，和可删除的 `app_freertos.c/.h` 示例分开维护。

未启用某项检查、且代码不再引用相应函数时，无需实现那个钩子。有些移植教程未单独编写这些函数，是因为没有开启对应配置，或已由配置宏、生成代码、其他源文件提供实现。不能只删除仍被当前配置引用的函数，否则即使运行时没有发生故障，链接阶段也会报 `undefined reference`。

开发和调试阶段建议保留这些检查，便于定位中断优先级或参数使用错误、内存不足和任务栈不足；它们会增加代码量和运行开销，后续可按项目资源和诊断需求取舍。关闭断言时还要同步检查 `configCHECK_HANDLER_INSTALLATION` 等依赖项。

如果要移除整个 `freertos_hooks` 模块，除了调整检查配置，还需要清除剩余的头文件依赖和函数调用：当前默认示例在创建任务失败或调度器异常返回时，也会调用本工程的 `AppFreeRTOS_FaultStop()`。删除或替换示例与选择是否保留诊断功能，是两个可以独立进行的操作。

### 任务栈与内存管理

`Core/Inc/FreeRTOSConfig.h` 各参数已有中文注释。当前两个任务各分配 256 个栈单位，即 1024 字节；空闲任务为 128 个单位，软件定时器任务为 256 个单位。栈深度以 `StackType_t` 为单位，Cortex-M3 每单位 4 字节。

10 KB RTOS 堆供任务栈、控制块、队列和定时器对象共同使用。链接脚本中的 `_Min_Heap_Size` 属于 C 库堆预留，与 RTOS 堆不同。新增任务后可检查 `xPortGetFreeHeapSize()`、`xPortGetMinimumEverFreeHeapSize()` 和 `uxTaskGetStackHighWaterMark()`。

`FreeRTOS/MemMang` 包含全部五种方案，但每次只能编译一种，否则会出现同名函数重复定义：

| 方案 | 特点 |
| --- | --- |
| `heap_1.c` | 只分配，不支持释放 |
| `heap_2.c` | 支持释放，不合并相邻空闲块 |
| `heap_3.c` | 包装 C 库 `malloc/free`，需要配置 C 库堆并评估重入和锁 |
| `heap_4.c` | 支持释放和相邻空闲块合并，当前默认方案 |
| `heap_5.c` | 支持不连续内存区域，首次动态分配前必须调用 `vPortDefineHeapRegions()` |

切换时同时修改 `cmake/freertos/CMakeLists.txt` 中唯一的 `MemMang/heap_N.c` 和 `.eide/eide.yml` 中的四个 heap 排除项。`heap_3`、`heap_5` 还需要完成相应内存配置，不能只替换文件名。

### 当前故障码与定位方法

本模板的故障策略是记录错误后关闭中断并停机，可在 `freertos_hooks.c` 的 `AppFreeRTOS_FaultStop()` 设断点。下面的故障码是本工程自定义值，不是 FreeRTOS 官方错误码：

| `g_freertos_fault` | 含义 |
| --- | --- |
| 1 | 断言失败，位置见 `g_freertos_assert_file`、`g_freertos_assert_line` |
| 2 | RTOS 内存分配失败 |
| 3 | 任务栈溢出，任务句柄见 `g_freertos_failed_task` |
| 4 | 创建任务失败 |
| 5 | 调度器异常返回 |

## 7. 独立时基、中断与 CubeMX 重新生成

HAL 和 FreeRTOS 使用独立时基：

| 时基 | 中断处理 | 频率与用途 |
| --- | --- | --- |
| TIM4 | `TIM4_IRQHandler()` → `HAL_TIM_IRQHandler(&htim4)` → `HAL_TIM_PeriodElapsedCallback()` → `HAL_IncTick()` | 固定 1 kHz，为 HAL 毫秒计时、延时和驱动超时判断提供时基 |
| SysTick | `SysTick_Handler()` → 调度器启动后调用 `xPortSysTickHandler()` | 由 `configTICK_RATE_HZ` 决定，默认 1 kHz，负责内核节拍、任务超时和按需请求任务切换 |

TIM4 已预留给 HAL，不占用 GPIO，但业务代码不能再修改它的分频、周期或运行状态来实现 PWM、编码器等功能。时基实现在 [Core/Src/stm32f1xx_hal_timebase_tim.c](Core/Src/stm32f1xx_hal_timebase_tim.c)：`HAL_Init()` 阶段即启动 TIM4，系统时钟配置完成后由 HAL 重新计算分频。当前 APB1 为 36 MHz，TIM4 时钟为 72 MHz，分频到 1 MHz 后每 1000 次计数产生一次更新中断。不要在 `main()` 中再额外初始化或启动另一套 TIM4 配置。

`HAL_IncTick()` 只在 `main.c` 的 TIM4 周期回调中调用，并检查 `htim->Instance == TIM4`；SysTick 中不再调用它，避免重复累计。增加其他定时器业务时扩展现有周期回调，不要重复定义同名函数。

SVC、PendSV 通过 `FreeRTOSConfig.h` 映射到官方 `port.c`，分别用于启动首个任务和上下文切换；应用不能再定义同名空处理函数。启动文件及官方端口内容保持原样。

保持 `NVIC_PRIORITYGROUP_4`，TIM4 抢占优先级为 4、子优先级为 0，`TICK_INT_PRIORITY` 同样为 4；SysTick 和 PendSV 优先级为 15。中断优先级编号越小越优先：按当前 FreeRTOS 配置，0～4 不能调用 FreeRTOS API；5～15 可使用适用的 `...FromISR()` 接口，并会在内核使用 BASEPRI 保护临界区时暂缓响应。TIM4 中断只维护 HAL 时间，可在这些常规临界区内运行，但仍受全局关中断影响。

任务等待使用 `vTaskDelay()` 或 `xTaskDelayUntil()`，毫秒通过 `pdMS_TO_TICKS()` 换算。`HAL_Delay()` 仍会忙等，分离时基不会使它变成任务阻塞接口。`configTICK_RATE_HZ` 可独立调整，例如 100 Hz 对应每 tick 10 ms，而 HAL 仍每 1 ms 累计一次。降低节拍频率时检查短延时是否被换算成 0 tick，并重新评估等待时间分辨率。

`HAL_SuspendTick()`、`HAL_ResumeTick()` 现在仅控制 TIM4 更新中断，不会停止 FreeRTOS 的 SysTick；HAL 暂停期间不能依赖 HAL 延时和超时，恢复后也不会自动补回暂停期间的全部时间。当前生成实现固定为 1 ms 时基，不使用 `HAL_SetTickFreq()` 动态修改 HAL tick 频率。`configUSE_TICKLESS_IDLE` 保持 0；开启低功耗前仍需处理 TIM4 在不同休眠模式下的运行和时间补偿，不能仅凭时基分离就直接启用。

CubeMX 只管理时钟、芯片和外设。打开 `Freertos-Model-GCC.ioc`，重新生成前保持：

- 勾选保留用户代码（`ProjectManager.KeepUserCode=true`），保留 `main()` 的生成（`ProjectManager.NoMain=false`）。
- SYS 的 Debug 使用 Serial Wire，Timebase Source 选择 TIM4；不启用 CubeMX 自带的 FreeRTOS 中间件。
- NVIC 使用 `NVIC_PRIORITYGROUP_4`；TIM4 中断启用，抢占优先级为 4、子优先级为 0。
- NVIC 代码生成中，SVC、PendSV 的 `Generate IRQ handler` 关闭，SysTick 和 TIM4 保持开启。
- 工程名为 `Freertos-Model-GCC`，输出到当前工程目录。

重新生成后检查：

1. `main.c` 的用户区域保留 `#include "app_freertos.h"` 和 `AppFreeRTOS_Start()`，TIM4 周期回调中仅累计一次 HAL tick。
2. `stm32f1xx_it.c` 的 SysTick 用户区域保留内核调用和启动状态检查，不含 `HAL_IncTick()`，也没有重新生成 SVC/PendSV 空实现。
3. `TIM4_IRQHandler()` 调用 `HAL_TIM_IRQHandler(&htim4)`；`HAL_TIM_MODULE_ENABLED` 已启用，`TICK_INT_PRIORITY` 为 4。
4. 根 `CMakeLists.txt` 保留 `add_subdirectory(cmake/freertos)`；自定义配置文件和任务源码仍在 `Core`。
5. CMake 和 EIDE 均编译 TIM4 时基文件及 HAL TIM/TIM EX 驱动，保持单一 heap，排除 HAL 驱动目录中的 `*_template.c` 示例。
6. 重新检查本节说明及自定义注释，CubeMX 用户区域外的修改可能被覆盖。

板上验证时，先确认调度器启动前 HAL 时间递增，再观察两个任务的 500 ms、1000 ms 周期及故障码。分别使用 1000 Hz 和 100 Hz 构建并烧录：每实际经过约 1 秒，HAL 时间应增加约 1000 ms，而 FreeRTOS tick 分别增加约 1000 和 100；两个示例任务的实际周期应基本保持不变。验证完成后恢复模板默认 1000 Hz。准确周期应使用测量引脚和逻辑分析仪等外部时基确认，避免调试暂停干扰测量。

## 8. 发布与验证范围

上传时保留源码、第三方许可证、`.ioc`、工作区、EIDE 配置、CMake 配置和调试示例。`build/`、个人 `launch.json`、`CMakeUserPresets.json` 及自动生成的 `RTE_Components.h` 已忽略；不要上传内核下载包、临时对照文件或旧构建缓存。

复制目录时 `.gitignore` 不会阻止资源管理器复制文件，应排除 `build/`。克隆会同时保留 `.git` 中的历史和远程地址；作为独立项目发布时，先确认 `git remote -v` 指向新仓库，再推送。

当前时基分离版本已通过默认 1000 Hz 配置下的 CMake Debug、Release 构建，并使用 Arm GNU Toolchain 完成独立 100 Hz 配置的全量编译链接（开启 -Wall、-Werror）。三个固件的 SVC、PendSV、SysTick、TIM4 中断向量及 HAL 时基覆盖函数均已检查，构建范围只包含 heap_4.c。100 Hz 验证配置和固件位于 build/timebase-validation/tick100，不修改工程默认 1000 Hz 配置。EIDE 构建、硬件周期测量和 CubeMX 再次生成后的完整验证仍需复验。

第三方许可分别保存在 [FreeRTOS/LICENSE.md](FreeRTOS/LICENSE.md)、[Drivers/CMSIS/LICENSE.txt](Drivers/CMSIS/LICENSE.txt)、[器件支持许可证](Drivers/CMSIS/Device/ST/STM32F1xx/LICENSE.txt) 和 [HAL 许可证](Drivers/STM32F1xx_HAL_Driver/LICENSE.txt)。使用和分发时保留原始版权及许可声明。
