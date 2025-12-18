add_library(bml STATIC
        bml.c
        bml.h
)

target_include_directories(bml PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
)
