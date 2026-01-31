cmake_minimum_required(VERSION 3.20)
project(infotecs_lib_project)

set(CMAKE_CXX_STANDARD 17)

# 1. СОЗДАНИЕ БИБЛИОТЕКИ
# Мы берем файл реализации из папки src
add_library(infotecs_lib SHARED src/Logger.cpp)

# 2. НАСТРОЙКИ
# Говорим, что заголовочные файлы (.h) лежат в папке include
target_include_directories(infotecs_lib PUBLIC include)

# Включаем макрос для экспорта функций (чтобы они были видны снаружи)
target_compile_definitions(infotecs_lib PRIVATE LOGGER_EXPORTS)