include(FetchContent)
if(POLICY CMP0135)
    cmake_policy(SET CMP0135 NEW)
endif()

set(BUILD_SHARED_LIBS OFF)
set(SFML_BUILD_AUDIO OFF)
set(SFML_BUILD_NETWORK OFF)
set(IMGUI_SFML_FIND_SFML OFF)
set(IMGUI_SFML_IMGUI_DEMO OFF)

FetchContent_Declare(sfml
    URL https://github.com/SFML/SFML/archive/refs/tags/2.6.2.tar.gz
    URL_HASH SHA256=15ff4d608a018f287c6a885db0a2da86ea389e516d2323629e4d4407a7ce047f
)
FetchContent_Declare(imgui
    URL https://github.com/ocornut/imgui/archive/refs/tags/v1.90.4.tar.gz
    URL_HASH SHA256=5d9dc738af74efa357f2a9fc39fe4a28d29ef1dfc725dd2977ccf3f3194e996e
)
FetchContent_Declare(imgui_sfml
    URL https://github.com/SFML/imgui-sfml/archive/refs/tags/v2.6.1.tar.gz
    URL_HASH SHA256=b250df2ee308b614f0bb061a49a61c3796d0f7224a9539099e6b479fed2d451b
)

FetchContent_MakeAvailable(sfml imgui)
set(IMGUI_DIR "${imgui_SOURCE_DIR}")
FetchContent_MakeAvailable(imgui_sfml)

if(APPLE)
    # FreeType из SFML использует @rpath/../Frameworks в имени библиотеки.
    list(APPEND CMAKE_BUILD_RPATH "${sfml_SOURCE_DIR}/extlibs/libs-osx/Frameworks")
endif()
