cmake_minimum_required(VERSION 3.15)
project(flashbeat LANGUAGES CXX)

# Expect OBS development environment to provide libobs and include directories via OBS_CMAKE_PREFIX_PATH or typical install locations.
find_package(libobs REQUIRED CONFIG)

add_library(flashbeat MODULE src/flashbeat.cpp)

target_compile_features(flashbeat PRIVATE cxx_std_17)
target_include_directories(flashbeat PRIVATE ${libobs_INCLUDE_DIRS})
target_link_libraries(flashbeat PRIVATE libobs::libobs)

# On Windows, ensure proper output name (.dll)
set_target_properties(flashbeat PROPERTIES
    PREFIX ""
)
