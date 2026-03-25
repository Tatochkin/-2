
#include "AccessLevel.h"

// Проверка возможности изменения ресурса
// Пользователь может изменять ресурс, если его уровень >= уровня ресурса
bool AccessChecker::canModify(AccessLevel userLevel, AccessLevel resourceLevel) {
    // Преобразуем перечисление в int для сравнения
    return static_cast<int>(userLevel) >= static_cast<int>(resourceLevel);
}

// Проверка возможности удаления ресурса
// Удалять могут: администратор всегда, или пользователь с уровнем выше уровня ресурса
bool AccessChecker::canDelete(AccessLevel userLevel, AccessLevel resourceLevel) {
    // Администратор может удалять всё
    if (userLevel == AccessLevel::ADMIN) return true;
    // Обычный пользователь может удалять только ресурсы с меньшим или равным уровнем?
    // Здесь: пользователь может удалять только если его уровень строго выше
    return static_cast<int>(userLevel) > static_cast<int>(resourceLevel);
}

// Преобразование уровня доступа в строку для вывода в консоль и CSV
std::string AccessChecker::levelToString(AccessLevel level) {
    switch (level) {
    case AccessLevel::GUEST: return "GUEST";   // Гость
    case AccessLevel::USER:  return "USER";    // Пользователь
    case AccessLevel::ADMIN: return "ADMIN";   // Администратор
    default: return "UNKNOWN";                  // Неизвестный уровень
    }
}