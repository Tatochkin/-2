#ifndef ARCHIVEEXCEPTION_H
#define ARCHIVEEXCEPTION_H

#include <exception>  // Базовый класс для исключений
#include <string>     // Для работы со строками

/**
 * Базовый класс для всех исключений архива
 * Наследуется от std::exception для совместимости со стандартной обработкой
 */
class ArchiveException : public std::exception {
private:
    std::string message;  // Сообщение об ошибке

public:
    // Конструктор принимает сообщение об ошибке
    explicit ArchiveException(const std::string& msg);

    // Виртуальный метод what() возвращает сообщение об ошибке
    // noexcept означает, что метод не выбрасывает исключения
    const char* what() const noexcept override;
};

/**
 * Исключение для ошибок валидации (неверное имя, недопустимые символы и т.д.)
 */
class ValidationException : public ArchiveException {
public:
    explicit ValidationException(const std::string& msg);
};

/**
 * Исключение для ошибок доступа (недостаточно прав)
 */
class AccessDeniedException : public ArchiveException {
public:
    explicit AccessDeniedException(const std::string& msg);
};

/**
 * Исключение для ошибок сериализации (ошибка чтения/записи файла, неверный формат)
 */
class SerializationException : public ArchiveException {
public:
    explicit SerializationException(const std::string& msg);
};

#endif