cmake_minimum_required(VERSION 3.10)
project(bible_book_parser_assignment)

set(CMAKE_CXX_STANDARD 20)

add_executable(bible_book_parser_assignment unit_test.cpp bible.cpp bible.h bible_tree_node.cpp bible_tree_node.h book.cpp book.h chapter.cpp chapter.h verse.cpp verse.h)
