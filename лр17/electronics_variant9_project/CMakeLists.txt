cmake_minimum_required(VERSION 3.16)
project(ElectronicsVariant9 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(electronics_app
    src/main.cpp
    src/Electronics.cpp
    src/Laptop.cpp
    src/Smartphone.cpp
    src/Tablet.cpp
    src/ElectronicsManager.cpp
)

target_include_directories(electronics_app PRIVATE include)
