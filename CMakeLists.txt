cmake_minimum_required(VERSION 3.10)

# Make it debuggable
set(CMAKE_BUILD_TYPE Debug)

# Project name and language
project(maquina LANGUAGES CXX)

# Set the C++ standard (adjust if needed)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# Add executable
add_executable(maquina 
    main.cpp
    file.cpp
    instructions.cpp
    Command.cpp
    menu.cpp
)