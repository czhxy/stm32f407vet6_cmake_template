if(FEAT_LED)
    add_library(bsp_led STATIC
        src/bsp_led.c
    )
    target_include_directories(bsp_led PUBLIC
        inc
    )

    target_link_libraries(bsp_led PRIVATE
        hal
        config_board
    )   
endif()