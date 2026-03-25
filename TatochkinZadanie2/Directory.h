#pragma once
#ifndef DIRECTORY_H
#define DIRECTORY_H

#include "Resource.h"
#include <vector>      // Для хранения списка дочерних элементов
#include <memory>      // Для std::unique_ptr

/**
 * Класс папки (директории) - наследуется от Resource
 * Содержит вектор дочерних элементов (файлов и подпапок)
 */
class Directory : public Resource {
private:
    // Вектор умных указателей на дочерние ресурсы
    // unique_ptr обеспечивает автоматическое освобождение памяти
    std::vector<std::unique_ptr<Resource>> children;

public:
    // Конструктор папки
    Directory(const std::string& name, AccessLevel level = AccessLevel::USER);

    // Добавление дочернего ресурса
    void addChild(std::unique_ptr<Resource> child);

    // Удаление дочернего ресурса по имени
    bool removeChild(const std::string& name);

    // Поиск дочернего ресурса по имени (возвращает сырой указатель)
    Resource* findChild(const std::string& name) const;

    // Перемещение дочернего ресурса в другую папку
    bool moveChild(const std::string& name, Directory* newParent);

    // Глубокое копирование папки (создаёт полную копию всей структуры)
    std::unique_ptr<Directory> deepCopy() const;

    // Переопределённые методы из Resource
    size_t getSize() const override;           // Суммирует размер всех файлов внутри
    size_t getFileCount() const;               // Подсчитывает количество файлов
    size_t getDirectoryCount() const;          // Подсчитывает количество подпапок
    double getAverageFileSize() const;         // Средний размер файла

    std::string getType() const override;      // Возвращает "Directory"
    void print(int depth = 0) const override;  // Выводит структуру с отступами
    void printTree() const;                    // Выводит всё дерево

    void serialize(std::ostream& os) const override;   // Сохраняет в бинарный поток
    void deserialize(std::istream& is) override;       // Загружает из бинарного потока

    // Методы поиска
    std::vector<Resource*> searchByMask(const std::string& nameMask,
        const std::string& extMask = "");
    std::vector<Resource*> searchByDateRange(const Date& start, const Date& end);
    std::vector<Resource*> searchByContent(const std::string& text);

    // Методы сортировки
    void sortByName();      // Сортировка по имени
    void sortBySize();      // Сортировка по размеру
    void sortByDate();      // Сортировка по дате создания

    // Экспорт в CSV файл
    void exportToCSV(const std::string& filename) const;

    // Геттер для дочерних элементов (константная ссылка)
    const std::vector<std::unique_ptr<Resource>>& getChildren() const;
};

#endif