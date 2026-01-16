# The following lines of boilerplate have to be in your project's
# CMakeLists in this exact order for cmake to work correctly
cmake_minimum_required(VERSION 3.20.0)

set(CMAKE_TOOLCHAIN_FILE toolchain_stm32l4xx.cmake)
set(CMAKE_CXX_EXTENSIONS ON)
set(ProjectName "terminal")

project(${ProjectName} C CXX ASM)

# Project defines
add_compile_definitions(STM32L432xx CORE_CM4 __GCC CORE_CM4 DATA_IN_D2_SRAM USE_FULL_LL_DRIVER LITTLE_ENDIAN)
# Project compile options
add_compile_options(-ffunction-sections -fdata-sections -Wall  -g3 -O3)

add_executable(${ProjectName} 
    "main.c"
    "system_stm32l4xx.c"
    "startup_stm32l432kcux.s"
    "stm32l4xx_it.c"
    "eeprom.c"
    "flash.c"
    "led_control.c"
    "board_init.c"
    "accel.c"
    "adc_control.c"
    "utils.c"
    "terminal.c"
    "../import/STM32L4xx_HAL_Driver/Src/stm32l4xx_hal.c"
    "../import/STM32L4xx_HAL_Driver/Src/stm32l4xx_hal_adc.c"
    "../import/STM32L4xx_HAL_Driver/Src/stm32l4xx_hal_adc_ex.c"
    "../import/STM32L4xx_HAL_Driver/Src/stm32l4xx_hal_cortex.c"
    "../import/STM32L4xx_HAL_Driver/Src/stm32l4xx_hal_dma.c"
    "../import/STM32L4xx_HAL_Driver/Src/stm32l4xx_hal_dma_ex.c"
    "../import/STM32L4xx_HAL_Driver/Src/stm32l4xx_hal_gpio.c"
    "../import/STM32L4xx_HAL_Driver/Src/stm32l4xx_hal_pwr.c"
    "../import/STM32L4xx_HAL_Driver/Src/stm32l4xx_hal_pwr_ex.c"
    "../import/STM32L4xx_HAL_Driver/Src/stm32l4xx_hal_rcc.c"
    "../import/STM32L4xx_HAL_Driver/Src/stm32l4xx_hal_rcc_ex.c"
    "../import/STM32L4xx_HAL_Driver/Src/stm32l4xx_hal_tim.c"
    "../import/STM32L4xx_HAL_Driver/Src/stm32l4xx_hal_tim_ex.c"
    "../import/STM32L4xx_HAL_Driver/Src/stm32l4xx_hal_uart.c"
    "../import/STM32L4xx_HAL_Driver/Src/stm32l4xx_hal_uart_ex.c"
    "../import/STM32L4xx_HAL_Driver/Src/stm32l4xx_hal_i2c.c"
    "../import/STM32L4xx_HAL_Driver/Src/stm32l4xx_hal_i2c_ex.c"
    "../import/STM32L4xx_HAL_Driver/Src/stm32l4xx_hal_spi.c"
)

add_subdirectory(../import/BSP/STM32L4xx_Nucleo_32 bsp)

target_include_directories(${ProjectName} PUBLIC
    "."
    "../import/bsp/STM32L4xx_Nucleo_32"  
)

# Include CMSIS for all targets and libraries
include_directories(
    "../import/CMSIS/Include"
    "../import/CMSIS/Device/ST/STM32L4xx/Include"
)

# Add STM HAL as a library
set(FULL_HAL true)
add_subdirectory(../import/STM32L4xx_HAL_Driver hal)
target_link_libraries(${ProjectName} PUBLIC hal)
# To give possibility to find stm32l4xx_hal_conf.h
target_include_directories(hal PRIVATE ".")

set(LD_FILE ${CMAKE_SOURCE_DIR}/STM32L432KCUX_FLASH.ld)
# Project linker options
target_link_options(${ProjectName} PUBLIC 
    -T ${CMAKE_BINARY_DIR}/${ProjectName}.ld
    --specs=nano.specs
    --specs=nosys.specs
    -u _printf_float
    -Wl,--gc-sections 
    -Wl,-Map,${CMAKE_BINARY_DIR}/${ProjectName}.map
    -Wl,--no-warn-rwx-segment
)

 
# Elf output file
set_target_properties(${ProjectName} PROPERTIES SUFFIX ".elf")

# Preprocess linker file
add_custom_command(TARGET ${ProjectName} PRE_LINK
                COMMAND ${CMAKE_C_COMPILER}
                ARGS -E -P -x c -I${CMAKE_SOURCE_DIR}/../src/common ${LD_FILE} >${CMAKE_BINARY_DIR}/${ProjectName}.ld
                DEPENDS ${LD_FILE}
)

# Make hex
add_custom_target(${ProjectName}-hex ALL DEPENDS ${ProjectName})
add_custom_command(TARGET ${ProjectName}-hex POST_BUILD
                COMMAND arm-none-eabi-objcopy
                ARGS -O ihex ${ProjectName}.elf ${ProjectName}.hex
                DEPENDS ${ProjectName})

# Make binary
add_custom_target(${ProjectName}-binary ALL DEPENDS ${ProjectName})
add_custom_command(TARGET ${ProjectName}-binary POST_BUILD
                COMMAND ${CMAKE_SOURCE_DIR}/../../scripts/post_build.bat 
                ARGS ${CMAKE_BINARY_DIR} ${ProjectName}
                DEPENDS ${ProjectName})
# Print size
add_custom_target(${ProjectName}-size ALL DEPENDS ${ProjectName})
add_custom_command(TARGET ${ProjectName}-size POST_BUILD COMMAND ${CMAKE_SIZE} ${ProjectName}.elf)