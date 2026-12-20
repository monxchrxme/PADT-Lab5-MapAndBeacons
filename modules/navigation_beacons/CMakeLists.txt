add_library(navigation_beacons STATIC
    src/Navigator.cpp
    src/entities/Entity.cpp
    src/entities/MobileBeacon.cpp
    src/entities/TargetObject.cpp
    src/math/AoASolver.cpp
)
add_library(PADT::NavigationBeacons ALIAS navigation_beacons)
target_include_directories(navigation_beacons PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include")
target_link_libraries(navigation_beacons PUBLIC geolocation_core)
