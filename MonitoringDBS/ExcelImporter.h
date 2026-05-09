/**
 * @file ExcelImporter.h
 * @brief Класс для импорта данных абитуриентов из Excel через OleDb (.NET).
 * @author Багылов А.Б., гр. ПИ-3-24
 * @date 27.04.2026
 */

#pragma once
#include "IImporter.h"
#include <vector>
#include <string>

/**
 * @class ExcelImporter
 * @brief Реализация импортера для формата XLSX с использованием .NET OleDb.
 */
class ExcelImporter : public IImporter {
private:
    std::vector<std::string> errors;

public:
    /**
     * @brief Импортирует данные из файла .xlsx.
     */
    virtual std::vector<Abitura> import(const std::string& filePath) override;

    /**
     * @brief Возвращает список ошибок.
     */
    virtual std::vector<std::string> getErrors() const override { return errors; }
};
