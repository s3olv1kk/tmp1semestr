cmake_minimum_required(VERSION 3.18)
project(sigscan CXX C)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_C_STANDARD 11)

# miniz (Rich Geldreich; модульные исходники в third_party/miniz, версия по макросу MZ_VERSION — 11.0.2; статическая либа)
add_library(miniz STATIC
    third_party/miniz/miniz.c
    third_party/miniz/miniz_tdef.c
    third_party/miniz/miniz_tinfl.c
    third_party/miniz/miniz_zip.c)
target_include_directories(miniz PUBLIC third_party/miniz)

add_executable(sigscan
    src/main.cpp
    src/search.cpp
    src/scanner.cpp)
target_link_libraries(sigscan PRIVATE miniz)

if(MSVC)
    target_compile_options(sigscan PRIVATE /W4 /utf-8)
endif()

if(MINGW)
    target_link_options(sigscan PRIVATE -municode)
endif()

add_executable(test_blocks test_blocks.cpp src/search.cpp)
enable_testing()
add_test(NAME blocks COMMAND test_blocks)

configure_file(Data/samples_v01.zip samples_v01.zip COPYONLY)
configure_file(Data/signatures.txt signatures.txt COPYONLY)
file(ARCHIVE_EXTRACT INPUT "${CMAKE_BINARY_DIR}/samples_v01.zip" DESTINATION "${CMAKE_BINARY_DIR}/unpacked")
