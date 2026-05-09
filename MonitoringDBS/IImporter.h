/**
 * @file IImporter.h
 * @brief Интерфейс для механизмов импорта данных.
 * @author Багылов А.Б., гр. ПИ-3-24
 * @date 27.04.2026
 */

#pragma once
#include "Abitura.h"
#include <vector>
#include <string>

/**
 * @class IImporter
 * @brief Абстрактный базовый класс для импорта данных.
 * 
 * Демонстрирует принцип абстракции и полиморфизма. Позволяет системе
 * работать с различными форматами файлов через единый интерфейс.
 */
class IImporter {
public:
    /** @brief Виртуальный деструктор. */
    virtual ~IImporter() {}

    /**
     * @brief Метод для выполнения импорта.
     * @param filePath Путь к импортируемому файлу.
     * @return Вектор успешно считанных объектов Abitura.
     */
    virtual std::vector<Abitura> import(const std::string& filePath) = 0;

    /**
     * @brief Возвращает ошибки, возникшие в процессе последнего импорта.
     * @return Вектор строк с описанием ошибок.
     */
    virtual std::vector<std::string> getErrors() const = 0;
};
