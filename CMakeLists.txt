cmake_minimum_required(VERSION 3.20)
project(Laba1 CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(Laba1
        main.cpp
        ConsoleMenuTree.h

        PTRS/ControlBlock.h
        PTRS/ShrdPtr.h
        PTRS/UnqPtr.h

        AVLTreeObjects/AVLTree.h
        AVLTreeObjects/TreeExceptions.h
        AVLTreeObjects/TreeIterators.h

        Tests/TestRunner.h
        Tests/TestsAVLTree.h
        Tests/PerformanceTests.h

        Helpful_Objects/ArraySequence.h
        Helpful_Objects/DynamicArray.h
        Helpful_Objects/ExceptionsDA.h
        Helpful_Objects/Sequence.h
)

target_include_directories(Laba1 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})