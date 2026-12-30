# 1.指定cmake最低版本
cmake_minimum_required(VERSION 3.21)

# 2.指定工程名称和语言
project(stm32f4_template LANGUAGES C ASM)

# 3，指定标准
set(CMAKE_C_STANDARD 11)

# 4.添加子目录
add_subdirectory(config)
add_subdirectory(hal)
add_subdirectory(middleware)
# add_subdirectory(application)
add_subdirectory(bsp)
add_subdirectory(manager)

# 5.创建固件可执行目标
add_executable(firmware 
    boot/startup_stm32f40xx.s
    hal/cmsis/device/system_stm32f4xx.c
)

# 6.链接库
target_link_libraries(firmware PRIVATE 
    hal
    manager
)

# 7.设置固件输出文件后缀
set_target_properties(firmware PROPERTIES
    SUFFIX ".elf"
)

# 8.指定链接脚本路径
set(LINKER_SCRIPT
    "${CMAKE_CURRENT_SOURCE_DIR}/platform/stm32f407vet6.ld"
)    

# 9.配置链接参数
target_link_options(firmware PRIVATE
    -nostartfiles # 禁止 GCC 自动链接默认启动文件，使用自己的启动汇编。
    -T${LINKER_SCRIPT} # 指定链接脚本文件
    "LINKER:--gc-sections" #--gc garbage collection 回收不用的段    
    "LINKER:-Map=${CMAKE_CURRENT_BINARY_DIR}/$<TARGET_FILE_BASE_NAME:firmware>.map" # 指定生成的.map文件路径
    "LINKER:--print-memory-usage" # 打印内存使用情况（百分比）
)

# 10.配置链接脚本文件依赖
set_property(TARGET firmware APPEND PROPERTY
    LINK_DEPENDS ${LINKER_SCRIPT} # 明确告诉 CMake，链接结果依赖这个 .ld 文件,防止更新链接后ninja不工作
)

find_program(CMAKE_SIZE 
    NAMES arm-none-eabi-size
    REQUIRED
)
# 11.添加自定义命令，生成.bin和.hex文件，并打印固件大小
add_custom_command(
    TARGET firmware
    POST_BUILD
    COMMAND ${CMAKE_OBJCOPY} -O binary $<TARGET_FILE:firmware> $<TARGET_FILE_DIR:firmware>/$<TARGET_FILE_BASE_NAME:firmware>.bin #CMAKE_OBJCOPY是arm-none-eabi-objcopy 为了是确保在不同平台上都能找到正确的工具
    COMMAND ${CMAKE_OBJCOPY} -O ihex $<TARGET_FILE:firmware> $<TARGET_FILE_DIR:firmware>/$<TARGET_FILE_BASE_NAME:firmware>.hex
    COMMAND ${CMAKE_SIZE} $<TARGET_FILE:firmware>
    COMMENT "<生成bin和hex文件,并打印固件大小>"
    BYPRODUCTS # 不支持依赖目标属性的生成器表达式，注意不能直接写${CMAKE_CURRENT_BINARY_DIR}，会造成循环依赖，要写具体的文件名
        ${CMAKE_CURRENT_BINARY_DIR}/firmware.bin
        ${CMAKE_CURRENT_BINARY_DIR}/firmware.hex
        ${CMAKE_CURRENT_BINARY_DIR}/firmware.map
    VERBATIM
)

# 12.配置额外清理文件
set_property(TARGET firmware APPEND PROPERTY
    ADDITIONAL_CLEAN_FILES
        $<TARGET_FILE_DIR:firmware>/$<TARGET_FILE_BASE_NAME:firmware>.bin
        $<TARGET_FILE_DIR:firmware>/$<TARGET_FILE_BASE_NAME:firmware>.hex
        $<TARGET_FILE_DIR:firmware>/$<TARGET_FILE_BASE_NAME:firmware>.map
)