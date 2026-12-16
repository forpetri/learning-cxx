cmake_minimum_required(VERSION 3.16)
if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
    project(learning-cxx-exercises LANGUAGES CXX)
    if(NOT CMAKE_CONFIGURATION_TYPES AND NOT CMAKE_BUILD_TYPE)
        set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)
    endif()
    set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
    set(CMAKE_CXX_STANDARD 17)
    set(CMAKE_CXX_STANDARD_REQUIRED ON)
    set(CMAKE_CXX_EXTENSIONS OFF)
    if(MSVC)
        add_compile_options(/utf-8 /W3)
    else()
        add_compile_options(-Wall)
    endif()
endif()

function(add_exercise target_name source_file)
    add_executable(${target_name} "${source_file}")
    set_target_properties(${target_name} PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/$<0:>"
    )
endfunction()

# 格式化输出
add_exercise(exercise00 "00_hello_world/main.cpp")
# 变量与运算符
add_exercise(exercise01 "01_variable&add/main.cpp")
# 函数、声明和定义
add_exercise(exercise02 "02_function/main.cpp")
# 形参实参
add_exercise(exercise03 "03_argument&parameter/main.cpp")
# static 关键字
add_exercise(exercise04 "04_static/main.cpp")
# constexpr 编译时常量和运算
add_exercise(exercise05 "05_constexpr/main.cpp")
# 数组
add_exercise(exercise06 "06_array/main.cpp")
# 循环
add_exercise(exercise07 "07_loop/main.cpp")
# 指针
add_exercise(exercise08 "08_pointer/main.cpp")
# 枚举/联合体
add_exercise(exercise09 "09_enum&union/main.cpp")
# “普通”类型
add_exercise(exercise10 "10_trivial/main.cpp")
# 方法
add_exercise(exercise11 "11_method/main.cpp")
# const 修饰方法
add_exercise(exercise12 "12_method_const/main.cpp")
# 类
add_exercise(exercise13 "13_class/main.cpp")
# 析构器
add_exercise(exercise14 "14_class_destruct/main.cpp")
# 复制构造函数
add_exercise(exercise15 "15_class_clone/main.cpp")
# 移动语义
add_exercise(exercise16 "16_class_move/main.cpp")
# 派生
add_exercise(exercise17 "17_class_derive/main.cpp")
# 虚函数
add_exercise(exercise18 "18_class_virtual/main.cpp")
# 虚析构函数
add_exercise(exercise19 "19_class_virtual_destruct/main.cpp")
# 函数模板
add_exercise(exercise20 "20_function_template/main.cpp")
# 习题：用于编译器的运行时类型
add_exercise(exercise21 "21_runtime_datatype/main.cpp")
# 类模板
add_exercise(exercise22 "22_class_template/main.cpp")
# 模板非类型实参
add_exercise(exercise23 "23_template_const/main.cpp")
# std::array
add_exercise(exercise24 "24_std_array/main.cpp")
# std::vector
add_exercise(exercise25 "25_std_vector/main.cpp")
# std::vector<bool>
add_exercise(exercise26 "26_std_vector_bool/main.cpp")
# 习题：步长计算
add_exercise(exercise27 "27_strides/main.cpp")
# std::string
add_exercise(exercise28 "28_std_string/main.cpp")
# std::map
add_exercise(exercise29 "29_std_map/main.cpp")
# std::unique_ptr
add_exercise(exercise30 "30_std_unique_ptr/main.cpp")
# std::shared_ptr
add_exercise(exercise31 "31_std_shared_ptr/main.cpp")
# std::transform
add_exercise(exercise32 "32_std_transform/main.cpp")
# std::accumulate
add_exercise(exercise33 "33_std_accumulate/main.cpp")
