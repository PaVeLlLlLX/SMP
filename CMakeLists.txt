cmake_minimum_required(VERSION 3.14)
project(persistent_project CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include)

add_library(persistent_core 
    src/VersionManager.cpp
    src/TransactionManager.cpp
)

enable_testing()
add_subdirectory(tests)
add_subdirectory(examples)