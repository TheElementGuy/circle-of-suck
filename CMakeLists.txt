cmake_minimum_required(VERSION 4.2)
project(circle_of_suck C)

find_package(CURL REQUIRED)
find_package(cJSON REQUIRED)

set(CMAKE_C_STANDARD 11)

add_compile_options(-O3)

add_executable(circle_of_suck
        main.c
        fetchresults.c
        fetchresults.h
        jsonparser.c
        jsonparser.h
        cosrunner.c
        cosrunner.h)

target_link_libraries(circle_of_suck CURL::libcurl cjson)

target_compile_options(circle_of_suck PRIVATE -Wall -Wextra)