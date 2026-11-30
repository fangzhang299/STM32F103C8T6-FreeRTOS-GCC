# FreeRTOS Kernel

- Upstream: https://github.com/FreeRTOS/FreeRTOS-Kernel
- Release: [V11.3.3](https://github.com/FreeRTOS/FreeRTOS-Kernel/tree/V11.3.3)
- Download: https://codeload.github.com/FreeRTOS/FreeRTOS-Kernel/zip/refs/tags/V11.3.3
- Downloaded archive SHA-256: `604b689104c923df74a29215e537f95b4fab90aaeac6482b48e5527da2dc776d`
- License: MIT, see [LICENSE.md](../../FreeRTOS/LICENSE.md).

The upstream source contents are unchanged, with files arranged in `Src`,
`Inc`, `portabl-GCC` and `MemMang` under `FreeRTOS/` for this project.
That directory contains only upstream files; project configuration, application
code, build integration and this provenance note are kept outside it.

| Upstream path | Project path |
| --- | --- |
| `tasks.c`, `queue.c`, `list.c`, `timers.c`, `event_groups.c`, `stream_buffer.c` | `Src/` |
| `include/*.h`, `include/stdint.readme` | `Inc/` |
| `portable/GCC/ARM_CM3/port.c` | `portabl-GCC/port.c` |
| `portable/GCC/ARM_CM3/portmacro.h` | `portabl-GCC/portmacro.h` |
| `portable/MemMang/heap_1.c` through `heap_5.c` | `MemMang/` |

All five upstream heap implementations are included, but only `heap_4.c` is
compiled. CMake lists that source explicitly; EIDE excludes `heap_1.c`,
`heap_2.c`, `heap_3.c` and `heap_5.c`. Enable exactly one implementation when
changing the allocator, and update both build configurations.

Other ports, examples, co-routines and upstream CMake files are omitted.
No download or machine-specific Cube repository is needed to build.

Project settings live in `Core/Inc/FreeRTOSConfig.h`. Replaceable demonstration
tasks live in `Core/Src/app_freertos.c`, with declarations in
`Core/Inc/app_freertos.h`. Application fault hooks and diagnostics are maintained
separately in `Core/Src/freertos_hooks.c` and `Core/Inc/freertos_hooks.h`; keep
these when removing the demo if the corresponding hooks remain enabled.
`vApplicationMallocFailedHook` and `vApplicationStackOverflowHook` are official
application callback names. `vApplicationAssert` is this project's choice of
handler for the configurable `configASSERT` macro, not a required kernel API.
These files are project additions. The manually maintained build integration and
this note live in `cmake/freertos/`.
