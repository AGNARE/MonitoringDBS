/**
 * @file StatisticsReport.h
 * @brief Структура для хранения результатов статистического анализа.
 * @author Gemini CLI
 */

#pragma once
#include <map>
#include <vector>
#include <string>

/**
 * @struct StatisticsReport
 * @brief Содержит рассчитанные метрики по абитуриентам.
 */
struct StatisticsReport {
    int totalCount;                     ///< Общее количество активных абитуриентов
    double averageGrade;               ///< Средний балл по всем абитуриентам
    double minGrade;                   ///< Минимальный средний балл
    double maxGrade;                   ///< Максимальный средний балл

    /** 
     * @brief Распределение по годам рождения.
     * Ключ: год, Значение: количество абитуриентов.
     */
    std::map<int, int> yearDistribution;

    /** 
     * @brief Средний балл по школам.
     * Ключ: номер школы (или название), Значение: средний балл.
     */
    std::map<std::string, double> schoolAverageGrade;

    /** 
     * @brief Количество отличников по школам (балл > 4.0).
     * Ключ: номер школы, Значение: количество абитуриентов.
     */
    std::map<std::string, int> schoolHighCount;

    /** 
     * @brief Общее количество абитуриентов по школам.
     * Ключ: номер школы, Значение: общее количество.
     */
    std::map<std::string, int> schoolTotalCount;

    /** 
     * @brief Список школ с максимальным количеством абитуриентов (балл > 4.0).
     */
    std::vector<std::string> topSchoolsByHighCount;

    /** 
     * @brief Топ-3 школы по среднему баллу.
     * Пара: (название школы, средний балл).
     */
    std::vector<std::pair<std::string, double>> topSchoolsByAverage;

    StatisticsReport() : totalCount(0), averageGrade(0.0), minGrade(0.0), maxGrade(0.0) {}
};
