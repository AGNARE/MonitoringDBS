/**
 * @file Entity.h
 * @brief Определение интерфейса Entity.
 * @author Багылов А.Б., гр. ПИ-3-24
 * @date 27.04.2026
 */

#pragma once

/**
 * @class Entity
 * @brief Абстрактный базовый класс.
 * Обеспечивает выполнение требований ООП (полиморфизм и абстракция).
 */
class Entity {
public:
    virtual ~Entity() {}

    /** @brief Виртуальный вывод. */
    virtual void Show() const = 0;
    /** @brief Виртуальный ввод. */
    virtual void Input() = 0;
}; 


// Чистовик ТЗ  Диаграммы классов 
// Демонстраниции откладки запуск 
// 
