cmake_minimum_required(VERSION 3.20)
project(stm32f103 C CXX ASM)

set(MCU_FLAGS
    -mcpu=cortex-m3
    -mthumb
)
set(LD_SCRIPT ${CMAKE_SOURCE_DIR}/stm32f103.ld)

file(GLOB SRC_C   Core/Src/*.c)
file(GLOB SRC_CPP Core/Src/*.cpp)

add_executable(fw.elf
    ${SRC_C}
    ${SRC_CPP}
    Core/system_stm32f1xx.c
    Core/startup_stm32f103c8tx.s
)

target_compile_options(fw.elf PRIVATE
    ${MCU_FLAGS}
    -Og -g3 # -Og -g3 #-O2
    -ffunction-sections 
    -fdata-sections
)

target_link_options(fw.elf PRIVATE
    ${MCU_FLAGS}
    -T ${LD_SCRIPT}
    -Wl,--gc-sections
)

target_include_directories(fw.elf PRIVATE
    Core/Inc
)

target_link_options(fw.elf PRIVATE --specs=nosys.specs --specs=nano.specs)
