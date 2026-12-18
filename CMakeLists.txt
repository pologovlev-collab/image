cmake_minimum_required(VERSION 3.16)

project(lab_1)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include)

add_executable(lab_1
    main.cpp
    src/Color.cpp
    src/Image.cpp
    src/Shapes.cpp
    src/Line.cpp
    src/Variant.cpp
    src/Exporter.cpp
)