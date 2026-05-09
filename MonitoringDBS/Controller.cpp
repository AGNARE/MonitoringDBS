/**
 * @file Controller.cpp
 * @brief Реализация контроллера бизнес-логики.
 * @author Багылов А.Б., гр. ПИ-3-24
 * @date 27.04.2026
 */

#include "Controller.h"

Controller::Controller(const std::string& dbPath) {
    fileManager = std::make_unique<FileManager>(dbPath);
    try {
        db = fileManager->load();
    } catch (const std::exception& e) {
        lastError = e.what();
    }
}

void Controller::save() {
    fileManager->save(db);
}

bool Controller::addRecord(const Abitura& a) {
    try {
        a.validateOrThrow();
        db.add(a);
        save();
        return true;
    } catch (const std::exception& e) {
        lastError = e.what();
        return false;
    }
}

bool Controller::editRecord(int id, const Abitura& a) {
    try {
        a.validateOrThrow();
        db.editById(id, a);
        save();
        return true;
    } catch (const std::exception& e) {
        lastError = e.what();
        return false;
    }
}

bool Controller::deleteRecord(int id) {
    try {
        db.softDelete(id);
        save();
        return true;
    } catch (const std::exception& e) {
        lastError = e.what();
        return false;
    }
}

bool Controller::restoreRecord(int id) {
    try {
        db.restore(id);
        save();
        return true;
    } catch (const std::exception& e) {
        lastError = e.what();
        return false;
    }
}

bool Controller::restoreAll() {
    try {
        db.restoreAll();
        save();
        return true;
    } catch (const std::exception& e) {
        lastError = e.what();
        return false;
    }
}

bool Controller::clearTrash() {
    try {
        db.clearTrash();
        save();
        return true;
    } catch (const std::exception& e) {
        lastError = e.what();
        return false;
    }
}

bool Controller::clearAll() {
    try {
        db.clear();
        save();
        return true;
    } catch (const std::exception& e) {
        lastError = e.what();
        return false;
    }
}
