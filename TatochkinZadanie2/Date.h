#ifndef DATE_H  // Защита от многократного включения заголовочного файла
#define DATE_H

#include <string>  // Для работы со строками

/**
 * Класс для работы с датой
 * Хранит год, месяц и день
 */
class Date {
private:
    int year;   // Год (например, 2024)
    int month;  // Месяц (1-12)
    int day;    // День (1-31)

public:
    // Конструктор по умолчанию - устанавливает текущую дату
    Date();

    // Конструктор с параметрами - устанавливает указанную дату
    Date(int y, int m, int d);

    // Геттеры для получения значений полей
    int getYear() const;   // Возвращает год
    int getMonth() const;  // Возвращает месяц
    int getDay() const;    // Возвращает день

    // Преобразует дату в строку формата "YYYY-MM-DD"
    std::string toString() const;

    // Операторы сравнения для сортировки и поиска по датам
    bool operator==(const Date& other) const;   // Равно
    bool operator!=(const Date& other) const;   // Не равно
    bool operator<(const Date& other) const;    // Меньше
    bool operator<=(const Date& other) const;   // Меньше или равно
    bool operator>(const Date& other) const;    // Больше
    bool operator>=(const Date& other) const;   // Больше или равно

    // Методы для бинарной сериализации (сохранения/загрузки в файл)
    void serialize(std::ostream& os) const;     // Записывает дату в бинарный поток
    void deserialize(std::istream& is);         // Считывает дату из бинарного потока
};

#endif  // Конец защиты от многократного включения