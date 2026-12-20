add_library(environment_map STATIC
    src/Chunk.cpp
    src/EnvironmentManager.cpp
)
add_library(PADT::EnvironmentMap ALIAS environment_map)
target_include_directories(environment_map PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include")
target_link_libraries(environment_map PUBLIC geolocation_core)
