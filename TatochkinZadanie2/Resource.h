#pragma once
#ifndef RESOURCE_H
#define RESOURCE_H

#include <string>      // Для работы со строками
#include <memory>      // Для std::unique_ptr
#include "Date.h"      // Для работы с датами
#include "AccessLevel.h"  // Для уровней доступа

/**
 * Абстрактный базовый класс для всех ресурсов архива
 * Файлы и папки наследуются от этого класса
 * Содержит общие поля и виртуальные методы
 */
class Resource {
protected:
    std::string name;           // Имя ресурса
    Date creationDate;          // Дата создания
    AccessLevel accessLevel;    // Уровень доступа к ресурсу
    Resource* parent;           // Указатель на родительскую папку

public:
    // Конструктор: name - имя, level - уровень доступа
    Resource(const std::string& name, AccessLevel level = AccessLevel::USER);

    // Виртуальный деструктор для корректного удаления наследников
    virtual ~Resource() = default;

    // Геттеры (методы для получения значений полей)
    std::string getName() const;
    Date getCreationDate() const;
    AccessLevel getAccessLevel() const;
    Resource* getParent() const;

    // Сеттеры (методы для установки значений полей)
    void setName(const std::string& newName);
    void setParent(Resource* newParent);

    // Чисто виртуальные методы (должны быть реализованы в наследниках)
    virtual size_t getSize() const = 0;           // Получить размер
    virtual std::string getType() const = 0;      // Получить тип ("File" или "Directory")
    virtual void print(int depth = 0) const = 0;  // Вывести структуру с отступами
    virtual void serialize(std::ostream& os) const = 0;  // Сохранить в бинарный поток
    virtual void deserialize(std::istream& is) = 0;      // Загрузить из бинарного потока

    /**
     * Структуры-функторы для сортировки
     * Используются для динамического выбора критерия сортировки
     */
    struct CompareByName {
        bool operator()(const std::unique_ptr<Resource>& a,
            const std::unique_ptr<Resource>& b);
    };

    struct CompareBySize {
        bool operator()(const std::unique_ptr<Resource>& a,
            const std::unique_ptr<Resource>& b);
    };

    struct CompareByDate {
        bool operator()(const std::unique_ptr<Resource>& a,
            const std::unique_ptr<Resource>& b);
    };
};

#endif