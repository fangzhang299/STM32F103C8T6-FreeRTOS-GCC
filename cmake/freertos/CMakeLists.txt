set(FREERTOS_DIR ${CMAKE_CURRENT_LIST_DIR}/../../FreeRTOS)

# Object files ensure the port's strong SVC/PendSV symbols replace startup weak aliases.
add_library(freertos_kernel OBJECT
    ${FREERTOS_DIR}/Src/tasks.c
    ${FREERTOS_DIR}/Src/queue.c
    ${FREERTOS_DIR}/Src/list.c
    ${FREERTOS_DIR}/Src/timers.c
    ${FREERTOS_DIR}/Src/event_groups.c
    ${FREERTOS_DIR}/Src/stream_buffer.c
    ${FREERTOS_DIR}/portabl-GCC/port.c
    # Keep exactly one allocator enabled; heap_1/2/3/5 are stored for reference.
    ${FREERTOS_DIR}/MemMang/heap_4.c
)
target_include_directories(freertos_kernel PUBLIC
    ${FREERTOS_DIR}/Inc
    ${FREERTOS_DIR}/portabl-GCC
)
target_link_libraries(freertos_kernel PUBLIC stm32cubemx)

target_sources(${CMAKE_PROJECT_NAME} PRIVATE
    # Required application hooks are independent of the replaceable demo below.
    ${CMAKE_CURRENT_LIST_DIR}/../../Core/Src/freertos_hooks.c
    ${CMAKE_CURRENT_LIST_DIR}/../../Core/Src/app_freertos.c
)
target_link_libraries(${CMAKE_PROJECT_NAME} freertos_kernel)
