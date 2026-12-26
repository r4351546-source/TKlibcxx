
cmake_minimum_required(VERSION 3.20)

project(TKlibcxx LANGUAGES CXX)

# ============================================================
# Configuration
# ============================================================


include(CMakePackageConfigHelpers)

option(BUILD_SHARED_LIBS
    "Build TKlibcxx as a shared library"
    OFF
)

option(TKLIBCXX_ENABLE_WARNINGS
    "Enable additional compiler warnings"
    ON
)

# ============================================================
# Sources
# ============================================================

set(TKLIBCXX_SOURCES
    memory/src/new/newfns.cpp
    string/src/bits/char_traits.cpp
)

set(TKLIBCXX_HEADERS
    include/algorithm
    include/cstddef
    include/cstdint
    include/cwchar
    include/exception
    include/initializer_list
    include/limits
    include/memory
    include/new
    include/optional
    include/stdexception
    include/string
    include/string_view
    include/type_traits
    include/utility
)

# ============================================================
# Library target
# ============================================================

add_library(tkstdc++
    ${TKLIBCXX_SOURCES}
    ${TKLIBCXX_HEADERS}
)

add_library(TKlibcxx::tkstdc++ ALIAS tkstdc++)

set_target_properties(tkstdc++ PROPERTIES
    CXX_STANDARD 20
    CXX_STANDARD_REQUIRED ON
    CXX_EXTENSIONS OFF

    POSITION_INDEPENDENT_CODE ON

    EXPORT_NAME tkstdc++

    WINDOWS_EXPORT_ALL_SYMBOLS ON
)

# ============================================================
# Include directories
# ============================================================

target_include_directories(tkstdc++
    PUBLIC
        $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>
        $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}>

        $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
        $<INSTALL_INTERFACE:.>
)

# ============================================================
# Compiler features
# ============================================================

target_compile_features(tkstdc++
    PUBLIC
        cxx_std_20
)

# ============================================================
# Compiler warnings
# ============================================================

if(TKLIBCXX_ENABLE_WARNINGS)

    if(MSVC)

        target_compile_options(tkstdc++
            PRIVATE
                /W4
                /permissive-
        )

    elseif(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")

        target_compile_options(tkstdc++
            PRIVATE
                -Wall
                -Wextra
                -Wpedantic
        )

    endif()

endif()

