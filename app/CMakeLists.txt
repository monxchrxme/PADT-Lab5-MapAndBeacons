add_executable(GeoLocationApp main.cpp)
target_link_libraries(GeoLocationApp PRIVATE ui ImGui-SFML::ImGui-SFML)

# Встроенный шрифт с кириллицей из Dear ImGui, независимый от ОС и рабочего каталога.
file(READ "${IMGUI_DIR}/misc/fonts/Roboto-Medium.ttf" font_hex HEX)
string(REGEX REPLACE "(..)" "0x\\1," font_bytes "${font_hex}")
string(REPEAT "0x..," 16 font_row)
string(REGEX REPLACE "(${font_row})" "\\1\n" font_bytes "${font_bytes}")
file(CONFIGURE OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/RobotoMedium.hpp"
    CONTENT "inline unsigned char robotoMedium[] = {@font_bytes@};\n" @ONLY)
target_include_directories(GeoLocationApp PRIVATE "${CMAKE_CURRENT_BINARY_DIR}")
