add_executable(run_tests
    map_tests/test_generation.cpp
    beacons_tests/test_navigation.cpp
)
target_link_libraries(run_tests PRIVATE
    PADT::EnvironmentMap
    PADT::NavigationBeacons
    GTest::gtest_main
)

# Деструктор EnvironmentManager сохраняет мир в текущем каталоге.
# Разделяем тесты с запуском приложения и между собой при параллельном ctest.
gtest_discover_tests(run_tests PROPERTIES RESOURCE_LOCK world_save)
