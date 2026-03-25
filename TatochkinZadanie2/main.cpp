#include <iostream>      // Для ввода/вывода в консоль
#include <string>        // Для работы со строками
#include <limits>        // Для очистки потока ввода
#include "ArchiveManager.h"      // Главный класс управления архивом
#include "ArchiveException.h"    // Классы исключений

/**
 * Вывод меню программы в консоль
 */
void printMenu() {
    std::cout << "\n??????????????????????????????????????????\n";
    std::cout << "?       VIRTUAL ARCHIVE SYSTEM v1.0      ?\n";
    std::cout << "??????????????????????????????????????????\n";
    std::cout << "? 1.  Create file                        ?\n";
    std::cout << "? 2.  Create directory                   ?\n";
    std::cout << "? 3.  Remove resource                    ?\n";
    std::cout << "? 4.  Move resource                      ?\n";
    std::cout << "? 5.  Copy resource                      ?\n";
    std::cout << "? 6.  Show tree structure                ?\n";
    std::cout << "? 7.  Search by mask                     ?\n";
    std::cout << "? 8.  Search by date range               ?\n";
    std::cout << "? 9.  Search by content                  ?\n";
    std::cout << "? 10. Show statistics                    ?\n";
    std::cout << "? 11. Export to CSV                      ?\n";
    std::cout << "? 12. Sort by name                       ?\n";
    std::cout << "? 13. Sort by size                       ?\n";
    std::cout << "? 14. Sort by date                       ?\n";
    std::cout << "? 15. Save archive                       ?\n";
    std::cout << "? 16. Load archive                       ?\n";
    std::cout << "? 17. Exit                               ?\n";
    std::cout << "??????????????????????????????????????????\n";
    std::cout << "Choice: ";
}

/**
 * Проверка имени на наличие запрещённых символов
 * Запрещённые символы: \ / : * ? " < > |
 */
bool validateName(const std::string& name) {
    // Строка с запрещёнными символами
    std::string forbidden = "\\/:*?\"<>|";

    // Проверяем каждый символ имени
    for (char c : name) {
        if (forbidden.find(c) != std::string::npos) {
            return false;  // Найден запрещённый символ
        }
    }
    return !name.empty();  // Имя не должно быть пустым
}

/**
 * Главная функция программы
 */
