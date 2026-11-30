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
| 调度 | 抢占式调度，开启同优先级时间片，1 kHz tick |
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
│   ├── Inc/app_freertos.h       # 自定义应用接口和调试变量
│   └── Src/app_freertos.c       # 示例任务、调度启动和故障钩子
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

`Core/Inc/FreeRTOSConfig.h`、`Core/Inc/app_freertos.h`、`Core/Src/app_freertos.c` 和构建接入代码是本工程自定义内容。新的业务代码继续放在 `Core`，不要写入 `FreeRTOS` 目录。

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

`.vscode/tasks.json` 中的 `build`、`rebuild`、`flash`、`build and flash` 调用的是 EIDE。源码补全和编辑时诊断由工作区的 `cl.eide` 配置提供。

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

故障钩子记录错误后关闭中断并停机，可在 `FaultStop()` 设断点：

| `g_freertos_fault` | 含义 |
| --- | --- |
| 1 | 断言失败，位置见 `g_freertos_assert_file`、`g_freertos_assert_line` |
| 2 | RTOS 内存分配失败 |
| 3 | 任务栈溢出，任务句柄见 `g_freertos_failed_task` |
| 4 | 创建任务失败 |
| 5 | 调度器异常返回 |

## 7. 中断与 CubeMX 重新生成

当前 HAL 和 FreeRTOS 共用 1 kHz SysTick。工程保留 `SysTick_Handler()`：始终调用 `HAL_IncTick()`，调度器启动后再调用官方 `xPortSysTickHandler()`。后者负责推进内核节拍及按需请求任务切换。

SVC、PendSV 通过 `FreeRTOSConfig.h` 映射到官方 `port.c`，分别用于启动首个任务和上下文切换；应用不能再定义同名空处理函数。启动文件及官方端口内容保持原样。

保持 `NVIC_PRIORITYGROUP_4`。中断优先级编号越小越优先：0～4 不能调用 FreeRTOS API；5～15 可使用适用的 `...FromISR()` 接口，并会在内核使用 BASEPRI 保护临界区时暂缓响应。它与任务优先级的数值方向相反。

任务延时使用 `vTaskDelay()` 或 `xTaskDelayUntil()`。`HAL_Delay()` 会忙等；当前共用时基方案下不能直接调用 `HAL_SuspendTick()`、改变 HAL tick 频率或开启 tickless idle。动态切换系统时钟、独立暂停 HAL 时基或低功耗改造需要重新设计时基接入。

CubeMX 只管理时钟、芯片和外设。打开 `Freertos-Model-GCC.ioc`，重新生成前保持：

- 勾选保留用户代码（`ProjectManager.KeepUserCode=true`），保留 `main()` 的生成（`ProjectManager.NoMain=false`）。
- SYS 使用 Serial Wire 和 SysTick；不启用 CubeMX 自带的 FreeRTOS 中间件。
- NVIC 代码生成中，SVC、PendSV 的 `Generate IRQ handler` 关闭，SysTick 保持开启。
- 工程名为 `Freertos-Model-GCC`，输出到当前工程目录。

重新生成后检查：

1. `main.c` 的用户区域保留 `#include "app_freertos.h"` 和 `AppFreeRTOS_Start()`。
2. `stm32f1xx_it.c` 保留 SysTick 用户区域中的内核调用，没有重新生成 SVC/PendSV 空实现。
3. 根 `CMakeLists.txt` 保留 `add_subdirectory(cmake/freertos)`；自定义配置文件和任务源码仍在 `Core`。
4. EIDE 的源目录、包含目录及 heap 排除项正确；新增外设的头文件和源文件参与构建。
5. 重新构建并在板上观察计数、时钟和故障码。若 CubeMX 重新复制了未使用的 CMSIS 示例或库，按实际依赖清理。

## 8. 发布与验证范围

上传时保留源码、第三方许可证、`.ioc`、工作区、EIDE 配置、CMake 配置和调试示例。`build/`、个人 `launch.json`、`CMakeUserPresets.json` 及自动生成的 `RTE_Components.h` 已忽略；不要上传内核下载包、临时对照文件或旧构建缓存。

复制目录时 `.gitignore` 不会阻止资源管理器复制文件，应排除 `build/`。克隆会同时保留 `.git` 中的历史和远程地址；作为独立项目发布时，先确认 `git remote -v` 指向新仓库，再推送。

本模板已验证 EIDE Debug、CMake Debug 和 CMake Release 的编译链接，并检查 SVC、PendSV、SysTick 向量及单一 heap 编译范围。尚未完成硬件上的周期测量和 CubeMX 重新生成后的完整验证；更换配置后应重新构建并在开发板验证。

第三方许可分别保存在 [FreeRTOS/LICENSE.md](FreeRTOS/LICENSE.md)、[Drivers/CMSIS/LICENSE.txt](Drivers/CMSIS/LICENSE.txt)、[器件支持许可证](Drivers/CMSIS/Device/ST/STM32F1xx/LICENSE.txt) 和 [HAL 许可证](Drivers/STM32F1xx_HAL_Driver/LICENSE.txt)。使用和分发时保留原始版权及许可声明。
