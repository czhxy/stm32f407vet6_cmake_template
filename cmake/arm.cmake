# 目标平台
set(CMAKE_SYSTEM_NAME Generic)
# 目标处理器
set(CMAKE_SYSTEM_PROCESSOR arm)
# 指定检查为静态库，STM32工程的启动文件、链接文件等还没准备好
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)
# 指定编译器
set(CMAKE_C_COMPILER arm-none-eabi-gcc)
set(CMAKE_ASM_COMPILER arm-none-eabi-gcc)
# 指定编译器选项
set(CPU_FLAGS "-mcpu=cortex-m4 -mthumb -mfloat-abi=hard -mfpu=fpv4-sp-d16")
# 指定编译器选项
set(CMAKE_C_FLAGS_INIT "${CPU_FLAGS} -fdata-sections -ffunction-sections")
set(CMAKE_ASM_FLAGS_INIT "${CPU_FLAGS}")