/**
 * @file Database.h
 * @brief Интерфейс класса контейнера базы данных.
 * @author Багылов А.Б., гр. ПИ-3-24
 * @date 27.04.2026
 */

#pragma once
#include "Abitura.h"
#include <vector>
#include <string>

/**
 * @class Database
 * @brief Класс-контейнер для управления записями.
 */
class Database {
private:
    std::vector<Abitura> records;
    static int nextId; ///< Статический счетчик для генерации уникальных ID

public:
    /** @brief Добавить запись. Автоматически присваивает ID. */
    void add(Abitura a);
    
    /** @brief Изменить запись по ID. */
    void editById(int id, const Abitura& a);
    
    /** @brief Удалить запись по ID (мягкое удаление). */
    void softDelete(int id);
    
    /** @brief Восстановить запись из корзины. */
    void restore(int id);
    
    /** @brief Восстановить все записи из корзины. */
    void restoreAll();
    
    /** @brief Физически удалить все записи из корзины. */
    void clearTrash();
    
    /** @brief Полная очистка всей базы. */
    void clear();

    /** @brief Поиск по любому полю (только среди активных). */
    std::vector<Abitura> search(const std::string& field, const std::string& value) const;
    
    /** @brief Статистика: школы с макс. числом абитуриентов (балл > 4). */
    std::vector<std::string> findSchoolWithMaxAbove4() const;

    /** @brief Получить все записи (включая удаленные). */
    const std::vector<Abitura>& getAll() const { return records; }
    
    /** @brief Получить только активные записи. */
    std::vector<Abitura> getActiveRecords() const;
    
    /** @brief Получить только удаленные записи. */
    std::vector<Abitura> getDeletedRecords() const;

    /** @brief Проверка на наличие дубликата среди активных записей. */
    bool hasDuplicate(const Abitura& a) const;

    /** @brief Количество всех записей. */
    int size() const { return (int)records.size(); }
    
    /** @brief Получить запись по индексу в общем списке. */
    const Abitura& get(int index) const;

    /** @brief Установка следующего ID (используется при загрузке). */
    static void setNextId(int id) { nextId = id; }
    /** @brief Получение текущего значения счетчика ID. */
    static int getNextId() { return nextId; }
};
