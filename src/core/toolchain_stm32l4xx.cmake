set(CMAKE_SYSTEM_NAME Generic)
# Set compilers
set(CMAKE_C_COMPILER arm-none-eabi-gcc.exe)
set(CMAKE_CXX_COMPILER arm-none-eabi-g++.exe)
set(CMAKE_ASM_COMPILER arm-none-eabi-gcc.exe)

# Platform dependent flags
set(CMAKE_C_FLAGS "-mcpu=cortex-m4 -mthumb -mlittle-endian " CACHE STRING "C Compiler Base Flags")
set(CMAKE_CXX_FLAGS "-mcpu=cortex-m4 -mthumb -mlittle-endian " CACHE STRING "C++ Compiler Base Flags")
set(CMAKE_ASM_FLAGS "-mcpu=cortex-m4 -mthumb -mlittle-endian  -x assembler-with-cpp" CACHE STRING "ASM Compiler Base Flags")
set(CMAKE_LINK_FLAGS "-mcpu=cortex-m4 -mthumb -mlittle-endian " CACHE STRING "Linker Base Flags")

# Size tool
set(CMAKE_SIZE arm-none-eabi-size.exe)
# Object copy tool - to make hex and bin from elf
set(CMAKE_OBJCOPY arm-none-eabi-objcopy.exe)

# Real executable won't be built, let's check for static library
set(CMAKE_TRY_COMPILE_TARGET_TYPE "STATIC_LIBRARY")