cmake_minimum_required(VERSION 3.10.0)
project(huffman-compressor VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(CTest)
enable_testing()

set(SOURCES 
            src/main.cpp
            src/HuffmanTree.cpp
            src/HuffmanNode.cpp
            src/HuffmanCompressor.cpp
            src/BitStream.cpp)
set(HEADERS 
            include/HuffmanTree.hpp
            include/HuffmanNode.hpp
            include/HuffmanCompressor.hpp
            include/BitStream.hpp)

add_executable(huffman-compressor ${SOURCES} ${HEADERS})

target_include_directories(huffman-compressor PUBLIC src include)