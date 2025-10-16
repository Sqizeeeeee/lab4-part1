cmake_minimum_required(VERSION 3.10)
project(NonlinearSolver CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)


add_executable(solver main.cpp solution.cpp solution.h)

target_link_libraries(solver m)