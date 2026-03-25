#include "Date.h"
#include <sstream>
#include <iomanip>
#include <chrono>

// Отключаем предупреждения безопасности для Visual Studio
#ifdef _MSC_VER
#define _CRT_SECURE_NO_WARNINGS
#pragma warning(disable: 4996)
#endif

Date::Date() {
    auto now = std::chrono::system_clock::now();
    auto tt = std::chrono::system_clock::to_time_t(now);

    // Используем localtime_s вместо localtime для безопасности
#ifdef _MSC_VER
    struct tm local_tm;
    localtime_s(&local_tm, &tt);
    year = local_tm.tm_year + 1900;
    month = local_tm.tm_mon + 1;
    day = local_tm.tm_mday;
#else
    auto* tm = std::localtime(&tt);
    year = tm->tm_year + 1900;
    month = tm->tm_mon + 1;
    day = tm->tm_mday;
#endif
}

Date::Date(int y, int m, int d) : year(y), month(m), day(d) {}

int Date::getYear() const { return year; }
int Date::getMonth() const { return month; }
int Date::getDay() const { return day; }

std::string Date::toString() const {
    std::ostringstream oss;
    oss << std::setfill('0') << std::setw(4) << year << "-"
        << std::setw(2) << month << "-" << std::setw(2) << day;
    return oss.str();
}

bool Date::operator<(const Date& other) const {
    if (year != other.year) return year < other.year;
    if (month != other.month) return month < other.month;
    return day < other.day;
}

bool Date::operator>(const Date& other) const { return other < *this; }
bool Date::operator<=(const Date& other) const { return !(other < *this); }
bool Date::operator>=(const Date& other) const { return !(*this < other); }
bool Date::operator==(const Date& other) const {
    return year == other.year && month == other.month && day == other.day;
}
bool Date::operator!=(const Date& other) const { return !(*this == other); }

void Date::serialize(std::ostream& os) const {
    os.write(reinterpret_cast<const char*>(&year), sizeof(year));
    os.write(reinterpret_cast<const char*>(&month), sizeof(month));
    os.write(reinterpret_cast<const char*>(&day), sizeof(day));
}

void Date::deserialize(std::istream& is) {
    is.read(reinterpret_cast<char*>(&year), sizeof(year));
    is.read(reinterpret_cast<char*>(&month), sizeof(month));
    is.read(reinterpret_cast<char*>(&day), sizeof(day));
}