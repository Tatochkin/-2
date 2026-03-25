#pragma once
#ifndef SERIALIZER_H
#define SERIALIZER_H

#include <string>
#include <memory>
#include "Directory.h"

/**
 * Класс для бинарной сериализации архива
 * Сохраняет и загружает всю структуру в бинарный файл
 */
class Serializer {
private:
    // Магическое число для проверки целостности файла
    // 0x41524348 в ASCII это "ARCH" (ARCHive)
    static const uint32_t MAGIC_NUMBER = 0x41524348;

public:
    // Сохраняет корневую папку в бинарный файл
    static void save(const Directory& root, const std::string& filename);

    // Загружает архив из бинарного файла
    static std::unique_ptr<Directory> load(const std::string& filename);

    // Проверяет магическое число в начале файла
    static void validateMagicNumber(std::istream& is);
};

#endif