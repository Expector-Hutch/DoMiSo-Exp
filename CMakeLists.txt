cmake_minimum_required(VERSION 4.0)
project(domiso-exp LANGUAGES CXX)

file(GLOB SOURCES CONFIGURE_DEPENDS "*.cpp")
add_executable(domiso-exp ${SOURCES})

set_target_properties(domiso-exp PROPERTIES
    OUTPUT_NAME "domiso-exp"
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)

# ========== 核心：手动传标准标志，禁用 CMake 的自动检测 ==========
if(MSVC)
    # 强制 C++26。VS 2026 支持 /std:c++26 或 /std:c++latest
    # 如果 /std:c++26 报错，改成 /std:c++latest
    target_compile_options(domiso-exp PRIVATE
        /W4
        /permissive-
        /Zc:__cplusplus
        /EHsc
        /utf-8
        /std:c++latest
    )
    target_compile_definitions(domiso-exp PRIVATE UNICODE _UNICODE)

elseif(CMAKE_CXX_COMPILER_ID MATCHES "Clang")
    target_compile_options(domiso-exp PRIVATE
        -Wall -Wextra -Wpedantic
        -Wconversion -Wsign-conversion -Wshadow
        -std=c++26
    )
    target_compile_definitions(domiso-exp PRIVATE UNICODE _UNICODE)

elseif(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    target_compile_options(domiso-exp PRIVATE -Wall -Wextra -Wpedantic -std=c++26)
    target_compile_definitions(domiso-exp PRIVATE UNICODE _UNICODE)
endif()

# Windows 系统库
if(WIN32)
    target_link_libraries(domiso-exp PRIVATE
        kernel32 user32 gdi32 winspool comdlg32
        advapi32 shell32 ole32 oleaut32 uuid
        odbc32 odbccp32
    )
endif()