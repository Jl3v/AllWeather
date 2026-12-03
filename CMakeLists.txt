cmake_minimum_required(VERSION 3.16)
project(AllWeather LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Static CRT (/MT) so AllWeather.dll works on any Windows PC without VC++ Redistributable
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

add_library(AllWeather SHARED
    src/AllWeatherPlugin.cpp
    src/AllWeatherPlugin.h
    src/WeatherClient.cpp
    src/WeatherClient.h
    src/PluginInterface.h
    src/resource.h
    src/resource.rc
)

target_compile_definitions(AllWeather PRIVATE
    UNICODE
    _UNICODE
    WIN32_LEAN_AND_MEAN
    NOMINMAX
)

if(MSVC)
    target_compile_options(AllWeather PRIVATE /utf-8 /W3)
endif()

target_link_libraries(AllWeather PRIVATE
    winhttp
    gdiplus
    gdi32
    shell32
    user32
)

set_target_properties(AllWeather PROPERTIES
    OUTPUT_NAME "AllWeather"
    PREFIX ""
)
