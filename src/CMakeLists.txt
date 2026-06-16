cmake_minimum_required(VERSION 3.20)

project(BalatroLite LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(BalatroLite
    main.cpp
    RunSession.cpp
    RunSession.h
    ScoringSystem.cpp
    ScoringSystem.h
)