#include "Serializer.h"
#include "ArchiveException.h"
#include <fstream>  // Для работы с файлами

// Сохранение архива в файл
void Serializer::save(const Directory& root, const std::string& filename) {
    // Открываем файл в бинарном режиме для записи
    std::ofstream ofs(filename, std::ios::binary);
    if (!ofs.is_open()) {
        throw SerializationException("Cannot open file: " + filename);
    }

    // Записываем магическое число (4 байта)
    ofs.write(reinterpret_cast<const char*>(&MAGIC_NUMBER), sizeof(MAGIC_NUMBER));

    // Сохраняем корневую папку (рекурсивно)
    root.serialize(ofs);

    // Проверяем успешность записи
    if (!ofs.good()) {
        throw SerializationException("Serialization failed");
    }
    ofs.close();
}

// Проверка магического числа в начале файла
void Serializer::validateMagicNumber(std::istream& is) {
    uint32_t magic;
    is.read(reinterpret_cast<char*>(&magic), sizeof(magic));

    // Если магическое число не совпадает - файл повреждён или не является архивом
    if (magic != MAGIC_NUMBER) {
        throw SerializationException("Invalid magic number - corrupted archive");
    }
}

// Загрузка архива из файла
std::unique_ptr<Directory> Serializer::load(const std::string& filename) {
    // Открываем файл в бинарном режиме для чтения
    std::ifstream ifs(filename, std::ios::binary);
    if (!ifs.is_open()) {
        throw SerializationException("Cannot open file: " + filename);
    }

    // Проверяем магическое число
    validateMagicNumber(ifs);

    // Создаём корневую папку
    auto root = std::make_unique<Directory>("root", AccessLevel::ADMIN);

    // Десериализуем корневую папку (рекурсивно)
    root->deserialize(ifs);

    // Проверяем, что чтение прошло успешно
    if (!ifs.good() && !ifs.eof()) {
        throw SerializationException("Deserialization failed");
    }
    ifs.close();
    return root;
}