cmake_minimum_required(VERSION 3.22)

#
# This file is generated only once,
# and is not re-generated if converter is called multiple times.
#
# User is free to modify the file as much as necessary
#

# Setup compiler settings
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS ON)


# Define the build type
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE "Debug")
endif()

# Set the project name
set(CMAKE_PROJECT_NAME Model)

# Enable compile command to ease indexing with e.g. clangd
set(CMAKE_EXPORT_COMPILE_COMMANDS TRUE)

# Core project settings
project(${CMAKE_PROJECT_NAME})
message("Build type: " ${CMAKE_BUILD_TYPE})

# Enable CMake support for ASM and C languages
enable_language(C ASM)

# Create an executable object type
add_executable(${CMAKE_PROJECT_NAME})

# Add STM32CubeMX generated sources
add_subdirectory(cmake/stm32cubemx)

# Manually maintained RTOS integration, separate from CubeMX generated sources.
add_subdirectory(cmake/freertos)

# Link directories setup
target_link_directories(${CMAKE_PROJECT_NAME} PRIVATE
    # Add user defined library search paths
)

# Add sources to executable
target_sources(${CMAKE_PROJECT_NAME} PRIVATE
    # Add user sources here
)

# Add include paths
target_include_directories(${CMAKE_PROJECT_NAME} PRIVATE
    # Add user defined include paths
)

# Add project symbols (macros)
target_compile_definitions(${CMAKE_PROJECT_NAME} PRIVATE
    # Add user defined symbols
)

# Remove wrong libob.a library dependency when using cpp files
list(REMOVE_ITEM CMAKE_C_IMPLICIT_LINK_LIBRARIES ob)

# Add linked libraries
target_link_libraries(${CMAKE_PROJECT_NAME}
    stm32cubemx

    # Add user defined libraries
)

if(CMAKE_HOST_WIN32)
    get_filename_component(ARM_GCC_BIN_DIR
        "${CMAKE_C_COMPILER}" DIRECTORY
    )

    find_program(ARM_SIZE_TOOL
        NAMES arm-none-eabi-size
        HINTS "${ARM_GCC_BIN_DIR}"
        REQUIRED
    )

    # 原样保存 PowerShell 代码
    set(MEMORY_PRINT_PS [=[
$ProgressPreference='SilentlyContinue'
$s=$env:MEMORY_SIZE_TOOL
$e=$env:MEMORY_ELF
$r=(& $s $e | Select-Object -Last 1).Trim() -split '\s+'
$d=@{}
& $s -A $e | ForEach-Object {
    if($_ -match '^(\S+)\s+(\d+)\s+\d+') {
        $d[$Matches[1]]=$Matches[2]
    }
}
'{0,8} {1,8} {2,8} {3,20}' -f 'text','data','bss','._user_heap_stack'
'{0,8} {1,8} {2,8} {3,20}' -f $r[0],$r[1],$d['.bss'],$d['._user_heap_stack']
]=])

    # 配置时编码，避免构建时的引号、管道解析冲突
    string(REPLACE "'" "''"
        MEMORY_PRINT_QUOTED "${MEMORY_PRINT_PS}"
    )

    execute_process(
        COMMAND powershell -NoProfile -Command
        "[Convert]::ToBase64String([Text.Encoding]::Unicode.GetBytes('${MEMORY_PRINT_QUOTED}'))"
        OUTPUT_VARIABLE MEMORY_PRINT_ENCODED
        OUTPUT_STRIP_TRAILING_WHITESPACE
        COMMAND_ERROR_IS_FATAL ANY
    )

    add_custom_command(TARGET ${CMAKE_PROJECT_NAME} POST_BUILD
        COMMAND "${CMAKE_COMMAND}" -E env
        "MEMORY_SIZE_TOOL=${ARM_SIZE_TOOL}"
        "MEMORY_ELF=$<TARGET_FILE:${CMAKE_PROJECT_NAME}>"
        powershell -NoProfile -NonInteractive -OutputFormat Text
        -EncodedCommand "${MEMORY_PRINT_ENCODED}"
        COMMENT "Printing section sizes"
        VERBATIM
    )
endif()