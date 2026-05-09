/**
 * @file StatisticsCalculator.h
 * @brief Класс для вычисления статистических показателей.
 */

#pragma once
#include "Abitura.h"
#include "StatisticsReport.h"
#include <vector>
#include <algorithm>
#include <numeric>
#include <map>
#include <cmath>

/**
 * @class StatisticsCalculator
 * @brief Выполняет расчеты метрик на основе списка абитуриентов.
 */
class StatisticsCalculator {
public:
    /**
     * @brief Рассчитывает статистический отчет.
     * @param applicants Список абитуриентов.
     * @param yearFrom Минимальный год рождения (включительно). -1 если не задано.
     * @param yearTo Максимальный год рождения (включительно). -1 если не задано.
     * @return Заполненный объект StatisticsReport.
     */
    static StatisticsReport calculate(const std::vector<Abitura>& applicants, int yearFrom = -1, int yearTo = -1) {
        StatisticsReport report;
        
        // Фильтрация данных: только активные и попадающие в диапазон лет
        std::vector<Abitura> filtered;
        for (size_t i = 0; i < applicants.size(); ++i) {
            bool matchesYear = true;
            if (yearFrom != -1 && applicants[i].getBirthYear() < yearFrom) matchesYear = false;
            if (yearTo != -1 && applicants[i].getBirthYear() > yearTo) matchesYear = false;
            
            if (matchesYear && !applicants[i].getIsDeleted()) {
                filtered.push_back(applicants[i]);
            }
        }

        report.totalCount = (int)filtered.size();

        if (filtered.empty()) {
            return report;
        }

        double sumGrades = 0.0;
        report.minGrade = filtered[0].getAvgGrade();
        report.maxGrade = filtered[0].getAvgGrade();

        // Промежуточные данные для расчета среднего по школам
        std::map<std::string, std::vector<double>> schoolGrades;

        for (size_t i = 0; i < filtered.size(); ++i) {
            const Abitura& a = filtered[i];
            
            // 1. Общие показатели
            sumGrades += a.getAvgGrade();
            if (a.getAvgGrade() < report.minGrade) report.minGrade = a.getAvgGrade();
            if (a.getAvgGrade() > report.maxGrade) report.maxGrade = a.getAvgGrade();

            // 2. Распределение по годам
            report.yearDistribution[a.getBirthYear()]++;

            // 3. Сбор данных для школ
            schoolGrades[a.getSchool()].push_back(a.getAvgGrade());
            report.schoolTotalCount[a.getSchool()]++;

            // 4. Количество отличников (> 4.0)
            if (a.getAvgGrade() > 4.0) {
                report.schoolHighCount[a.getSchool()]++;
            } else {
                // Инициализируем нулем, если отличников пока нет
                if (report.schoolHighCount.find(a.getSchool()) == report.schoolHighCount.end()) {
                    report.schoolHighCount[a.getSchool()] = 0;
                }
            }
        }

        report.averageGrade = sumGrades / report.totalCount;

        // 5. Расчет среднего балла по каждой школе
        for (std::map<std::string, std::vector<double>>::iterator it = schoolGrades.begin(); it != schoolGrades.end(); ++it) {
            const std::vector<double>& grades = it->second;
            double schoolSum = 0.0;
            for (size_t j = 0; j < grades.size(); ++j) schoolSum += grades[j];
            report.schoolAverageGrade[it->first] = schoolSum / grades.size();
        }

        // 6. Определение школ-лидеров по количеству отличников (> 4.0)
        // Берем топ-3 школы с наибольшим числом отличников
        std::vector<std::pair<std::string, int>> highCountList;
        for (std::map<std::string, int>::iterator it = report.schoolHighCount.begin(); it != report.schoolHighCount.end(); ++it) {
            if (it->second > 0) {
                highCountList.push_back(std::make_pair(it->first, it->second));
            }
        }
        
        std::stable_sort(highCountList.begin(), highCountList.end(),
            [](const std::pair<std::string, int>& a, const std::pair<std::string, int>& b) {
                if (a.second != b.second) return a.second > b.second;
                return a.first < b.first;
            });

        for (size_t i = 0; i < 3 && i < highCountList.size(); ++i) {
            report.topSchoolsByHighCount.push_back(highCountList[i].first);
        }

        // 7. Топ-3 школы по среднему баллу
        std::vector<std::pair<std::string, double>> schoolAvgList;
        for (std::map<std::string, double>::iterator it = report.schoolAverageGrade.begin(); it != report.schoolAverageGrade.end(); ++it) {
            schoolAvgList.push_back(std::make_pair(it->first, it->second));
        }

        std::stable_sort(schoolAvgList.begin(), schoolAvgList.end(), 
            [](const std::pair<std::string, double>& a, const std::pair<std::string, double>& b) {
                if (std::abs(a.second - b.second) > 0.0001) {
                    return a.second > b.second;
                }
                return a.first < b.first;
            });

        for (size_t i = 0; i < 3 && i < schoolAvgList.size(); ++i) {
            report.topSchoolsByAverage.push_back(schoolAvgList[i]);
        }

        return report;
    }
};
