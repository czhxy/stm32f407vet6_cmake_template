add_library(manager OBJECT 
    main.c
)

target_link_libraries(manager PRIVATE
    config_feature
)
if(FEAT_LED)
    target_link_libraries(manager PRIVATE
        bsp_led
    )
endif()