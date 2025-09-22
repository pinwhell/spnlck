cmake_minimum_required(VERSION 3.10)

if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
    project(spnlck)
endif()

add_library(spnlck INTERFACE include/spnlck/spnlck.h)
target_include_directories(spnlck INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_compile_features(spnlck INTERFACE c_std_11)

add_subdirectory(tests)