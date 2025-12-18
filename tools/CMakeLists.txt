add_executable(json2bml json2bml.c)
target_link_libraries(json2bml PRIVATE bml)
target_link_libraries(json2bml PRIVATE cJSON)
set_target_properties(json2bml PROPERTIES
        BUILD_RPATH "/usr/local/lib"
)

add_executable(echobml echobml.c)
target_link_libraries(echobml PRIVATE bml)

add_executable(bml2json bml2json.c)
target_link_libraries(bml2json PRIVATE bml)
target_link_libraries(bml2json PRIVATE cJSON)
set_target_properties(bml2json PROPERTIES
        BUILD_RPATH "/usr/local/lib"
)