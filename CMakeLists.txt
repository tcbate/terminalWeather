ke_minimum_required(VERSION 4.0)
project(TerminalWeather)
find_library(CURL)
add_executable(TerminalWeather src/main.cpp)
