cmake_minimum_required(VERSION 3.20)

project(TKlibcxx LANGUAGES CXX)

add_library(tkstdc++ PUBLIC)

target_include_directories(tkstdc++ PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_compile_features(tkstdc++ PUBLIC cxx_std_20)