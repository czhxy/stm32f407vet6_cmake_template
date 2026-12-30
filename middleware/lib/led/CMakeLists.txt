add_library(mod_led STATIC 
    mod_led.c
)

target_include_directories(mod_led PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)