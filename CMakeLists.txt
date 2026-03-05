cmake_minimum_required(VERSION 3.10)

project(BinaryenLearn)

aux_source_directory(src sourceFiles)

add_executable(${PROJECT_NAME} ${sourceFiles})

target_link_libraries(${PROJECT_NAME} binaryen)