cmake_minimum_required(VERSION 3.16)
project(distributed_file_management_system LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(distributed_file_manager
    src/main.cpp
    src/hash.cpp
    src/btree.cpp
    src/file_node.cpp
    src/file_manager.cpp
)

target_include_directories(distributed_file_manager PRIVATE include)

if(WIN32)
    target_compile_definitions(distributed_file_manager PRIVATE
        UNICODE
        _UNICODE
        NOMINMAX
    )
endif()
