cmake_minimum_required(VERSION 3.5)
project(bracket_tree LANGUAGES CXX)
set(DEFAULT_BUILD_TYPE "Release")
if(NOT CMAKE_CONFIGURATION_TYPES AND NOT CMAKE_BUILD_TYPE)
set(CMAKE_BUILD_TYPE "Release" CACHE STRING "Build type" FORCE)
endif()
set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(bracket_tree StringBrackets.cpp)

if (WIN32)
  target_compile_definitions(bracket_tree PRIVATE WIN32_LEAN_AND_MEAN)
endif()

# ƒл€ удобства тестировани€ на Linux/CI Ч отключаем предупреждение о неиспользуемом includes
if (CMAKE_CXX_COMPILER_ID STREQUAL "GNU" OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  target_compile_options(bracket_tree PRIVATE -Wall -Wextra -Wpedantic)
endif()