cmake_minimum_required(VERSION 3.30)
project(lab2 C)

set(CMAKE_C_STANDARD 23)

add_executable(lab2 main.c
        RBTree.c
        RBTree.h
        utils.c
        utils.h
        main.c
)

target_include_directories(lab2 PRIVATE /opt/homebrew/opt/graphviz/include)

target_link_directories(lab2 PRIVATE /opt/homebrew/opt/graphviz/lib)

target_link_libraries(lab2 PRIVATE cgraph)