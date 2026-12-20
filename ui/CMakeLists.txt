add_library(ui STATIC src/MapRenderer.cpp src/NavigationRenderer.cpp)
target_include_directories(ui PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include")
target_link_libraries(ui PUBLIC PADT::EnvironmentMap PADT::NavigationBeacons sfml-graphics)
