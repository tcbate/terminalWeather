cmake_minimum_required(VERSION 4.0)

project(TerminalWeather)

include(FetchContent)
FetchContent_Declare(json URL 
    https://github.com/nlohmann/json/releases/download/v3.12.0/json.tar.xz)
FetchContent_MakeAvailable(json)

configure_file(
        ${CMAKE_SOURCE_DIR}/locations.json
            ${CMAKE_BINARY_DIR}/locations.json
                COPYONLY
            )

find_package(CURL REQUIRED)
find_package(Curses REQUIRED)

find_path(NCURSES_INCLUDE_DIR
        NAMES ncurses.h
            PATHS /opt/homebrew/opt/ncurses/include
                NO_DEFAULT_PATH
                    REQUIRED
                )

find_library(NCURSES_LIBRARY
        NAMES ncursesw
            PATHS /opt/homebrew/opt/ncurses/lib
                NO_DEFAULT_PATH
                    REQUIRED
                )

find_library(MENU_LIBRARY
        NAMES menuw
            PATHS /opt/homebrew/opt/ncurses/lib
                NO_DEFAULT_PATH
                    REQUIRED
                )
add_executable(TerminalWeather 
    src/main.cpp 
    src/ApiRequest.cpp
    src/NwsApi.cpp
    src/NCurses.cpp
    src/ForecastDisplay.cpp
    src/Menu.cpp
    src/DateTime.cpp)

target_include_directories(TerminalWeather PRIVATE include
    ${NCURSES_INCLUDE_DIR})

target_link_libraries(TerminalWeather PRIVATE CURL::libcurl 
    nlohmann_json::nlohmann_json
    ${NCURSES_LIBRARY}
    ${MENU_LIBRARY}
    )

