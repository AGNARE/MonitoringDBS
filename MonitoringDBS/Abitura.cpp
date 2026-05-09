/**
 * @file Abitura.cpp
 * @brief Реализация методов класса Abitura.
 * @author Багылов А.Б., гр. ПИ-3-24
 * @date 27.04.2026
 */

#include "Abitura.h"
#include <iostream>
#include <ctime>
#include <cmath>
#include <algorithm>

/** @brief Конструктор по умолчанию. */
Abitura::Abitura() : id(0), fullName(""), birthYear(2000), school(""), avgGrade(0.0), isDeleted(false) {}

/** @brief Инициализирующий конструктор. */
Abitura::Abitura(int id, const std::string& name, int year, const std::string& sch, double grade, bool deleted)
    : id(id), fullName(name), birthYear(year), school(sch), avgGrade(grade), isDeleted(deleted) {}

/** @brief Конструктор копирования. */
Abitura::Abitura(const Abitura& other) 
    : id(other.id), fullName(other.fullName), birthYear(other.birthYear), 
      school(other.school), avgGrade(other.avgGrade), isDeleted(other.isDeleted) {}

void Abitura::Show() const {
    std::cout << "[" << id << "] " << (isDeleted ? "[УДАЛЕН] " : "") 
              << "Абитуриент: " << fullName << ", Год: " << birthYear 
              << ", Школа: " << school << ", Балл: " << avgGrade << std::endl;
}

void Abitura::Input() {
    std::cout << "Ввод не реализован для GUI версии" << std::endl;
}

/** 
 * @brief Вспомогательная функция для удаления пробелов и приведения к нижнему регистру (упрощенно).
 * Используется для надежного сравнения дубликатов.
 */
std::string normalize(std::string s) {
    s.erase(0, s.find_first_not_of(" \t\r\n"));
    s.erase(s.find_last_not_of(" \t\r\n") + 1);
    // Для простоты используем прямое сравнение, так как Trim уже делается в GUI.
    // Если кодировка позволяет (например Windows-1251), можно добавить tolower.
    return s;
}

bool Abitura::isDuplicateOf(const Abitura& other) const {
    return (normalize(fullName) == normalize(other.fullName) &&
            birthYear == other.birthYear &&
            normalize(school) == normalize(other.school) &&
            std::abs(avgGrade - other.avgGrade) < 0.0001);
}

bool Abitura::isValid() const {
    time_t t = time(0);
    struct tm now;
    localtime_s(&now, &t);
    int currentYear = now.tm_year + 1900;

    if (fullName.empty() || fullName.length() > 100) return false;
    if (birthYear < 1950 || birthYear > currentYear) return false;
    if (school.empty() || school.length() > 100) return false;
    if (avgGrade < 2.0 || avgGrade > 5.0) return false;
    return true;
}

void Abitura::validateOrThrow() const {
    if (!isValid()) throw std::invalid_argument("Данные абитуриента не прошли валидацию.");
}
