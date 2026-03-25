#pragma once
#ifndef FILE_H
#define FILE_H

#include "Resource.h"  // Наследуемся от Resource

/**
 * Класс файла - наследуется от Resource
 * Хранит расширение, размер и содержимое файла
 */
class File : public Resource {
private:
    std::string extension;   // Расширение файла (например, "txt", "cpp")
    size_t contentSize;      // Размер содержимого в байтах
    std::string content;     // Содержимое файла (для поиска по тексту)

public:
    // Конструктор: name - имя файла, ext - расширение, size - размер, level - уровень доступа
    File(const std::string& name, const std::string& ext,
        size_t size = 0, AccessLevel level = AccessLevel::USER);

    // Геттер для расширения
    std::string getExtension() const;

    // Установка содержимого файла
    void setContent(const std::string& text);

    // Получение содержимого файла
    std::string getContent() const;

    // Переопределённые методы из Resource
    size_t getSize() const override;                    // Возвращает размер файла
    std::string getType() const override;               // Возвращает "File"
    void print(int depth = 0) const override;           // Выводит информацию о файле
    void serialize(std::ostream& os) const override;    // Сохраняет в бинарный поток
    void deserialize(std::istream& is) override;        // Загружает из бинарного потока

    // Поиск текста в содержимом файла
    bool containsText(const std::string& searchStr) const;
};

#endif