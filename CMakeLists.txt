cmake_minimum_required(VERSION 3.10)

project(BinaryenLearn)

# Discover Homebrew-installed binaryen without hardcoding the path
if(APPLE)
    execute_process(
        COMMAND brew --prefix binaryen
        OUTPUT_VARIABLE HOMEBREW_BINARYEN_PREFIX
        OUTPUT_STRIP_TRAILING_WHITESPACE
        ERROR_QUIET
    )
endif()

find_path(BINARYEN_INCLUDE_DIR NAMES binaryen-c.h
    HINTS "${HOMEBREW_BINARYEN_PREFIX}/include")
find_library(BINARYEN_LIBRARY NAMES binaryen
    HINTS "${HOMEBREW_BINARYEN_PREFIX}/lib")

if(NOT BINARYEN_INCLUDE_DIR OR NOT BINARYEN_LIBRARY)
    message(FATAL_ERROR "binaryen not found. Install with: brew install binaryen")
endif()

aux_source_directory(src sourceFiles)

add_executable(${PROJECT_NAME} ${sourceFiles})

target_include_directories(${PROJECT_NAME} PRIVATE "${BINARYEN_INCLUDE_DIR}")
target_link_libraries(${PROJECT_NAME} "${BINARYEN_LIBRARY}")