cmake_minimum_required(VERSION 3.10)

# 设置项目名称和版本
project(main C)

# 设置C标准
set(CMAKE_C_STANDARD 99)

# 检测编译器并设置相应的标志
if(MSVC)
    # MSVC 编译器选项 # cmake --build .

    # Visual Studio 编译器选项
    # ✅ 正确的MSVC配置
    add_compile_options(/W3 /utf-8)  # 统一使用UTF-8

    add_definitions(-DUNICODE -D_UNICODE -D_CRT_SECURE_NO_WARNINGS)
    # MSVC 不支持 -fexec-charset=gbk，我们将其移除
else()
    # GCC/Clang 编译器选项
    add_compile_options(-Wall -Wextra -fexec-charset=gbk)
endif()



# 查找所有源文件
set(SOURCES
    main.c
    test.c
    size.c
)

# 查找所有头文件
set(HEADERS
    c-string.h
    size.h
    test.h
)

# 创建可执行文件
add_executable(${PROJECT_NAME} ${SOURCES} ${HEADERS})

# 如果需要链接其他库，可以在这里添加
# target_link_libraries(${PROJECT_NAME} m) # 示例：链接数学库

# 包含头文件目录
target_include_directories(${PROJECT_NAME} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})