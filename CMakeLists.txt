cmake_minimum_required(VERSION 3.14)
set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

project(DataStructure)
include(cmake/function.cmake)

add_subdirectory(Algorithms)
add_subdirectory(lib_vector)
add_subdirectory(lib_tmemdata)
add_subdirectory(DS_APP)
add_subdirectory(application)
add_subdirectory(lib_queue_on_massive)
add_subdirectory(lib_stack_on_massive)
add_subdirectory(lib_disjoint_set_union)
add_subdirectory(lib_linked_list)
add_subdirectory(lib_double_linked_list)
add_subdirectory(lib_stack_on_list)
add_subdirectory(lib_queue_on_list)
add_subdirectory(lib_multistack)
add_subdirectory(lib_calculator)

option(BTEST "build test?" ON)

if(BTEST)       
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    add_subdirectory("third_party/gtest" EXCLUDE_FROM_ALL)
    enable_testing()
    add_subdirectory(DS_TESTS)
endif()


