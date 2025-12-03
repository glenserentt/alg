cmake_minimum_required(VERSION 3.29.6)
project(algNT)

set(CMAKE_CXX_STANDARD 20)

add_executable(algNT main.cpp
        BST.h
        BST.cpp
        BST_AVL.h
        RBT.h
        RBT.cpp
        BST_AVL.cpp)
