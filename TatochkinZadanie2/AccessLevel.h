#pragma once
#ifndef ACCESSLEVEL_H
#define ACCESSLEVEL_H

#include <string>  // ƒл€ работы со строками

/**
 * ѕеречисление уровней доступа
 * GUEST - гость (минимальные права)
 * USER - обычный пользователь
 * ADMIN - администратор (полные права)
 */
enum class AccessLevel {
    GUEST = 0,  // √ость - только чтение
    USER = 1,   // ѕользователь - может создавать и измен€ть свои ресурсы
    ADMIN = 2   // јдминистратор - может делать всЄ
};

/**
 *  ласс дл€ проверки прав доступа
 * —одержит статические методы дл€ проверки возможности выполнени€ операций
 */
class AccessChecker {
public:
    // ѕровер€ет, может ли пользователь измен€ть ресурс
    // userLevel - уровень доступа пользовател€
    // resourceLevel - требуемый уровень доступа ресурса
    static bool canModify(AccessLevel userLevel, AccessLevel resourceLevel);

    // ѕровер€ет, может ли пользователь удал€ть ресурс
    static bool canDelete(AccessLevel userLevel, AccessLevel resourceLevel);

    // ѕреобразует уровень доступа в строку дл€ вывода
    static std::string levelToString(AccessLevel level);
};

#endif