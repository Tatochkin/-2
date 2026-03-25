#include "Directory.h"
#include "File.h"
#include <iostream>
#include <fstream>
#include <algorithm>
#include <functional>

// Конструктор папки
Directory::Directory(const std::string& name, AccessLevel level)
    : Resource(name, level) {
}  // Вызываем конструктор родителя

// Добавление дочернего ресурса
void Directory::addChild(std::unique_ptr<Resource> child) {
    child->setParent(this);           // Устанавливаем себя как родителя
    children.push_back(std::move(child));  // Перемещаем в вектор
}

// Удаление дочернего ресурса по имени
bool Directory::removeChild(const std::string& name) {
    // Ищем элемент с таким именем
    auto it = std::find_if(children.begin(), children.end(),
        [&name](const std::unique_ptr<Resource>& child) {
            return child->getName() == name;
        });

    // Если нашли, удаляем
    if (it != children.end()) {
        children.erase(it);  // unique_ptr сам освободит память
        return true;
    }
    return false;
}

// Поиск дочернего ресурса по имени
Resource* Directory::findChild(const std::string& name) const {
    for (const auto& child : children) {
        if (child->getName() == name) {
            return child.get();  // Возвращаем сырой указатель
        }
    }
    return nullptr;  // Не найдено
}

// Перемещение ресурса в другую папку
bool Directory::moveChild(const std::string& name, Directory* newParent) {
    // Проверяем существование ресурса и нового родителя
    Resource* child = findChild(name);
    if (!child || !newParent) return false;

    // Ищем итератор на ресурс
    auto it = std::find_if(children.begin(), children.end(),
        [&name](const std::unique_ptr<Resource>& c) {
            return c->getName() == name;
        });

    // Перемещаем умный указатель в новую папку
    if (it != children.end()) {
        newParent->addChild(std::move(*it));  // Перемещаем
        children.erase(it);                   // Удаляем из текущей
        return true;
    }
    return false;
}

// Глубокое копирование папки (рекурсивно)
std::unique_ptr<Directory> Directory::deepCopy() const {
    // Создаём новую папку с тем же именем и уровнем доступа
    auto copy = std::make_unique<Directory>(name, accessLevel);

    // Копируем всех детей
    for (const auto& child : children) {
        if (child->getType() == "File") {
            // Копируем файл
            auto* f = dynamic_cast<File*>(child.get());
            auto fileCopy = std::make_unique<File>(
                f->getName(), f->getExtension(),
                f->getSize(), f->getAccessLevel());
            fileCopy->setContent(f->getContent());
            copy->addChild(std::move(fileCopy));
        }
        else {
            // Рекурсивно копируем подпапку
            auto* d = dynamic_cast<Directory*>(child.get());
            copy->addChild(d->deepCopy());
        }
    }
    return copy;
}

// Получение общего размера всех файлов в папке (рекурсивно)
size_t Directory::getSize() const {
    size_t total = 0;
    for (const auto& child : children) {
        total += child->getSize();  // Рекурсивный вызов getSize()
    }
    return total;
}

// Подсчёт количества файлов (рекурсивно)
size_t Directory::getFileCount() const {
    size_t count = 0;
    for (const auto& child : children) {
        if (child->getType() == "File") {
            count++;
        }
        else {
            // Рекурсивно обходим подпапку
            count += dynamic_cast<Directory*>(child.get())->getFileCount();
        }
    }
    return count;
}

// Подсчёт количества подпапок (рекурсивно)
size_t Directory::getDirectoryCount() const {
    size_t count = 0;
    for (const auto& child : children) {
        if (child->getType() == "Directory") {
            count++;
            // Рекурсивно обходим подпапку
            count += dynamic_cast<Directory*>(child.get())->getDirectoryCount();
        }
    }
    return count;
}

// Средний размер файла
double Directory::getAverageFileSize() const {
    size_t files = getFileCount();
    if (files == 0) return 0;  // Защита от деления на ноль
    return static_cast<double>(getSize()) / files;
}

// Получение типа ресурса
std::string Directory::getType() const { return "Directory"; }

// Вывод папки с отступами
void Directory::print(int depth) const {
    // Выводим отступы
    for (int i = 0; i < depth; ++i) std::cout << "  ";
    // Выводим иконку, имя и уровень доступа
    std::cout << "📁 " << name << " ["
        << AccessChecker::levelToString(accessLevel) << "]\n";
    // Рекурсивно выводим всех детей
    for (const auto& child : children) {
        child->print(depth + 1);
    }
}

// Вывод всего дерева
void Directory::printTree() const {
    print(0);  // Начинаем с глубины 0
}

// Сериализация папки в бинарный поток
void Directory::serialize(std::ostream& os) const {
    char type = 'D';  // Идентификатор типа: 'D' означает Directory
    os.write(&type, sizeof(type));

    // Записываем имя
    size_t nameLen = name.size();
    os.write(reinterpret_cast<const char*>(&nameLen), sizeof(nameLen));
    os.write(name.c_str(), nameLen);

    // Записываем дату
    creationDate.serialize(os);

    // Записываем уровень доступа
    int level = static_cast<int>(accessLevel);
    os.write(reinterpret_cast<const char*>(&level), sizeof(level));

    // Записываем количество детей
    size_t childCount = children.size();
    os.write(reinterpret_cast<const char*>(&childCount), sizeof(childCount));

    // Рекурсивно записываем всех детей
    for (const auto& child : children) {
        child->serialize(os);
    }
}