int main() {
    try {
        // Создаём менеджер архива с уровнем доступа ADMIN
        ArchiveManager manager(AccessLevel::ADMIN);
        int choice;
        std::string input;

        std::cout << "\n=== Virtual Archive System ===\n";
        std::cout << "Type 'help' for commands\n";

        // Главный цикл программы
        while (true) {
            printMenu();
            std::getline(std::cin, input);  // Читаем ввод пользователя

            // Проверяем команду help
            if (input == "help") {
                printMenu();
                continue;
            }

            // Преобразуем ввод в число
            try {
                choice = std::stoi(input);
            }
            catch (...) {
                std::cout << "Invalid input. Please enter a number (1-17)\n";
                continue;
            }

            // Обработка выбранного пункта меню
            try {
                switch (choice) {
                case 1: {  // Создание файла
                    std::string path, name, ext;
                    std::cout << "Parent path (empty for root): ";
                    std::getline(std::cin, path);
                    std::cout << "File name: ";
                    std::getline(std::cin, name);
                    if (!validateName(name)) {
                        std::cout << "Invalid name! Forbidden characters: \\ / : * ? \" < > |\n";
                        break;
                    }
                    std::cout << "Extension: ";
                    std::getline(std::cin, ext);
                    if (manager.createFile(path, name, ext)) {
                        std::cout << "? File created successfully\n";
                    }
                    else {
                        std::cout << "? Failed to create file\n";
                    }
                    break;
                }

                case 2: {  // Создание папки
                    std::string path, name;
                    std::cout << "Parent path (empty for root): ";
                    std::getline(std::cin, path);
                    std::cout << "Directory name: ";
                    std::getline(std::cin, name);
                    if (!validateName(name)) {
                        std::cout << "Invalid name! Forbidden characters: \\ / : * ? \" < > |\n";
                        break;
                    }
                    if (manager.createDirectory(path, name)) {
                        std::cout << "? Directory created successfully\n";
                    }
                    else {
                        std::cout << "? Failed to create directory\n";
                    }
                    break;
                }

                case 3: {  // Удаление ресурса
                    std::string path;
                    std::cout << "Resource path: ";
                    std::getline(std::cin, path);
                    if (manager.removeResource(path)) {
                        std::cout << "? Resource removed successfully\n";
                    }
                    else {
                        std::cout << "? Failed to remove resource\n";
                    }
                    break;
                }

                case 4: {  // Перемещение ресурса
                    std::string from, to;
                    std::cout << "Source path: ";
                    std::getline(std::cin, from);
                    std::cout << "Destination path: ";
                    std::getline(std::cin, to);
                    if (manager.moveResource(from, to)) {
                        std::cout << "? Resource moved successfully\n";
                    }
                    else {
                        std::cout << "? Failed to move resource\n";
                    }
                    break;
                }

                case 5: {  // Копирование ресурса
                    std::string from, to;
                    std::cout << "Source path: ";
                    std::getline(std::cin, from);
                    std::cout << "Destination path: ";
                    std::getline(std::cin, to);
                    if (manager.copyResource(from, to)) {
                        std::cout << "? Resource copied successfully\n";
                    }
                    else {
                        std::cout << "? Failed to copy resource\n";
                    }
                    break;
                }

                case 6:  // Показать дерево
                    std::cout << "\nArchive Structure:\n";
                    std::cout << "?????????????????????????????????\n";
                    manager.printTree();
                    break;

                case 7: {  // Поиск по маске
                    std::string mask, extMask;
                    std::cout << "Name mask: ";
                    std::getline(std::cin, mask);
                    std::cout << "Extension mask (optional): ";
                    std::getline(std::cin, extMask);
                    auto results = manager.search(mask, extMask);
                    std::cout << "Found " << results.size() << " resources:\n";
                    for (auto* r : results) {
                        std::cout << "  ?? " << r->getName() << "\n";
                    }
                    break;
                }

                case 8: {  // Поиск по дате
                    std::string start, end;
                    std::cout << "Start date (YYYY-MM-DD): ";
                    std::getline(std::cin, start);
                    std::cout << "End date (YYYY-MM-DD): ";
                    std::getline(std::cin, end);
                    auto results = manager.searchByDate(start, end);
                    std::cout << "Found " << results.size() << " resources:\n";
                    for (auto* r : results) {
                        std::cout << "  " << r->getType() << ": " << r->getName()
                            << " (" << r->getCreationDate().toString() << ")\n";
                    }
                    break;
                }

                case 9: {  // Поиск по содержимому
                    std::string text;
                    std::cout << "Search text: ";
                    std::getline(std::cin, text);
                    auto results = manager.searchByContent(text);
                    std::cout << "Found " << results.size() << " files containing text:\n";
                    for (auto* r : results) {
                        std::cout << "  ?? " << r->getName() << "\n";
                    }
                    break;
                }

                case 10:  // Статистика
                    manager.printStatistics();
                    break;

                case 11: {  // Экспорт в CSV
                    std::string filename;
                    std::cout << "CSV filename: ";
                    std::getline(std::cin, filename);
                    manager.exportToCSV(filename);
                    std::cout << "? Exported to " << filename << "\n";
                    break;
                }

                case 12:  // Сортировка по имени
                    manager.sortByName();
                    std::cout << "? Sorted by name\n";
                    break;

                case 13:  // Сортировка по размеру
                    manager.sortBySize();
                    std::cout << "? Sorted by size\n";
                    break;

                case 14:  // Сортировка по дате
                    manager.sortByDate();
                    std::cout << "? Sorted by date\n";
                    break;

                case 15: {  // Сохранение архива
                    std::string filename;
                    std::cout << "Archive filename: ";
                    std::getline(std::cin, filename);
                    if (manager.save(filename)) {
                        std::cout << "? Archive saved to " << filename << "\n";
                    }
                    else {
                        std::cout << "? Failed to save archive\n";
                    }
                    break;
                }

                case 16: {  // Загрузка архива
                    std::string filename;
                    std::cout << "Archive filename: ";
                    std::getline(std::cin, filename);
                    if (manager.load(filename)) {
                        std::cout << "? Archive loaded from " << filename << "\n";
                    }
                    else {
                        std::cout << "? Failed to load archive\n";
                    }
                    break;
                }

                case 17:  // Выход
                    std::cout << "Goodbye!\n";
                    return 0;

                default:
                    std::cout << "Invalid choice. Please enter 1-17\n";
                }
            }
            // Обработка специфических исключений архива
            catch (const AccessDeniedException& e) {
                std::cout << "? Access denied: " << e.what() << "\n";
            }
            catch (const ValidationException& e) {
                std::cout << "? Validation error: " << e.what() << "\n";
            }
            catch (const SerializationException& e) {
                std::cout << "?? Serialization error: " << e.what() << "\n";
            }
            catch (const ArchiveException& e) {
                std::cout << "? Archive error: " << e.what() << "\n";
            }
            catch (const std::exception& e) {
                std::cout << "? Error: " << e.what() << "\n";
            }
        }
    }
    // Обработка фатальных ошибок при инициализации
    catch (const std::exception& e) {
        std::cout << "Fatal error: " << e.what() << "\n";
        return 1;
    }

    return 0;
}