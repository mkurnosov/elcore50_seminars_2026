cmake_minimum_required(VERSION 3.10)

project(dspmem C)

find_package(ElcoreRuntime REQUIRED)

add_executable(${PROJECT_NAME} dspmem.c)
target_link_libraries(${PROJECT_NAME} PRIVATE elcore-runtime)
target_compile_options(${PROJECT_NAME} PRIVATE -O0)
