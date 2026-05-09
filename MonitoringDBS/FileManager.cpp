/**
 * @file FileManager.cpp
 * @brief Реализация бинарного сохранения и загрузки данных.
 * @author Багылов А.Б., гр. ПИ-3-24
 * @date 27.04.2026
 */

#include "FileManager.h"
#include <fstream>
#include <vector>

/**
 * @brief Сохранение базы данных в бинарный файл.
 * Записывает количество записей, затем для каждой записи: ID, ФИО, год, школу, балл и флаг удаления.
 */
void FileManager::save(const Database& db) const {
    std::ofstream ofs(filePath, std::ios::binary);
    if (!ofs) throw std::runtime_error("Не удалось открыть файл для записи: " + filePath);

    int count = db.size();
    ofs.write(reinterpret_cast<const char*>(&count), sizeof(int));

    // Записываем текущий nextId, чтобы продолжить нумерацию при загрузке
    int nextId = Database::getNextId();
    ofs.write(reinterpret_cast<const char*>(&nextId), sizeof(int));

    for (const auto& rec : db.getAll()) {
        // ID
        int id = rec.getId();
        ofs.write(reinterpret_cast<const char*>(&id), sizeof(int));

        // ФИО
        std::string name = rec.getFullName();
        int nameLen = (int)name.length();
        ofs.write(reinterpret_cast<const char*>(&nameLen), sizeof(int));
        ofs.write(name.c_str(), nameLen);

        // Год
        int year = rec.getBirthYear();
        ofs.write(reinterpret_cast<const char*>(&year), sizeof(int));

        // Школа
        std::string school = rec.getSchool();
        int schoolLen = (int)school.length();
        ofs.write(reinterpret_cast<const char*>(&schoolLen), sizeof(int));
        ofs.write(school.c_str(), schoolLen);

        // Балл
        double grade = rec.getAvgGrade();
        ofs.write(reinterpret_cast<const char*>(&grade), sizeof(double));

        // Флаг удаления
        bool deleted = rec.getIsDeleted();
        ofs.write(reinterpret_cast<const char*>(&deleted), sizeof(bool));
    }
    ofs.close();
}

/**
 * @brief Загрузка базы данных из бинарного файла.
 */
Database FileManager::load() const {
    Database db;
    std::ifstream ifs(filePath, std::ios::binary);
    if (!ifs) return db;

    int count;
    if (!ifs.read(reinterpret_cast<char*>(&count), sizeof(int))) return db;

    int nextId;
    if (ifs.read(reinterpret_cast<char*>(&nextId), sizeof(int))) {
        Database::setNextId(nextId);
    }

    for (int i = 0; i < count; ++i) {
        int id;
        ifs.read(reinterpret_cast<char*>(&id), sizeof(int));

        int nameLen;
        ifs.read(reinterpret_cast<char*>(&nameLen), sizeof(int));
        std::vector<char> nameBuf(nameLen + 1, 0);
        ifs.read(nameBuf.data(), nameLen);

        int year;
        ifs.read(reinterpret_cast<char*>(&year), sizeof(int));

        int schoolLen;
        ifs.read(reinterpret_cast<char*>(&schoolLen), sizeof(int));
        std::vector<char> schoolBuf(schoolLen + 1, 0);
        ifs.read(schoolBuf.data(), schoolLen);

        double grade;
        ifs.read(reinterpret_cast<char*>(&grade), sizeof(double));

        bool deleted;
        ifs.read(reinterpret_cast<char*>(&deleted), sizeof(bool));

        if (ifs.fail()) throw std::runtime_error("Ошибка чтения: файл базы данных поврежден");

        db.add(Abitura(id, nameBuf.data(), year, schoolBuf.data(), grade, deleted));
    }
    ifs.close();
    return db;
}

/** @brief Проверка физического существования файла базы. */
bool FileManager::fileExists() const {
    std::ifstream f(filePath.c_str());
    return f.good();
}