// Десериализация папки из бинарного потока
void Directory::deserialize(std::istream& is) {
    // Считываем имя
    size_t nameLen;
    is.read(reinterpret_cast<char*>(&nameLen), sizeof(nameLen));
    name.resize(nameLen);
    is.read(&name[0], nameLen);

    // Считываем дату
    creationDate.deserialize(is);

    // Считываем уровень доступа
    int level;
    is.read(reinterpret_cast<char*>(&level), sizeof(level));
    accessLevel = static_cast<AccessLevel>(level);

    // Считываем количество детей
    size_t childCount;
    is.read(reinterpret_cast<char*>(&childCount), sizeof(childCount));

    // Очищаем текущий список детей
    children.clear();

    // Рекурсивно считываем всех детей
    for (size_t i = 0; i < childCount; ++i) {
        char type;
        is.read(&type, sizeof(type));

        if (type == 'F') {  // Это файл
            auto file = std::make_unique<File>("", "");
            file->deserialize(is);
            file->setParent(this);
            children.push_back(std::move(file));
        }
        else if (type == 'D') {  // Это папка
            auto dir = std::make_unique<Directory>("");
            dir->deserialize(is);
            dir->setParent(this);
            children.push_back(std::move(dir));
        }
    }
}

// Поиск по маске имени и расширения
std::vector<Resource*> Directory::searchByMask(const std::string& nameMask,
    const std::string& extMask) {
    std::vector<Resource*> results;

    for (auto& child : children) {
        if (child->getType() == "File") {
            File* f = dynamic_cast<File*>(child.get());
            // Проверяем соответствие маске имени
            if (f->getName().find(nameMask) != std::string::npos) {
                // Проверяем соответствие маске расширения
                if (extMask.empty() || f->getExtension().find(extMask) != std::string::npos) {
                    results.push_back(f);
                }
            }
        }
        else {
            // Рекурсивно ищем в подпапках
            auto subResults = dynamic_cast<Directory*>(child.get())
                ->searchByMask(nameMask, extMask);
            results.insert(results.end(), subResults.begin(), subResults.end());
        }
    }
    return results;
}

// Поиск по диапазону дат
std::vector<Resource*> Directory::searchByDateRange(const Date& start, const Date& end) {
    std::vector<Resource*> results;

    for (auto& child : children) {
        // Проверяем дату создания текущего ресурса
        if (child->getCreationDate() >= start && child->getCreationDate() <= end) {
            results.push_back(child.get());
        }
        // Рекурсивно ищем в подпапках
        if (child->getType() == "Directory") {
            auto subResults = dynamic_cast<Directory*>(child.get())
                ->searchByDateRange(start, end);
            results.insert(results.end(), subResults.begin(), subResults.end());
        }
    }
    return results;
}

// Поиск по содержимому файлов
std::vector<Resource*> Directory::searchByContent(const std::string& text) {
    std::vector<Resource*> results;

    for (auto& child : children) {
        if (child->getType() == "File") {
            File* f = dynamic_cast<File*>(child.get());
            if (f->containsText(text)) {
                results.push_back(f);
            }
        }
        else {
            // Рекурсивно ищем в подпапках
            auto subResults = dynamic_cast<Directory*>(child.get())
                ->searchByContent(text);
            results.insert(results.end(), subResults.begin(), subResults.end());
        }
    }
    return results;
}

// Сортировка по имени (рекурсивно)
void Directory::sortByName() {
    std::sort(children.begin(), children.end(), Resource::CompareByName());
    // Рекурсивно сортируем подпапки
    for (auto& child : children) {
        if (child->getType() == "Directory") {
            dynamic_cast<Directory*>(child.get())->sortByName();
        }
    }
}

// Сортировка по размеру (рекурсивно)
void Directory::sortBySize() {
    std::sort(children.begin(), children.end(), Resource::CompareBySize());
    for (auto& child : children) {
        if (child->getType() == "Directory") {
            dynamic_cast<Directory*>(child.get())->sortBySize();
        }
    }
}

// Сортировка по дате (рекурсивно)
void Directory::sortByDate() {
    std::sort(children.begin(), children.end(), Resource::CompareByDate());
    for (auto& child : children) {
        if (child->getType() == "Directory") {
            dynamic_cast<Directory*>(child.get())->sortByDate();
        }
    }
}

// Экспорт в CSV файл
void Directory::exportToCSV(const std::string& filename) const {
    std::ofstream file(filename);
    if (!file.is_open()) return;

    // Заголовки CSV
    file << "Type,Name,Size,AccessLevel,CreationDate\n";

    // Рекурсивная лямбда-функция для обхода дерева
    std::function<void(const Directory*, const std::string&)> traverse =
        [&](const Directory* dir, const std::string& path) {
        for (const auto& child : dir->getChildren()) {
            std::string fullPath = path + "/" + child->getName();
            // Записываем строку в CSV
            file << child->getType() << ","
                << fullPath << ","
                << child->getSize() << ","
                << AccessChecker::levelToString(child->getAccessLevel()) << ","
                << child->getCreationDate().toString() << "\n";

            // Если это папка, обходим её рекурсивно
            if (child->getType() == "Directory") {
                traverse(dynamic_cast<Directory*>(child.get()), fullPath);
            }
        }
        };

    traverse(this, name);
    file.close();
}

// Геттер для дочерних элементов (константная ссылка)
const std::vector<std::unique_ptr<Resource>>& Directory::getChildren() const {
    return children;
}