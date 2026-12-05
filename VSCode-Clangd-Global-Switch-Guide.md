# VS Code 全局切换到 clangd：配置、验收、工作区差异与回退

核对日期：2026-12-01。

本指南供以后手动操作参考。创建本文档不会安装扩展、切换语言服务或修改当前编辑器设置。当前仍以 Microsoft C/C++ + EIDE 为原组合。

配置项按 LLVM clangd 扩展 0.6.0、clangd 23.1.0 核对；当前工程为 EIDE 3.27.2、GCC、STM32F103C8T6。更换版本或工具链后，按下面的检查点确认实际路径和结果。

目标是让选定 VS Code 配置档中的 C/C++ 项目使用 clangd，获得函数参数占位、Tab 跳转和灰色参数名提示。EIDE、GCC、CMake、烧录和调试工具继续承担原来的工作。

## 1. 先理解“全局”的范围

| 设置位置或操作 | 生效范围 | 用途 |
| --- | --- | --- |
| 用户设置 JSON | 当前 VS Code 配置档中的所有工作区 | 全局语言服务、补全和编辑器行为 |
| 工作区设置 JSON | 当前工作区 | 为某个工程覆盖用户设置 |
| 多根工作区中的文件夹设置 | 对应文件夹 | 更具体的项目设置 |
| 工程根目录 `.clangd` | 该目录下的源码 | 本项目的编译数据库位置、提示样式 |
| 安装或启用扩展 | 受当前配置档及工作区启用状态影响 | 决定哪个扩展实际运行 |

“全局切换”不等于只改一次就能让所有架构的项目零配置：功能可以全局开启，但每个工程仍需要提供真实的编译器、头文件目录、宏和目标架构。clangd 不读取 Microsoft C/C++ 的 `C_Cpp.default.configurationProvider` 接口；原来的 `cl.eide` 设置可以保留供以后恢复，但不能替代 clangd 的项目编译信息。

本机有默认、`STM32`、`C/C++` 等配置档。只在准备切换的配置档内执行下面的用户设置和扩展操作；不需要切换的 `STMCubeIDE` 配置档保持不动。配置档之间不要假设会自动同步安装状态和用户设置。

