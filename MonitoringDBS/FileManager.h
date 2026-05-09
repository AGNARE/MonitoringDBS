/**
 * @file FileManager.h
 * @brief Интерфейс файлового менеджера.
 * @author Багылов А.Б., гр. ПИ-3-24
 * @date 27.04.2026
 */

#pragma once
#include "Database.h"
#include <string>

/**
 * @class FileManager
 * @brief Обеспечивает сериализацию данных в бинарный формат.
 */
class FileManager {
private:
    std::string filePath;

public:
    FileManager(const std::string& path) : filePath(path) {}

    /** @brief Сохранить базу в файл. */
    void save(const Database& db) const;
    /** @brief Загрузить базу из файла. */
    Database load() const;
    /** @brief Проверить наличие файла. */
    bool fileExists() const;
};
