cmake_minimum_required(VERSION 3.16)
project(dcmst LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(dcmst
  main.cpp
  grafo.cpp
  util.cpp
  construtivo.cpp
  algoritmos.cpp
)
