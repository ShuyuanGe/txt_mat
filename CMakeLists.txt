cmake_minimum_required(VERSION 4.0.1)

project(TXT_MAT LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_subdirectory(deps/fast_float)

add_library(txt_mat INTERFACE)
target_include_directories(txt_mat INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(txt_mat INTERFACE fast_float)

add_subdirectory(test)