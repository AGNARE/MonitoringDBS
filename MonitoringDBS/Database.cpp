/**
 * @file Database.cpp
 * @brief Реализация методов управления базой данных.
 * @author Багылов А.Б., гр. ПИ-3-24
 * @date 27.04.2026
 */

#include "Database.h"
#include <algorithm>
#include <map>
#include <cctype>

int Database::nextId = 1;

void Database::add(Abitura a) {
    if (a.getId() <= 0) {
        a.setId(nextId++);
    } else {
        if (a.getId() >= nextId) nextId = a.getId() + 1;
    }
    records.push_back(a);
}

void Database::editById(int id, const Abitura& a) {
    auto it = std::find_if(records.begin(), records.end(), [id](const Abitura& item) {
        return item.getId() == id;
    });
    if (it != records.end()) {
        int oldId = it->getId();
        bool oldStatus = it->getIsDeleted();
        *it = a;
        it->setId(oldId);
        it->setIsDeleted(oldStatus);
    } else throw std::out_of_range("Запись с таким ID не найдена");
}

void Database::softDelete(int id) {
    auto it = std::find_if(records.begin(), records.end(), [id](const Abitura& item) {
        return item.getId() == id;
    });
    if (it != records.end()) {
        it->setIsDeleted(true);
    }
}

void Database::restore(int id) {
    auto it = std::find_if(records.begin(), records.end(), [id](const Abitura& item) {
        return item.getId() == id;
    });
    if (it != records.end()) {
        it->setIsDeleted(false);
    }
}

void Database::restoreAll() {
    for (auto& rec : records) {
        rec.setIsDeleted(false);
    }
}

void Database::clearTrash() {
    records.erase(std::remove_if(records.begin(), records.end(), [](const Abitura& a) {
        return a.getIsDeleted();
    }), records.end());
}

void Database::clear() {
    records.clear();
    nextId = 1;
}

std::vector<Abitura> Database::getActiveRecords() const {
    std::vector<Abitura> active;
    for (const auto& rec : records) {
        if (!rec.getIsDeleted()) active.push_back(rec);
    }
    return active;
}

std::vector<Abitura> Database::getDeletedRecords() const {
    std::vector<Abitura> deleted;
    for (const auto& rec : records) {
        if (rec.getIsDeleted()) deleted.push_back(rec);
    }
    return deleted;
}

/**
 * @brief Проверка на наличие дубликата.
 * Если у записи уже есть ID (она в базе), она не должна считать дубликатом саму себя.
 */
bool Database::hasDuplicate(const Abitura& a) const {
    for (const auto& rec : records) {
        // Пропускаем удаленные
        if (rec.getIsDeleted()) continue;
        // Пропускаем саму себя (если проверяем запись, которая уже в базе, например при редактировании)
        if (a.getId() > 0 && rec.getId() == a.getId()) continue;
        
        if (rec.isDuplicateOf(a)) return true;
    }
    return false;
}

const Abitura& Database::get(int index) const {
    if (index >= 0 && index < (int)records.size()) {
        return records[index];
    } else throw std::out_of_range("Индекс записи за пределами диапазона");
}

std::vector<Abitura> Database::search(const std::string& field, const std::string& value) const {
    std::vector<Abitura> results;
    std::string valLower = value;
    std::transform(valLower.begin(), valLower.end(), valLower.begin(), ::tolower);

    for (const auto& rec : records) {
        if (rec.getIsDeleted()) continue;
        bool match = false;
        if (field == "fullName") {
            std::string name = rec.getFullName();
            std::transform(name.begin(), name.end(), name.begin(), ::tolower);
            if (name.find(valLower) != std::string::npos) match = true;
        } else if (field == "school") {
            std::string sch = rec.getSchool();
            std::transform(sch.begin(), sch.end(), sch.begin(), ::tolower);
            if (sch.find(valLower) != std::string::npos) match = true;
        } else if (field == "birthYear") {
            if (std::to_string(rec.getBirthYear()) == value) match = true;
        } else if (field == "avgGrade") {
            if (std::to_string(rec.getAvgGrade()).find(value) == 0) match = true;
        }
        if (match) results.push_back(rec);
    }
    return results;
}

std::vector<std::string> Database::findSchoolWithMaxAbove4() const {
    std::map<std::string, int> schoolCounts;
    for (const auto& rec : records) {
        if (!rec.getIsDeleted() && rec.getAvgGrade() > 4.0) {
            schoolCounts[rec.getSchool()]++;
        }
    }
    int maxCount = 0;
    for (const auto& pair : schoolCounts) {
        if (pair.second > maxCount) maxCount = pair.second;
    }
    std::vector<std::string> bestSchools;
    if (maxCount == 0) return bestSchools;
    for (const auto& pair : schoolCounts) {
        if (pair.second == maxCount) {
            bestSchools.push_back("Школа №" + pair.first + " подготовила " + std::to_string(pair.second) + " чел. с баллом выше 4.0");
        }
    }
    return bestSchools;
}
