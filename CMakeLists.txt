cmake_minimum_required(VERSION 3.10)

# 检查宏是否存在
if(NOT DEFINED HS_NLOHMANN_JSON_INCLUDE_DIR)
    message(FATAL_ERROR "HS_NLOHMANN_JSON_INCLUDE_DIR not defined! Please define it in the top-level CMakeLists.txt")
endif()

# 定义静态库
add_library(hs_json STATIC hs_json.hpp)

# 添加头文件搜索路径
target_include_directories(hs_json PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_include_directories(hs_json PUBLIC ${HS_NLOHMANN_JSON_INCLUDE_DIR})
