cmake_minimum_required(VERSION 3.10)

project(BinaryenLearn)

# Use warpo's binaryen build by default, fall back to system
set(WARPO_BINARYEN_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../third_party/binaryen"
    CACHE PATH "Path to warpo's binaryen source")
set(WARPO_BINARYEN_LIB "${CMAKE_CURRENT_SOURCE_DIR}/../build/third_party/binaryen/lib/libbinaryen.a"
    CACHE FILEPATH "Path to warpo's binaryen static lib")

if(EXISTS "${WARPO_BINARYEN_LIB}" AND EXISTS "${WARPO_BINARYEN_DIR}/src/binaryen-c.h")
    set(BINARYEN_INCLUDE_DIR "${WARPO_BINARYEN_DIR}/src")
    set(BINARYEN_LIBRARY "${WARPO_BINARYEN_LIB}")
    message(STATUS "Using warpo's binaryen: ${WARPO_BINARYEN_LIB}")
else()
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
        message(FATAL_ERROR "binaryen not found.")
    endif()
    message(STATUS "Using system binaryen: ${BINARYEN_LIBRARY}")
endif()

aux_source_directory(src sourceFiles)

add_executable(${PROJECT_NAME} ${sourceFiles})

set_target_properties(${PROJECT_NAME} PROPERTIES CXX_STANDARD 20)
target_compile_options(${PROJECT_NAME} PRIVATE -fno-omit-frame-pointer)
target_include_directories(${PROJECT_NAME} PRIVATE "${BINARYEN_INCLUDE_DIR}")
target_link_libraries(${PROJECT_NAME} "${BINARYEN_LIBRARY}" pthread)