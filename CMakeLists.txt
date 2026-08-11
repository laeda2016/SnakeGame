cmake_minimum_required(VERSION 3.5)

project(SnakeGame)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_AUTOMOC ON) # Включаем автоматическую генерацию MOC для Qt

find_package(Qt6 COMPONENTS Widgets REQUIRED)

add_executable(SnakeGame main.cpp Snake.cpp Snake.h)

target_link_libraries(SnakeGame Qt6::Widgets)