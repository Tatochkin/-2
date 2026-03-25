#pragma once
#ifndef ARCHIVEMANAGER_H
#define ARCHIVEMANAGER_H

#include <memory>
#include <string>
#include <vector>
#include "Directory.h"
#include "AccessLevel.h"

/**
 * Главный класс управления архивом
 * Предоставляет интерфейс для всех операций с архивом
 */
class ArchiveManager {
private:
    std::unique_ptr<Directory> root;  // Корневая папка архива
    AccessLevel currentUserLevel;     // Текущий уровень доступа пользователя
    std::string historyLogFile;       // Имя файла для журнала операций

    // Запись операции в журнал
    void logOperation(const std::string& operation, bool success,
        const std::string& details = "") const;

public:
    // Конструктор
    ArchiveManager(AccessLevel userLevel = AccessLevel::USER);

    // Деструктор
    ~ArchiveManager();

    void logOperation(const std::string& operation, bool success, const std::string& details);

    // Управление структурой
    bool createFile(const std::string& path, const std::string& name,
        const std::string& extension, size_t size = 0);
    bool createDirectory(const std::string& path, const std::string& name);
    bool removeResource(const std::string& path);
    bool moveResource(const std::string& from, const std::string& to);
    bool copyResource(const std::string& from, const std::string& to);

    // Поиск и аналитика
    std::vector<Resource*> search(const std::string& nameMask,
        const std::string& extMask = "");
    std::vector<Resource*> searchByDate(const std::string& start,
        const std::string& end);
    std::vector<Resource*> searchByContent(const std::string& text);

    // Вывод информации
    void printTree() const;
    void printStatistics() const;
    void exportToCSV(const std::string& filename);

    // Сохранение и загрузка
    bool save(const std::string& filename);
    bool load(const std::string& filename);

    // Управление доступом
    void setUserLevel(AccessLevel level);
    AccessLevel getUserLevel() const;

    // Сортировка
    void sortByName();
    void sortBySize();
    void sortByDate();

    // Получение корня
    Directory* getRoot();
};

#endif