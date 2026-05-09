/**
 * @file Controller.h
 * @brief Интерфейс контроллера приложения.
 * @author Багылов А.Б., гр. ПИ-3-24
 * @date 27.04.2026
 */

#pragma once
#include "Database.h"
#include "FileManager.h"
#include <memory>
#include <string>

/**
 * @class Controller
 * @brief Управляет взаимодействием между данными и интерфейсом.
 */
class Controller {
private:
    Database db;
    std::unique_ptr<FileManager> fileManager;
    std::string lastError;

    void save();

public:
    Controller(const std::string& dbPath);

    /** @brief Добавить запись. */
    bool addRecord(const Abitura& a);
    /** @brief Изменить запись. */
    bool editRecord(int id, const Abitura& a);
    /** @brief Мягкое удаление. */
    bool deleteRecord(int id);
    /** @brief Восстановление. */
    bool restoreRecord(int id);
    /** @brief Восстановление всех. */
    bool restoreAll();
    /** @brief Очистка корзины. */
    bool clearTrash();
    /** @brief Полная очистка. */
    bool clearAll();

    /** @brief Проверка на дубликат. */
    bool isDuplicate(const Abitura& a) const { return db.hasDuplicate(a); }

    /** @brief Получить активные записи. */
    std::vector<Abitura> getActive() const { return db.getActiveRecords(); }
    /** @brief Получить удаленные записи. */
    std::vector<Abitura> getDeleted() const { return db.getDeletedRecords(); }
    
    std::vector<Abitura> search(const std::string& field, const std::string& value) const { return db.search(field, value); }
    std::vector<std::string> getTopSchools() const { return db.findSchoolWithMaxAbove4(); }

    std::string getLastError() const { return lastError; }
};
