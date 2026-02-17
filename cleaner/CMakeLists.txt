cmake_minimum_required(VERSION 3.20)

project(cleaner
    VERSION 1.0.0
    DESCRIPTION "High performance file cleaner"
    LANGUAGES C
)

# ------------------------------------------------------------
# Options
# ------------------------------------------------------------
option(ENABLE_LTO "Enable Link Time Optimization" ON)
option(ENABLE_ASAN "Enable AddressSanitizer" OFF)
option(ENABLE_PGO_GENERATE "Enable PGO Generate" OFF)
option(ENABLE_PGO_USE "Enable PGO Use" OFF)

# ------------------------------------------------------------
# C Standard
# ------------------------------------------------------------
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

# ------------------------------------------------------------
# Sources
# ------------------------------------------------------------
file(GLOB_RECURSE SRC_FILES CONFIGURE_DEPENDS
    src/*.c
)

add_executable(cleaner ${SRC_FILES})

target_include_directories(cleaner PRIVATE include)

# ------------------------------------------------------------
# Warnings
# ------------------------------------------------------------
if (MSVC)
    target_compile_options(cleaner PRIVATE /W4)
else()
    target_compile_options(cleaner PRIVATE -Wall -Wextra -Wpedantic)
endif()

# ------------------------------------------------------------
# Build Types
# ------------------------------------------------------------
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

message(STATUS "Build type: ${CMAKE_BUILD_TYPE}")

# ------------------------------------------------------------
# LTO
# ------------------------------------------------------------
include(CheckIPOSupported)
if(ENABLE_LTO)
    check_ipo_supported(RESULT lto_supported OUTPUT error)
    if(lto_supported)
        set_property(TARGET cleaner PROPERTY INTERPROCEDURAL_OPTIMIZATION TRUE)
    else()
        message(WARNING "LTO not supported: ${error}")
    endif()
endif()

# ------------------------------------------------------------
# AddressSanitizer
# ------------------------------------------------------------
if(ENABLE_ASAN AND NOT MSVC)
    target_compile_options(cleaner PRIVATE -fsanitize=address -fno-omit-frame-pointer)
    target_link_options(cleaner PRIVATE -fsanitize=address)
endif()

# ------------------------------------------------------------
# PGO
# ------------------------------------------------------------
if(ENABLE_PGO_GENERATE AND NOT MSVC)
    target_compile_options(cleaner PRIVATE -fprofile-generate)
    target_link_options(cleaner PRIVATE -fprofile-generate)
endif()

if(ENABLE_PGO_USE AND NOT MSVC)
    target_compile_options(cleaner PRIVATE -fprofile-use -fprofile-correction)
    target_link_options(cleaner PRIVATE -fprofile-use)
endif()

# ------------------------------------------------------------
# Windows Unicode + Console
# ------------------------------------------------------------
if(WIN32)
    target_compile_definitions(cleaner PRIVATE UNICODE _UNICODE)
endif()

# ------------------------------------------------------------
# Version Info
# ------------------------------------------------------------
target_compile_definitions(cleaner PRIVATE
    VERSION="${PROJECT_VERSION}"
)

# ------------------------------------------------------------
# Testing Support
# ------------------------------------------------------------
enable_testing()
