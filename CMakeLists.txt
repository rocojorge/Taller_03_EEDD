cmake_minimum_required(VERSION 3.16)
project(RedWikipediaTaller3 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(red_wikipedia
    red/Arco.cpp
    red/Grafo.cpp
    red/Busqueda.cpp
    red/Mediciones.cpp
    red/red.cpp
)

target_include_directories(red_wikipedia PRIVATE red)
