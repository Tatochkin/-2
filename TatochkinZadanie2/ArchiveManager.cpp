#include "ArchiveManager.h"
#include "Serializer.h"
#include "ArchiveException.h"
#include <fstream>
#include <iostream>
#include <chrono>
#include <iomanip>
#include <sstream>
#include <cstdio>
#include "File.h"

// Отключаем предупреждения безопасности для Visual Studio
#ifdef _MSC_VER
#define _CRT_SECURE_NO_WARNINGS
#pragma warning(disable: 4996)
#endif

void ArchiveManager::logOperation(const std::string& operation, bool success, const std::string& details) const
{
}

ArchiveManager::ArchiveManager(AccessLevel userLevel)
    : root(std::make_unique<Directory>("root", AccessLevel::ADMIN)),
    currentUserLevel(userLevel),
    historyLogFile("history.log") {
    logOperation("System started", true);
}

ArchiveManager::~ArchiveManager() {
    logOperation("System shutdown", true);
}

void ArchiveManager::logOperation(const std::string& operation, bool success,
    const std::string& details) {
    std::ofstream log(historyLogFile, std::ios::app);
    if (!log.is_open()) return;

    auto now = std::chrono::system_clock::now();
    auto tt = std::chrono::system_clock::to_time_t(now);

    // Используем localtime_s вместо localtime для безопасности
#ifdef _MSC_VER
    struct tm local_tm;
    localtime_s(&local_tm, &tt);
    log << std::put_time(&local_tm, "%Y-%m-%d %H:%M:%S");
#else
    log << std::put_time(std::localtime(&tt), "%Y-%m-%d %H:%M:%S");
#endif

    log << " [" << (success ? "OK" : "FAIL") << "] " << operation;
    if (!details.empty()) log << " | " << details;
    log << std::endl;
}

Directory* ArchiveManager::getRoot() { return root.get(); }

bool ArchiveManager::createFile(const std::string& path, const std::string& name,
    const std::string& extension, size_t size) {
    try {
        Directory* parent = root.get();
        if (!path.empty()) {
            parent = dynamic_cast<Directory*>(root->findChild(path));
            if (!parent) {
                logOperation("Create file", false, "Path not found");
                return false;
            }
        }

        if (!AccessChecker::canModify(currentUserLevel, parent->getAccessLevel())) {
            throw AccessDeniedException("Cannot create file here");
        }

        auto file = std::make_unique<File>(name, extension, size);
        parent->addChild(std::move(file));
        logOperation("Create file", true, name + "." + extension);
        return true;
    }
    catch (const std::exception& e) {
        logOperation("Create file", false, e.what());
        throw;
    }
}

bool ArchiveManager::createDirectory(const std::string& path, const std::string& name) {
    try {
        Directory* parent = root.get();
        if (!path.empty()) {
            parent = dynamic_cast<Directory*>(root->findChild(path));
            if (!parent) {
                logOperation("Create dir", false, "Path not found");
                return false;
            }
        }

        if (!AccessChecker::canModify(currentUserLevel, parent->getAccessLevel())) {
            throw AccessDeniedException("Cannot create directory here");
        }

        auto dir = std::make_unique<Directory>(name);
        parent->addChild(std::move(dir));
        logOperation("Create dir", true, name);
        return true;
    }
    catch (const std::exception& e) {
        logOperation("Create dir", false, e.what());
        throw;
    }
}

bool ArchiveManager::removeResource(const std::string& path) {
    try {
        size_t lastSlash = path.find_last_of('/');
        std::string parentPath = (lastSlash != std::string::npos) ? path.substr(0, lastSlash) : "";
        std::string resName = (lastSlash != std::string::npos) ? path.substr(lastSlash + 1) : path;

        Directory* parent = root.get();
        if (!parentPath.empty()) {
            parent = dynamic_cast<Directory*>(root->findChild(parentPath));
            if (!parent) return false;
        }

        Resource* target = parent->findChild(resName);
        if (!target) return false;

        if (!AccessChecker::canDelete(currentUserLevel, target->getAccessLevel())) {
            throw AccessDeniedException("Cannot delete this resource");
        }

        parent->removeChild(resName);
        logOperation("Remove", true, resName);
        return true;
    }
    catch (const std::exception& e) {
        logOperation("Remove", false, e.what());
        throw;
    }
}

bool ArchiveManager::moveResource(const std::string& from, const std::string& to) {
    try {
        size_t lastSlashFrom = from.find_last_of('/');
        std::string fromParent = (lastSlashFrom != std::string::npos) ? from.substr(0, lastSlashFrom) : "";
        std::string resName = (lastSlashFrom != std::string::npos) ? from.substr(lastSlashFrom + 1) : from;

        Directory* srcParent = root.get();
        if (!fromParent.empty()) {
            srcParent = dynamic_cast<Directory*>(root->findChild(fromParent));
        }

        Directory* dstParent = dynamic_cast<Directory*>(root->findChild(to));
        if (!srcParent || !dstParent) return false;

        Resource* target = srcParent->findChild(resName);
        if (!target) return false;

        if (!AccessChecker::canModify(currentUserLevel, target->getAccessLevel())) {
            throw AccessDeniedException("Cannot move this resource");
        }

        srcParent->moveChild(resName, dstParent);
        logOperation("Move", true, from + " -> " + to);
        return true;
    }
    catch (const std::exception& e) {
        logOperation("Move", false, e.what());
        throw;
    }
}

