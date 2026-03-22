cmake_minimum_required(VERSION 3.10)
project(UltraFetch VERSION 1.0.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Указываем где будут выходные файлы
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/target)

# Опции сборки
option(BUILD_TESTS "Build tests" OFF)

# Добавляем исполняемый файл
add_executable(ultrafetch 
    src/main.cpp
    src/OutInfo.cpp
    src/SystemInfo.cpp
)

# Включаем директорию с исходниками
target_include_directories(ultrafetch PRIVATE src)

# Компиляторные флаги
target_compile_options(ultrafetch PRIVATE 
    -Wall
    -Wextra
    -Wpedantic
)

# Для использования std::thread
target_link_libraries(ultrafetch pthread)

# ============================================
# УСТАНОВКА В СИСТЕМУ
# ============================================

# Установка бинарного файла
install(TARGETS ultrafetch
    RUNTIME DESTINATION bin
    PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE
                GROUP_READ GROUP_EXECUTE
                WORLD_READ WORLD_EXECUTE
)

# Установка man страницы (если создадим позже)
# install(FILES docs/ultrafetch.1 DESTINATION share/man/man1)

# Установка конфигурационного файла по умолчанию
# install(FILES config/ultrafetch.conf DESTINATION etc/ultrafetch)

# Установка desktop entry (если создадим)
# install(FILES res/ultrafetch.desktop DESTINATION share/applications)

# Создание директории для конфигурации пользователя
# configure_file(config/ultrafetch.conf.example config/ultrafetch.conf COPYONLY)

# ============================================
# ПАКЕТ ДЛЯ ARCH LINUX (опционально)
# ============================================

# Установка PKGBUILD для создания пакета
if(EXISTS ${CMAKE_SOURCE_DIR}/PKGBUILD)
    install(FILES PKGBUILD DESTINATION share/ultrafetch)
endif()

# ============================================
# ДОПОЛНИТЕЛЬНЫЕ ЦЕЛИ
# ============================================

# Цель для установки с префиксом
set(CMAKE_INSTALL_PREFIX "/usr/local" CACHE PATH "Installation prefix")

# Цель для создания пакета
set(CPACK_GENERATOR "TGZ")
set(CPACK_PACKAGE_NAME "ultrafetch")
set(CPACK_PACKAGE_VERSION "1.0.0")
set(CPACK_PACKAGE_DESCRIPTION_SUMMARY "Ultrakill style system information fetcher")
set(CPACK_PACKAGE_VENDOR "UltraFetch")
include(CPack)

# Информация о версии для --version
configure_file(
    ${CMAKE_SOURCE_DIR}/version.h.in
    ${CMAKE_BINARY_DIR}/version.h
)

# Добавляем директорию с сгенерированными файлами
target_include_directories(ultrafetch PRIVATE ${CMAKE_BINARY_DIR})