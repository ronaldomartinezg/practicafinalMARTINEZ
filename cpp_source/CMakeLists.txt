cmake_minimum_required(VERSION 3.16)
project(SmartLib VERSION 2.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Compilar con advertencias máximas (equivalente a -Wall -Wextra)
if(MSVC)
  add_compile_options(/W4)
else()
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# Ejecutable principal
add_executable(smartlib
  main.cpp
)

target_include_directories(smartlib PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