bool ArchiveManager::copyResource(const std::string& from, const std::string& to) {
    try {
        size_t lastSlash = from.find_last_of('/');
        std::string fromParent = (lastSlash != std::string::npos) ? from.substr(0, lastSlash) : "";
        std::string resName = (lastSlash != std::string::npos) ? from.substr(lastSlash + 1) : from;

        Directory* srcParent = root.get();
        if (!fromParent.empty()) {
            srcParent = dynamic_cast<Directory*>(root->findChild(fromParent));
        }

        Directory* dstParent = dynamic_cast<Directory*>(root->findChild(to));
        if (!srcParent || !dstParent) return false;

        Resource* target = srcParent->findChild(resName);
        if (!target) return false;

        if (target->getType() == "Directory") {
            auto copy = dynamic_cast<Directory*>(target)->deepCopy();
            dstParent->addChild(std::move(copy));
        }
        else {
            auto* f = dynamic_cast<File*>(target);
            auto fileCopy = std::make_unique<File>(
                f->getName(), f->getExtension(),
                f->getSize(), f->getAccessLevel());
            fileCopy->setContent(f->getContent());
            dstParent->addChild(std::move(fileCopy));
        }

        logOperation("Copy", true, from + " -> " + to);
        return true;
    }
    catch (const std::exception& e) {
        logOperation("Copy", false, e.what());
        throw;
    }
}

std::vector<Resource*> ArchiveManager::search(const std::string& nameMask,
    const std::string& extMask) {
    return root->searchByMask(nameMask, extMask);
}

std::vector<Resource*> ArchiveManager::searchByDate(const std::string& start,
    const std::string& end) {
    int y1, m1, d1, y2, m2, d2;

    // Используем sscanf_s вместо sscanf для безопасности в Visual Studio
#ifdef _MSC_VER
    sscanf_s(start.c_str(), "%d-%d-%d", &y1, &m1, &d1);
    sscanf_s(end.c_str(), "%d-%d-%d", &y2, &m2, &d2);
#else
    sscanf(start.c_str(), "%d-%d-%d", &y1, &m1, &d1);
    sscanf(end.c_str(), "%d-%d-%d", &y2, &m2, &d2);
#endif

    Date startDate(y1, m1, d1);
    Date endDate(y2, m2, d2);
    return root->searchByDateRange(startDate, endDate);
}

std::vector<Resource*> ArchiveManager::searchByContent(const std::string& text) {
    return root->searchByContent(text);
}

void ArchiveManager::printTree() const {
    root->printTree();
}

void ArchiveManager::printStatistics() const {
    std::cout << "\n=== STATISTICS ===\n";
    std::cout << "Total size: " << root->getSize() << " bytes\n";
    std::cout << "Files: " << root->getFileCount() << "\n";
    std::cout << "Directories: " << root->getDirectoryCount() << "\n";
    std::cout << "Avg file size: " << root->getAverageFileSize() << " bytes\n";
    std::cout << "User level: " << AccessChecker::levelToString(currentUserLevel) << "\n";
    logOperation("Statistics", true);
}

void ArchiveManager::exportToCSV(const std::string& filename) {
    root->exportToCSV(filename);
    logOperation("Export CSV", true, filename);
}

bool ArchiveManager::save(const std::string& filename) {
    try {
        Serializer::save(*root, filename);
        logOperation("Save", true, filename);
        return true;
    }
    catch (const std::exception& e) {
        logOperation("Save", false, e.what());
        return false;
    }
}

bool ArchiveManager::load(const std::string& filename) {
    try {
        auto loaded = Serializer::load(filename);
        if (loaded) {
            root = std::move(loaded);
            logOperation("Load", true, filename);
            return true;
        }
        return false;
    }
    catch (const std::exception& e) {
        logOperation("Load", false, e.what());
        throw;
    }
}

void ArchiveManager::setUserLevel(AccessLevel level) {
    currentUserLevel = level;
    logOperation("User level changed", true, AccessChecker::levelToString(level));
}

AccessLevel ArchiveManager::getUserLevel() const { return currentUserLevel; }

void ArchiveManager::sortByName() {
    root->sortByName();
    logOperation("Sort by name", true);
}

void ArchiveManager::sortBySize() {
    root->sortBySize();
    logOperation("Sort by size", true);
}

void ArchiveManager::sortByDate() {
    root->sortByDate();
    logOperation("Sort by date", true);
}