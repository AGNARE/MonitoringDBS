/**
 * @file Abitura.h
 * @brief Описание класса абитуриента.
 * @author Багылов А.Б., гр. ПИ-3-24
 * @date 27.04.2026
 */

#pragma once
#include "Entity.h"
#include <string>
#include <stdexcept>

/**
 * @class Abitura
 * @brief Класс, описывающий абитуриента.
 * Наследует Entity, переопределяя виртуальные методы.
 */
class Abitura : public Entity {
private:
    int id;                ///< Уникальный идентификатор
    std::string fullName;  ///< ФИО
    int birthYear;         ///< Год рождения
    std::string school;    ///< Школа
    double avgGrade;       ///< Средний балл
    bool isDeleted;        ///< Флаг удаления (корзина)

public:
    /** @brief Конструктор по умолчанию. */
    Abitura();
    
    /** @brief Инициализирующий конструктор. */
    Abitura(int id, const std::string& name, int year, const std::string& sch, double grade, bool deleted = false);
    
    /** @brief Конструктор копирования. */
    Abitura(const Abitura& other);

    // Геттеры и сеттеры
    int getId() const { return id; }
    void setId(int value) { id = value; }

    std::string getFullName() const { return fullName; }
    void setFullName(const std::string& value) { fullName = value; }

    int getBirthYear() const { return birthYear; }
    void setBirthYear(int value) { birthYear = value; }

    std::string getSchool() const { return school; }
    void setSchool(const std::string& value) { school = value; }

    double getAvgGrade() const { return avgGrade; }
    void setAvgGrade(double value) { avgGrade = value; }

    bool getIsDeleted() const { return isDeleted; }
    void setIsDeleted(bool value) { isDeleted = value; }

    /** @brief Вывод информации об абитуриенте. */
    virtual void Show() const override;
    
    /** @brief Ввод информации (консольная заглушка). */
    virtual void Input() override;

    /** @brief Проверка на идентичность (дубликат). */
    bool isDuplicateOf(const Abitura& other) const;

    /** @brief Проверка валидности полей. */
    bool isValid() const;
    
    /** @brief Валидация с генерацией исключений. */
    void validateOrThrow() const;
};
