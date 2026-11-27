cmake_minimum_required(VERSION 3.10)

project(dsplib_add_fl C)

find_package(ElcoreRuntime REQUIRED)
find_package(elcore50-dsplib REQUIRED)

#set(XYRAM_START 0x2E00000)
set(XYRAM_START 0x2E80000)

set(PRAM_START 0x2F00000)

set(LINKER_SCRIPT "${CMAKE_CURRENT_SOURCE_DIR}/dsp.ld")
add_executable(${PROJECT_NAME} dsplib_add_fl.c)

target_link_libraries(${PROJECT_NAME} PRIVATE elcore50-dsplib elcore-runtime)
target_link_options(${PROJECT_NAME} PRIVATE -T${LINKER_SCRIPT} 
                                            -Wl,--defsym,PRAM_START=${PRAM_START} 
                                            -Wl,--defsym,XYRAM_START=${XYRAM_START})

