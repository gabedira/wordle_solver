cmake_minimum_required(VERSION 4.4)
project(wordle_solver)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -std=c++20 -Wall -Werror -Wextra -pedantic -pedantic-errors")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR})


set (SOURCE_FILES
        project9.cpp
        #texttwistdriver.cpp
        TextTwist.h
        TextTwist.cpp
        Trie.h
        Trie.cpp
        TrieNode.h
        TrieNode.cpp)

add_executable(wordle_solver ${SOURCE_FILES})