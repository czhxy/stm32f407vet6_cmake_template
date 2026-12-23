# ==================================================
# 1. 创建标准外设静态库
# ==================================================
add_library(spl STATIC
    src/stm32f4xx_rcc.c
    src/stm32f4xx_gpio.c
)

# ==================================================
# 2. 配置头文件搜索路径
# ==================================================
target_include_directories(spl PUBLIC
    inc
    cmsis/core
    cmsis/device
)

# ==================================================
# 3. 配置芯片型号和标准外设库宏
# ==================================================
target_compile_definitions(spl PUBLIC
    STM32F40_41xxx
    USE_STDPERIPH_DRIVER
    HSE_VALUE=8000000U
)