cmake_minimum_required(VERSION 3.10)
project(ptech_2)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(ptech_2 main.cpp
        taxpayer.hpp
        search.hpp
        binary_tree.hpp
        redblack_tree.hpp
        hashtable.hpp
        misc.hpp)
