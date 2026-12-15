cmake_minimum_required(VERSION 4.4)
project(wordle_solver)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -std=c++23 -Wall -Werror -Wextra -pedantic -pedantic-errors")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR})


set (SOURCE_FILES
#        project9.cpp
        Trie.h
        Trie.cpp
        TrieNode.h
        TrieNode.cpp
        Knowledge.h
        Knowledge.cpp
#        KnowledgeDriver.cpp
#        KnowledgeDriver.h
        wordle.cpp
        wordle.h
        WordleDriver.cpp
        WordleDriver.h
        Color.cpp
        Color.h)

#set (SOURCE_FILES2
#        KnowledgeDriver.cpp
#        Knowledge.cpp
#        Knowledge.h)

add_executable(wordle_solver ${SOURCE_FILES})

#add_executable(knowledge_tester ${SOURCE_FILES2})
