#pragma once
#include <string>

class Applicant {
public:
    std::string fullName;   // ФИО
    int birthYear;          // Год рождения
    std::string school;     // Школа
    double avgGrade;        // Средний балл

    Applicant() : birthYear(0), avgGrade(0.0) {}

    Applicant(std::string name, int year,
        std::string sch, double grade)
        : fullName(name), birthYear(year),
        school(sch), avgGrade(grade) {
    }
};