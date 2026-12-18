cmake_minimum_required(VERSION 3.16)
project(sigscan C)
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_ASM_NASM_OBJECT_FORMAT elf64)
enable_language(ASM_NASM)
set(CMAKE_ASM_NASM_FLAGS_DEBUG "-g -F dwarf")
add_executable(sigscan src/main.c src/scanner.asm)
enable_testing()
add_test(NAME scanner COMMAND bash ${CMAKE_CURRENT_SOURCE_DIR}/test.sh $<TARGET_FILE:sigscan>)

add_custom_command(TARGET sigscan POST_BUILD
    COMMAND sh "${CMAKE_CURRENT_SOURCE_DIR}/make_testdata.sh"
    WORKING_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}")
