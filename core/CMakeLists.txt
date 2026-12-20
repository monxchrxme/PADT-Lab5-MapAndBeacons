add_library(geolocation_core INTERFACE)
target_compile_features(geolocation_core INTERFACE cxx_std_23)
target_include_directories(geolocation_core INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}/include")
target_link_libraries(geolocation_core INTERFACE PADT::Sequences)
