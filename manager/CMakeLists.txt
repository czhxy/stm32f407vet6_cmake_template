add_library(manager OBJECT 
    main.c
)

target_link_libraries(manager PRIVATE
    config_feature
)