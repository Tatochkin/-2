#include "ArchiveException.h"

// Конструктор базового исключения - сохраняет сообщение об ошибке
ArchiveException::ArchiveException(const std::string& msg) : message(msg) {}

// Метод what() возвращает сообщение в виде C-строки
const char* ArchiveException::what() const noexcept {
    return message.c_str();  // c_str() преобразует std::string в const char*
}

// Конструктор исключения валидации - передаёт сообщение родительскому классу
ValidationException::ValidationException(const std::string& msg)
    : ArchiveException(msg) {
}

// Конструктор исключения доступа - передаёт сообщение родительскому классу
AccessDeniedException::AccessDeniedException(const std::string& msg)
    : ArchiveException(msg) {
}

// Конструктор исключения сериализации - передаёт сообщение родительскому классу
SerializationException::SerializationException(const std::string& msg)
    : ArchiveException(msg) {
}