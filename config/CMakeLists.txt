add_library(config_board INTERFACE)
add_library(config_app INTERFACE)
add_library(config_func INTERFACE)
add_library(config_comm INTERFACE)
add_library(config_feature INTERFACE)

# board配置
target_include_directories(config_board INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}/board
)

target_compile_definitions(config_board INTERFACE
    HSE_VALUE=8000000U
)

# app
target_include_directories(config_app INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}/app
)

# func
target_include_directories(config_func INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}/func
)

# feature
option(FEAT_LED "led配置宏" OFF) # 设置FEAT_LED默认值为OFF
target_include_directories(config_feature INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}/feature
)
target_compile_definitions(config_feature INTERFACE
    FEAT_LED=$<BOOL:${FEAT_LED}> # 将FEAT_LED的值传递给编译器，使用$<BOOL:${FEAT_LED}>将ON/OFF转换为1/0
)
# comm
target_include_directories(config_comm INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}/comm
)
