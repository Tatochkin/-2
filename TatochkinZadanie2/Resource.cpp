#include "Resource.h"

// Конструктор: инициализирует имя, дату создания (текущая), уровень доступа
Resource::Resource(const std::string& name, AccessLevel level)
    : name(name),               // Инициализируем имя
    creationDate(),           // Создаём дату (конструктор по умолчанию = текущая)
    accessLevel(level),       // Устанавливаем уровень доступа
    parent(nullptr) {
}        // Родитель пока не известен

// Геттер для имени
std::string Resource::getName() const { return name; }

// Геттер для даты создания
Date Resource::getCreationDate() const { return creationDate; }

// Геттер для уровня доступа
AccessLevel Resource::getAccessLevel() const { return accessLevel; }

// Геттер для родителя
Resource* Resource::getParent() const { return parent; }

// Сеттер для имени
void Resource::setName(const std::string& newName) { name = newName; }

// Сеттер для родителя
void Resource::setParent(Resource* newParent) { parent = newParent; }

// Функтор сравнения по имени
bool Resource::CompareByName::operator()(const std::unique_ptr<Resource>& a,
    const std::unique_ptr<Resource>& b) {
    return a->getName() < b->getName();  // Лексикографическое сравнение строк
}

// Функтор сравнения по размеру
bool Resource::CompareBySize::operator()(const std::unique_ptr<Resource>& a,
    const std::unique_ptr<Resource>& b) {
    return a->getSize() < b->getSize();  // Сравнение числовых значений
}

// Функтор сравнения по дате создания
bool Resource::CompareByDate::operator()(const std::unique_ptr<Resource>& a,
    const std::unique_ptr<Resource>& b) {
    return a->getCreationDate() < b->getCreationDate();  // Сравнение дат
}