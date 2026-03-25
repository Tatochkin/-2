# Минимальная версия CMake
cmake_minimum_required(VERSION 3.10)

# Название проекта
project(VirtualArchive)

# Устанавливаем стандарт C++17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Добавляем директорию с заголовочными файлами
include_directories(include)

# Список всех исходных файлов
set(SOURCES
    main.cpp
    src/Date.cpp
    src/AccessLevel.cpp
    src/ArchiveException.cpp
    src/Resource.cpp
    src/File.cpp
    src/Directory.cpp
    src/Serializer.cpp
    src/ArchiveManager.cpp
)

# Создаём исполняемый файл
add_executable(VirtualArchive ${SOURCES})

# Включаем предупреждения компилятора
target_compile_options(VirtualArchive PRIVATE -Wall -Wextra)