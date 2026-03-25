#include "File.h"
#include <iostream>  // Для вывода в консоль

// Конструктор файла
File::File(const std::string& name, const std::string& ext, size_t size, AccessLevel level)
    : Resource(name, level),      // Вызываем конструктор родительского класса
    extension(ext),             // Инициализируем расширение
    contentSize(size),          // Инициализируем размер
    content("") {
}              // Содержимое пока пустое

// Геттер для расширения
std::string File::getExtension() const { return extension; }

// Установка содержимого файла
void File::setContent(const std::string& text) {
    content = text;               // Сохраняем текст
    contentSize = text.size();    // Обновляем размер
}

// Получение содержимого файла
std::string File::getContent() const { return content; }

// Получение размера файла
size_t File::getSize() const { return contentSize; }

// Получение типа ресурса
std::string File::getType() const { return "File"; }

// Вывод информации о файле в консоль
void File::print(int depth) const {
    // Выводим отступы в зависимости от глубины вложенности
    for (int i = 0; i < depth; ++i) std::cout << "  ";
    // Выводим: иконка, имя.расширение, размер, уровень доступа
    std::cout << " 1 " << name << "." << extension
        << " (" << contentSize << " bytes) ["
        << AccessChecker::levelToString(accessLevel) << "]\n";
}

// Сериализация файла в бинарный поток
void File::serialize(std::ostream& os) const {
    char type = 'F';  // Идентификатор типа: 'F' означает File
    os.write(&type, sizeof(type));  // Записываем идентификатор

    // Записываем длину имени и само имя
    size_t nameLen = name.size();
    os.write(reinterpret_cast<const char*>(&nameLen), sizeof(nameLen));
    os.write(name.c_str(), nameLen);

    // Записываем дату создания
    creationDate.serialize(os);

    // Записываем уровень доступа
    int level = static_cast<int>(accessLevel);
    os.write(reinterpret_cast<const char*>(&level), sizeof(level));

    // Записываем длину расширения и само расширение
    size_t extLen = extension.size();
    os.write(reinterpret_cast<const char*>(&extLen), sizeof(extLen));
    os.write(extension.c_str(), extLen);

    // Записываем размер содержимого и само содержимое
    os.write(reinterpret_cast<const char*>(&contentSize), sizeof(contentSize));
    if (contentSize > 0) {
        os.write(content.c_str(), contentSize);
    }
}

// Десериализация файла из бинарного потока
void File::deserialize(std::istream& is) {
    // Считываем длину имени и само имя
    size_t nameLen;
    is.read(reinterpret_cast<char*>(&nameLen), sizeof(nameLen));
    name.resize(nameLen);
    is.read(&name[0], nameLen);

    // Считываем дату создания
    creationDate.deserialize(is);

    // Считываем уровень доступа
    int level;
    is.read(reinterpret_cast<char*>(&level), sizeof(level));
    accessLevel = static_cast<AccessLevel>(level);

    // Считываем длину расширения и само расширение
    size_t extLen;
    is.read(reinterpret_cast<char*>(&extLen), sizeof(extLen));
    extension.resize(extLen);
    is.read(&extension[0], extLen);

    // Считываем размер содержимого и само содержимое
    is.read(reinterpret_cast<char*>(&contentSize), sizeof(contentSize));
    if (contentSize > 0) {
        content.resize(contentSize);
        is.read(&content[0], contentSize);
    }
}

// Поиск текста в содержимом файла
bool File::containsText(const std::string& searchStr) const {
    // Используем метод find, который возвращает позицию или npos
    return content.find(searchStr) != std::string::npos;
}