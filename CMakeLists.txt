cmake_minimum_required(VERSION 3.31)
project(Java_Editor_V2)

set(CMAKE_CXX_STANDARD 20)

add_executable(Java_Editor_V2 
        main.cpp
        Editor.h
        Editor.cpp
        FileManagement.h
        FileManagement.cpp
        TextEditor.h
        TextEditor.cpp
        SyntaxChecking.h
        SyntaxChecking.cpp
        Encrypt.h
        Encrypt.cpp)
