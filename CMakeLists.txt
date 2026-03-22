cmake_minimum_required(VERSION 3.10)
project(ultrafetch)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Указываем где будут выходные файлы
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/target)

# Добавляем исполняемый файл с обоими исходниками
add_executable(ultrafetch
    src/main.cpp
    src/OutInfo.cpp
)

# Включаем директорию с исходниками
target_include_directories(ultrafetch PRIVATE src)

# Для использования std::thread
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -pthread")