本指南不创建 `%LOCALAPPDATA%/clangd/config.yaml`。那是 clangd 的共享用户配置，其他使用 clangd 的程序也可能读取；这里把项目配置放在项目 `.clangd` 中，便于控制范围。配置文件的作用域和优先级见 [clangd 官方说明](https://clangd.llvm.org/config#files)。

如果这个共享用户配置原本就存在，也要检查其中是否关闭了补全或 inlay hints：clangd 用户配置的优先级高于项目配置。保留其他程序的既有规则，针对冲突项处理，不要直接清空整个文件。

## 2. 备份原配置

1. 打开准备试用的 VS Code 配置档和工程，保存正在编辑的文件。
2. 按 `Ctrl+Shift+P`，执行 `Preferences: Open User Settings (JSON)`，把当前内容另存一份到工程之外。
3. 执行 `Preferences: Open Workspace Settings (JSON)`，备份当前工作区设置。
4. 如果工程已有 `.clangd` 或 `.vscode/settings.json`，也备份它们；已有项目规则需要合并，不能整份覆盖。
5. 记下扩展的启用状态，特别是 Microsoft C/C++、LLVM clangd 和 STM32Cube clangd。

本文的 JSON 示例是需要合并的配置对象。已有的其他设置保留，同一个键只保留一个最终值；已有 `[c]`、`[cpp]` 对象时把相应字段合并进去。

## 3. 安装扩展与完整语言服务器

### 3.1 安装 LLVM 官方扩展

按 `Ctrl+Shift+X`，搜索并安装扩展 ID：

```text
llvm-vs-code-extensions.vscode-clangd
```

全局使用时，在本次准备切换的配置档内启用它。以后在另一个配置档中使用，需要检查那个配置档是否也安装、启用了它。[VS Code 扩展管理说明](https://code.visualstudio.com/docs/configure/extensions/extension-marketplace)

### 3.2 下载语言服务器

按 `Ctrl+Shift+P`，执行：

```text
clangd: Download language server
```

按提示下载官方稳定版。扩展与 `clangd.exe` 是两部分，安装扩展并不代表语言服务器已准备好。手动下载也可以使用 [clangd 官方发行包](https://github.com/clangd/clangd/releases)，但要完整解压，保留包内的 `bin`、`lib` 等目录。

在扩展设置中搜索 `clangd.path`，确认指向本次下载的、实际存在的 `clangd.exe`。扩展下载流程通常会配置路径；若没有，手动填入实际完整路径。不要将旧的待清理目录或单独一个残留 EXE 当成完整安装。

可在 PowerShell 中核对版本。下面先把引号内的占位文字替换为刚才查看到的实际完整路径：

```powershell
$clangdExe = '替换为本次安装的 clangd.exe 完整路径'
Test-Path -LiteralPath $clangdExe
& $clangdExe --version
```

`Test-Path` 应为 `True`，第二条应能输出版本。本指南的 `Completion.ArgumentLists` 配置使用较新的 clangd 配置选项，按 23.1.0 验证；旧版本若提示不认识该项，应先升级。

## 4. 先生成项目的真实编译数据库

### EIDE 工程

用 EIDE 完成一次构建，确认出现 `build successfully`，然后找到：

```text
build/Debug/compile_commands.json
```

当前工程的数据库包含 `Core/Inc`、FreeRTOS、HAL、CMSIS 的头文件路径，以及 `USE_HAL_DRIVER`、`STM32F103xB` 等宏。若你改过 EIDE 的输出目录或配置名，以实际生成位置为准。

### CMake 工程

本模板已经设置 `CMAKE_EXPORT_COMPILE_COMMANDS`。在工程根目录运行：

```powershell
cmake --preset Debug
cmake --build --preset Debug
```

当前数据库在：

```text
build/cmake/Debug/compile_commands.json
```

其他 CMake 工程需要先启用：

```cmake
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
```

使用 Ninja 或 Makefile 等支持数据库导出的生成器；不能假设所有 CMake 生成器都会生成此文件。[clangd 项目配置说明](https://clangd.llvm.org/installation.html#project-setup)

### 检查数据库是否属于当前工程

打开生成的 JSON，检查其中一个 `main.c` 条目：

- `file` 应指向当前工程的源码，不是之前复制的另一个工程。
- `directory` 应属于当前构建环境。
- `command` 或 `arguments` 应包含正确编译器、包含目录和宏。
- STM32 工程应使用 ARM GCC 和对应芯片宏；普通 PC 工程应使用自己的编译参数。

数据库由构建工具生成，不手动维护它的内容。复制工程后如果里面仍有旧目录，重新构建生成。

## 5. 为每个项目接上数据库

在工程根目录，即 `.ioc`、`CMakeLists.txt` 所在位置，新建名为 `.clangd` 的文件。它不放在 `.vscode` 内，也没有 `.txt` 后缀。

当前 EIDE 工程使用：

```yaml
CompileFlags:
  CompilationDatabase: build/Debug

Completion:
  ArgumentLists: FullPlaceholders
  HeaderInsertion: Never

InlayHints:
  Enabled: true
  ParameterNames: true
  DeducedTypes: false
  Designators: false
```

| 项目 | 含义 |
| --- | --- |
| `CompilationDatabase` | `compile_commands.json` 所在的目录，路径相对于 `.clangd` |
| `FullPlaceholders` | 函数补全包含可选中、可跳转的参数占位 |
| `HeaderInsertion: Never` | 补全时不自动增加 `#include` |
| `ParameterNames: true` | 开启实际参数旁的名称提示 |
| `DeducedTypes: false` | 关闭额外的推导类型提示 |
| `Designators: false` | 关闭聚合初始化的额外字段提示 |

如果主要使用 CMake，将 `CompilationDatabase` 改为 `build/cmake/Debug`；Release 或其他构建目录也按实际位置填写。填写目录，不是 `compile_commands.json` 的完整文件名。参数占位及提示选项见 [clangd 配置文档](https://clangd.llvm.org/config#completion)。

在 EIDE 工程的工作区设置中增加下面这一项，以保留这份手工管理、可移植的项目配置，避免 EIDE 自动重写它：

```json
{
    "EIDE.Option.EnableClangdConfigGenerator": false
}
```

这是一项项目设置，不需要在所有项目中全局关闭生成器。当前工程通过 `Freertos-Model-GCC.code-workspace` 打开时，合并到其 `settings` 对象里。只打开普通文件夹时，工作区设置一般保存到 `.vscode/settings.json`。

## 6. 在用户设置中全局切换语言服务

先完成前面的数据库准备，再执行 `Preferences: Open User Settings (JSON)`，合并下面的配置：

```json
{
    "C_Cpp.intelliSenseEngine": "disabled",
    "clangd.enable": true,
    "clangd.enableCodeCompletion": true,
    "clangd.arguments": [
        "--enable-config",
        "--background-index",
        "--completion-style=detailed",
        "--header-insertion=never",
        "--function-arg-placeholders=1"
    ],
    "[c]": {
        "editor.inlayHints.enabled": "on",
        "editor.parameterHints.enabled": true,
        "editor.tabCompletion": "on",
        "editor.suggest.showSnippets": true,
        "editor.suggest.snippetsPreventQuickSuggestions": false
    },
    "[cpp]": {
        "editor.inlayHints.enabled": "on",
        "editor.parameterHints.enabled": true,
        "editor.tabCompletion": "on",
        "editor.suggest.showSnippets": true,
        "editor.suggest.snippetsPreventQuickSuggestions": false
    }
}
```

保留下载器已填好的 `clangd.path`。只关闭 Microsoft C/C++ 的 IntelliSense，不禁用或卸载整个 C/C++ 扩展，这样可继续保留其调试功能。EIDE、Cortex-Debug、GCC、OpenOCD 和 ST-Link 工具不因此更换。

如果本配置档还启用了 STM32Cube clangd，并且它也在当前工程提供补全，为避免与 LLVM clangd 重复运行，可在本次要切换的配置档用户设置中加入：

```json
{
    "stm32cube-ide-clangd.enable": false
}
```

这条只适用于已安装该扩展的配置档。不要把这里的用户设置复制到你希望保留原状的 `STMCubeIDE` 配置档。

不要添加全局 `--target=x86_64...`、全局 ARM 架构、`-DSTM32...`，也不要把某一个 GCC 版本的整套系统头文件目录写成所有项目的默认值。真实编译参数应来自各自数据库。

### 6.1 允许查询真实 GCC 的系统头文件

对于本机的 ARM GCC 和 MinGW GCC，建议在上面同一个 `clangd.arguments` 数组中再加一个 `--query-driver` 参数。下面四个路径在编写本文时均已检查存在：

```json
{
    "clangd.arguments": [
        "--enable-config",
        "--background-index",
        "--completion-style=detailed",
        "--header-insertion=never",
        "--function-arg-placeholders=1",
        "--query-driver=C:/Users/Fang  Zhang/.eide/tools/gcc_arm/bin/arm-none-eabi-gcc.exe,C:/Users/Fang  Zhang/.eide/tools/gcc_arm/bin/arm-none-eabi-g++.exe,C:/Program Files/msys64/mingw64/bin/gcc.exe,C:/Program Files/msys64/mingw64/bin/g++.exe"
    ]
}
```

这是替换上一步的同名数组，不是在同一个 JSON 对象里增加第二个 `clangd.arguments`。更换电脑、移动工具链或使用其他编译器后，按实际路径调整。

`--query-driver` 是允许 clangd 向列出的可信编译器查询系统头文件和目标信息。实际选择哪一个编译器仍由当前源码的编译数据库决定；列出 ARM GCC 不会把普通 PC 项目编译成 ARM。它也不会替你安装 GCC 的标准库。[系统头文件与 query-driver 说明](https://clangd.llvm.org/guides/system-headers#query-driver)

## 7. 清除会覆盖用户设置的旧工作区选项

打开 `Preferences: Open Workspace Settings (JSON)`，检查是否存在：

- `C_Cpp.intelliSenseEngine` 被显式设为 `default`：会让当前工程继续启动微软解析器，与全局切换冲突。
- 旧的 `clangd.arguments`：会覆盖用户设置中的整个数组，不会自动合并，可能使 `--query-driver` 丢失。
- `clangd.enable: false` 或 clangd 扩展被“禁用（工作区）”：会阻止当前工程启用 clangd。
- `[c]`、`[cpp]` 中有关闭 inlay hints 的值：需要一起检查。

按照所需模式移除或合并这些覆盖项，不删除其他工作区设置。`C_Cpp.default.configurationProvider: cl.eide` 可以保留供以后恢复，但不能期望 clangd 从中获得头文件路径。

## 8. 重载并逐项验收

1. 保存文件，执行 `Developer: Reload Window`。其他准备使用全局配置的已打开 VS Code 窗口也要重载。
2. 打开 `.c` 或 `.cpp`，在“输出”面板选择 LLVM clangd 对应的输出通道。
3. 确认服务器正常启动，使用的是刚安装的路径。等待首次语法分析和索引完成。
4. 在 STM32 文件中悬停 `GPIOA`、`HAL_GPIO_WritePin`，确认可识别；按 `F12` 应能跳转到正确的芯片或 HAL 定义。
5. 在函数体内临时输入 `HAL_GPIO_Wri`，触发补全并选中函数，按 `Tab` 接受。应出现函数参数占位，首个参数被选中；`Tab` 跳到下一项，`Shift+Tab` 返回上一项。
6. 将占位替换成实际参数，观察灰色参数名。名称显而易见时 clangd 可能省略部分提示，不要求每个参数都重复显示名字。
7. 撤销临时测试行，避免改变实际业务。补全和提示测试不需要烧录开发板。
8. 用原来的 EIDE 或 CMake 再构建一次，确认实际编译仍正常。

参数占位可能显示为 `int arg` 等“类型 + 名称”，那是待替换文本，不是让你把形参声明直接当作实参。普通语句末尾的分号仍需手动输入；启用此功能不代表自动补分号。

### 8.1 可选的命令行解析验收

在工程根目录的 PowerShell 中，使用第 3 步设置的 `$clangdExe`，执行：

```powershell
& $clangdExe --enable-config --log=info --check=Core/Src/main.c "--query-driver=C:/Users/Fang  Zhang/.eide/tools/gcc_arm/bin/arm-none-eabi-gcc.exe,C:/Users/Fang  Zhang/.eide/tools/gcc_arm/bin/arm-none-eabi-g++.exe"
```

同样按实际工具链修改路径；命令行检查不会自动读取 VS Code 的 `clangd.arguments`，所以这里显式传入 query-driver。项目 `.clangd` 会被读取，不需要额外手工传入数据库目录。

当前 STM32 模板的成功标准是输出包含正确目录的 `Loaded compilation database`，最后为 `All checks completed, 0 errors`。如果是其他项目，替换待检查的源码路径。

如果加了命令行 `--compile-commands-dir` 才能通过，而不加就报红，说明项目的自动发现尚未接好，不能算切换完成。回到第 4、5 步检查。

## 9. 构建目录改变时怎么处理

### 方式 A：手工改一处目录，配置最简单

| 实际数据库 | `.clangd` 中的 `CompilationDatabase` |
| --- | --- |
| `build/Debug/compile_commands.json` | `build/Debug` |
| `build/cmake/Debug/compile_commands.json` | `build/cmake/Debug` |
| `build/cmake/Release/compile_commands.json` | `build/cmake/Release` |
| `output/Debug/compile_commands.json` | `output/Debug` |

修改后执行 `clangd: Restart language server`，必要时重新加载窗口。`.clangd` 只是编辑器配置，改变它不会改变真实构建目录。

### 方式 B：按需配置自动复制到根目录

这是可选方案，只有你希望以后不用手改目录时再做。让构建完成后把数据库复制到根目录，再改成：

```yaml
CompileFlags:
  CompilationDatabase: .
```

第 5 步中的 `Completion`、`InlayHints` 等块仍可保留。

Windows EIDE 的“构建后任务”可使用：

```bat
cmd /c copy /Y "${OutDir}\compile_commands.json" "${ProjectRoot}\compile_commands.json"
```

这条放在 EIDE 构建后任务中，不直接粘贴到 PowerShell 终端。变量由 EIDE 展开，随着输出目录和构建配置变化。

CMake 可在根 `CMakeLists.txt` 增加下面的目标，在每次构建时复制：

```cmake
add_custom_target(sync_compile_commands ALL
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${CMAKE_BINARY_DIR}/compile_commands.json"
        "${CMAKE_SOURCE_DIR}/compile_commands.json"
    VERBATIM
)
```

前提仍是已开启数据库导出。多个构建配置共用根目录文件时，最后一次同步的配置生效。根目录的 `compile_commands.json` 是生成文件，加入 `.gitignore`；当前模板已经忽略它。

自动复制是构建工具的额外任务，不是 clangd 的全局开关；采用其中一种目录方案即可，不需要同时做两套。

## 10. 常见问题对照

| 现象 | 先检查什么 |
| --- | --- |
| `main.h`、`FreeRTOS.h` 找不到 | 是否读取了当前工程数据库；其中是否包含 `Core/Inc` 和 FreeRTOS 包含路径 |
| `GPIOA`、HAL 函数大量报红 | `STM32F103xB` 等芯片宏是否来自正确数据库，是否退回了默认编译参数 |
| `stdint.h`、`stdio.h`、`vector` 找不到 | 真实工具链是否完整，query-driver 路径是否匹配数据库中的编译器 |
| 只有函数名或括号，没有参数占位 | 是否选中了 clangd 的函数补全；是否等待解析完成；`ArgumentLists` 是否为 `FullPlaceholders`；是否已经输入了括号 |
| 补全有两套、诊断重复 | 当前工作区是否还有微软 IntelliSense 或 STM32Cube clangd 同时运行 |
| 灰色参数名不显示 | 当前语言是否为 C/C++，inlay hints 是否开启；参数名是否被显而易见规则省略 |
| 用户设置正确但当前工程仍异常 | 工作区/文件夹是否覆盖同名设置；是否使用了另一个 VS Code 配置档 |
| 复制目录后出错 | 数据库是否仍指向旧目录；重新构建生成，不直接沿用旧 `build` 缓存 |
| 关闭窗口前后行为不同 | 配置更改后是否重载，旧语言服务是否仍在运行 |

clangd 的“输出”通道用于诊断它的启动和解析问题；实际构建终端用于判断 GCC 是否能编译。两者不是同一个过程。

## 11. 与“只切换当前工作区”的具体差别

| 操作 | 全局切换：本文主方案 | 仅当前工作区试用 |
| --- | --- | --- |
| `C_Cpp.intelliSenseEngine` | 用户设置设为 `disabled`，影响本配置档所有工作区 | 只在工作区设为 `disabled`，其他工程保持原值 |
| clangd 扩展启用 | 本配置档全局启用 | 可先全局禁用，再选择“启用（工作区）” |
| `clangd.arguments` | 机器相关路径放用户设置，工作区通常不重复写 | 可放工作区，或让它继承用户的通用参数 |
| 灰色参数名、Tab 行为 | 用户设置的 `[c]`、`[cpp]` | 放在工作区的 `[c]`、`[cpp]` |
| `.clangd` 和编译数据库 | 每个真实项目仍各自提供 | 当前项目提供 |
| 影响其他配置档 | 不应假设自动同步；按需重复配置 | 不需要修改其他配置档 |
| 回退范围 | 检查用户设置及所有相关工作区覆盖 | 恢复当前工作区即可 |

若只试用一个工程，不要先在用户设置中全局禁用微软 IntelliSense，再以为只影响当前窗口。反过来，全局切换后也要检查工作区是否把旧语言服务重新开启。

## 12. 恢复 Microsoft C/C++ + EIDE

1. 保存文件，将 LLVM clangd 在本配置档中禁用；仅试用工作区时，可用“禁用（工作区）”。
2. 在准备恢复的用户设置中将 `C_Cpp.intelliSenseEngine` 改为 `default`。工作区若仍有 `disabled` 覆盖，也要移除或改回。
3. 按备份撤回本次新增的 `clangd.path`、`clangd.arguments`、`clangd.enable` 等设置；其他原有用户设置保留。
4. 如果之前调整过 STM32Cube clangd 的启用状态，按备份恢复，不改变原本不参与切换的配置档。
5. 保留工作区中的 `C_Cpp.default.configurationProvider: cl.eide`，让 EIDE 再次自动向微软扩展提供包含路径和宏。
6. 本次专门创建、且不再使用的项目 `.clangd` 可以删除；原来就有的配置恢复备份，不直接删除。EIDE 生成器选项也按原状态恢复。
7. 灰色参数名仍可保留，使用下面的微软扩展设置，并在 C/C++ 中开启 inlay hints：

```json
{
    "C_Cpp.intelliSenseEngine": "default",
    "C_Cpp.inlayHints.parameterNames.enabled": true,
    "[c]": {
        "editor.inlayHints.enabled": "on"
    },
    "[cpp]": {
        "editor.inlayHints.enabled": "on"
    }
}
```

8. 执行 `Developer: Reload Window`，确认原来的补全和芯片符号识别恢复。
9. 不再使用 LLVM clangd 时再卸载扩展，重载所有仍使用它的窗口后，清理本次服务器和下载包。Windows 下文件被占用时先让旧服务退出；不要为了删文件而结束其他 IDE 自带的 clangd 进程。

## 13. 本指南的核对与验收范围

- 配置名、安装/重启命令按 LLVM clangd 扩展 0.6.0 的官方清单核对。
- `FullPlaceholders`、参数名 inlay hints 已在此前的 clangd 23.1.0 C 和 C++ 协议检查中验证。
- 当前模板和 LED 工程此前已验证：接上正确数据库后，自动发现并解析 `main.c` 可得到 `0 errors`。
- 本文中的四个本机 GCC/G++ 路径及两个构建数据库路径在编写时检查存在。
- 本次只新增操作指南，没有执行上述切换。未来手动操作时，以第 8 节的逐项验收作为是否完成的判断；工具链、目录或版本不同就先修正对应项目参数。
