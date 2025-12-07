cmake_minimum_required(VERSION 4.0)
project(lab1)
add_compile_options(-fsanitize=address -g)
add_link_options(-fsanitize=address)

set(CMAKE_CXX_STANDARD 20)

add_executable(bst bst.cpp)
add_executable(list list.cpp)
add_executable(search search.cpp)
add_executable(stos_fifo stos_fifo.cpp)
add_executable(heap heap.cpp)