cmake_minimum_required(VERSION 4.0)

project(TerminalWeather)

include(FetchContent)
FetchContent_Declare(json URL 
    https://github.com/nlohmann/json/releases/download/v3.12.0/json.tar.xz)
FetchContent_MakeAvailable(json)

find_package(CURL REQUIRED)

add_executable(TerminalWeather 
    src/main.cpp 
    src/ApiRequest.cpp
    src/NwsApi.cpp)

target_include_directories(TerminalWeather PRIVATE include)

target_link_libraries(TerminalWeather PRIVATE CURL::libcurl 
    nlohmann_json::nlohmann_json)

