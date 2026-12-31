cmake_minimum_required(VERSION 4.4)
project(c_centauri C)

set(CMAKE_C_STANDARD 11)

add_executable(c_centauri
        "code cluster/supervise.c")
