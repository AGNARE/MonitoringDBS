/**
 * @file StatisticsForm.h
 * @brief Окно отображения статистики с фильтрацией и визуализацией.
 */

#pragma once
#include "StatisticsReport.h"
#include "StatisticsCalculator.h"
#include <msclr/marshal_cppstd.h>
#include <fstream>
#include <vector>

namespace MonitoringDBS {
    using namespace System;
    using namespace System::ComponentModel;
    using namespace System::Collections;
    using namespace System::Windows::Forms;
    using namespace System::Data;
    using namespace System::Drawing;

    /**
     * @class StatisticsForm
     * @brief Форма для визуализации статистического отчета с поддержкой адаптивного интерфейса.
     * Обеспечивает масштабирование элементов управления и поддержку полноэкранного режима.
     */
    public ref class StatisticsForm : public System::Windows::Forms::Form {
    private:
        StatisticsReport* report;           ///< Текущий рассчитанный отчет
        std::vector<Abitura>* applicants;   ///< Все абитуриенты для фильтрации

        System::Windows::Forms::DataGridView^ dgvYears;
        System::Windows::Forms::DataGridView^ dgvSchools;
        System::Windows::Forms::Label^ lblGeneral;
        System::Windows::Forms::Button^ btnExport;
        System::Windows::Forms::Button^ btnClose;
        System::Windows::Forms::Label^ lblTitle;

        System::Windows::Forms::NumericUpDown^ nudYearFrom;
        System::Windows::Forms::NumericUpDown^ nudYearTo;
        System::Windows::Forms::Label^ lblYearFrom;
        System::Windows::Forms::Label^ lblYearTo;
        System::Windows::Forms::Label^ lblFilterTitle;

        System::Windows::Forms::TableLayoutPanel^ tlpGrids;
        System::Windows::Forms::Panel^ pnlTop;
        System::Windows::Forms::Panel^ pnlBottom;

    public:
        /**
         * @brief Конструктор формы статистики.
         * @param apps Вектор абитуриентов для анализа.
         */
        StatisticsForm(const std::vector<Abitura>& apps) {
            applicants = new std::vector<Abitura>(apps);
            report = nullptr;
            InitializeComponent();
            
            // Настройка фильтров по умолчанию
            int minYear = 1900, maxYear = DateTime::Now.Year;
            if (!applicants->empty()) {
                bool first = true;
                for (const auto& a : *applicants) {
                    if (a.getIsDeleted()) continue;
                    if (first) {
                        minYear = a.getBirthYear();
                        maxYear = a.getBirthYear();
                        first = false;
                    } else {
                        if (a.getBirthYear() < minYear) minYear = a.getBirthYear();
                        if (a.getBirthYear() > maxYear) maxYear = a.getBirthYear();
                    }
                }
            }
            
            nudYearFrom->Value = (Decimal)minYear;
            nudYearTo->Value = (Decimal)maxYear;

            UpdateStatistics();
        }

    protected:
        /** @brief Деструктор для освобождения неуправляемых ресурсов. */
        ~StatisticsForm() {
            if (components) delete components;
            if (report) delete report;
            if (applicants) delete applicants;
        }

    private:
        System::ComponentModel::Container^ components;

        /**
         * @brief Инициализация компонентов формы с учетом адаптивного дизайна.
         */
        void InitializeComponent(void) {
            this->dgvYears = (gcnew System::Windows::Forms::DataGridView());
            this->dgvSchools = (gcnew System::Windows::Forms::DataGridView());
            this->lblGeneral = (gcnew System::Windows::Forms::Label());
            this->btnExport = (gcnew System::Windows::Forms::Button());
            this->btnClose = (gcnew System::Windows::Forms::Button());
            this->lblTitle = (gcnew System::Windows::Forms::Label());
            
            this->nudYearFrom = (gcnew System::Windows::Forms::NumericUpDown());
            this->nudYearTo = (gcnew System::Windows::Forms::NumericUpDown());
            this->lblYearFrom = (gcnew System::Windows::Forms::Label());
            this->lblYearTo = (gcnew System::Windows::Forms::Label());
            this->lblFilterTitle = (gcnew System::Windows::Forms::Label());
            this->tlpGrids = (gcnew System::Windows::Forms::TableLayoutPanel());
            this->pnlTop = (gcnew System::Windows::Forms::Panel());
            this->pnlBottom = (gcnew System::Windows::Forms::Panel());

            this->SuspendLayout();

            // Верхняя панель
            this->pnlTop->Dock = DockStyle::Top;
            this->pnlTop->Height = 180;
            this->pnlTop->Controls->Add(this->lblTitle);
            this->pnlTop->Controls->Add(this->lblFilterTitle);
            this->pnlTop->Controls->Add(this->lblYearFrom);
            this->pnlTop->Controls->Add(this->nudYearFrom);
            this->pnlTop->Controls->Add(this->lblYearTo);
            this->pnlTop->Controls->Add(this->nudYearTo);
            this->pnlTop->Controls->Add(this->lblGeneral);

            // Нижняя панель
            this->pnlBottom->Dock = DockStyle::Bottom;
            this->pnlBottom->Height = 60;
            this->pnlBottom->Controls->Add(this->btnExport);
            this->pnlBottom->Controls->Add(this->btnClose);

            // Заголовок
            this->lblTitle->Text = L"Статистический анализ данных";
            this->lblTitle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 14, System::Drawing::FontStyle::Bold));
            this->lblTitle->Location = System::Drawing::Point(20, 15);
            this->lblTitle->AutoSize = true;

            // Группа фильтров
            this->lblFilterTitle->Text = L"Фильтр по году рождения:";
            this->lblFilterTitle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9, System::Drawing::FontStyle::Bold));
            this->lblFilterTitle->Location = System::Drawing::Point(450, 15);
            this->lblFilterTitle->AutoSize = true;
            this->lblFilterTitle->Anchor = AnchorStyles::Top | AnchorStyles::Right;

            this->lblYearFrom->Text = L"Год от:";
            this->lblYearFrom->Location = System::Drawing::Point(450, 40);
            this->lblYearFrom->AutoSize = true;
            this->lblYearFrom->Anchor = AnchorStyles::Top | AnchorStyles::Right;

            this->nudYearFrom->Location = System::Drawing::Point(505, 38);
            this->nudYearFrom->Size = System::Drawing::Size(60, 23);
            this->nudYearFrom->Minimum = 1900;
            this->nudYearFrom->Maximum = 2100;
            this->nudYearFrom->Anchor = AnchorStyles::Top | AnchorStyles::Right;
            this->nudYearFrom->ValueChanged += gcnew System::EventHandler(this, &StatisticsForm::OnFilterChanged);

            this->lblYearTo->Text = L"Год до:";
            this->lblYearTo->Location = System::Drawing::Point(575, 40);
            this->lblYearTo->AutoSize = true;
            this->lblYearTo->Anchor = AnchorStyles::Top | AnchorStyles::Right;

            this->nudYearTo->Location = System::Drawing::Point(630, 38);
            this->nudYearTo->Size = System::Drawing::Size(60, 23);
            this->nudYearTo->Minimum = 1900;
            this->nudYearTo->Maximum = 2100;
            this->nudYearTo->Anchor = AnchorStyles::Top | AnchorStyles::Right;
            this->nudYearTo->ValueChanged += gcnew System::EventHandler(this, &StatisticsForm::OnFilterChanged);

            // Общая сводка
            this->lblGeneral->Font = (gcnew System::Drawing::Font(L"Consolas", 9.5));
            this->lblGeneral->Location = System::Drawing::Point(20, 70);
            this->lblGeneral->Size = System::Drawing::Size(670, 100);
            this->lblGeneral->BorderStyle = BorderStyle::FixedSingle;
            this->lblGeneral->Padding = System::Windows::Forms::Padding(10);
            this->lblGeneral->BackColor = System::Drawing::Color::WhiteSmoke;
            this->lblGeneral->Anchor = AnchorStyles::Top | AnchorStyles::Left | AnchorStyles::Right;

            // Группировка таблиц в TableLayoutPanel для адаптивности
            this->tlpGrids->Dock = DockStyle::Fill;
            this->tlpGrids->ColumnCount = 2;
            this->tlpGrids->RowCount = 1;
            this->tlpGrids->ColumnStyles->Add(gcnew ColumnStyle(SizeType::Percent, 45));
            this->tlpGrids->ColumnStyles->Add(gcnew ColumnStyle(SizeType::Percent, 55));

            // Таблица годов
            this->dgvYears->AllowUserToAddRows = false;
            this->dgvYears->ReadOnly = true;
            this->dgvYears->RowHeadersVisible = false;
            this->dgvYears->AutoSizeColumnsMode = DataGridViewAutoSizeColumnsMode::Fill;
            this->dgvYears->Dock = DockStyle::Fill;
            this->dgvYears->ColumnCount = 3;
            this->dgvYears->Columns[0]->Name = L"Год рождения";
            this->dgvYears->Columns[0]->ValueType = Int32::typeid;
            this->dgvYears->Columns[0]->FillWeight = 30;
            this->dgvYears->Columns[1]->Name = L"Кол-во";
            this->dgvYears->Columns[1]->ValueType = Int32::typeid;
            this->dgvYears->Columns[1]->FillWeight = 20;
            this->dgvYears->Columns[2]->Name = L"Гистограмма";
            this->dgvYears->Columns[2]->FillWeight = 50;
            this->dgvYears->Columns[2]->SortMode = DataGridViewColumnSortMode::NotSortable;
            this->dgvYears->SortCompare += gcnew DataGridViewSortCompareEventHandler(this, &StatisticsForm::dgvYears_SortCompare);
            this->tlpGrids->Controls->Add(dgvYears, 0, 0);

            // Таблица школ
            this->dgvSchools->AllowUserToAddRows = false;
            this->dgvSchools->ReadOnly = true;
            this->dgvSchools->RowHeadersVisible = false;
            this->dgvSchools->AutoSizeColumnsMode = DataGridViewAutoSizeColumnsMode::Fill;
            this->dgvSchools->Dock = DockStyle::Fill;
            this->dgvSchools->ColumnCount = 3;
            this->dgvSchools->Columns[0]->Name = L"Школа";
            this->dgvSchools->Columns[0]->FillWeight = 40;
            this->dgvSchools->Columns[1]->Name = L"Ср. балл";
            this->dgvSchools->Columns[1]->ValueType = Double::typeid;
            this->dgvSchools->Columns[1]->DefaultCellStyle->Format = L"N2";
            this->dgvSchools->Columns[1]->FillWeight = 30;
            this->dgvSchools->Columns[2]->Name = L"Отличники (>4)";
            this->dgvSchools->Columns[2]->ValueType = Int32::typeid;
            this->dgvSchools->Columns[2]->FillWeight = 30;
            this->dgvSchools->SortCompare += gcnew DataGridViewSortCompareEventHandler(this, &StatisticsForm::dgvSchools_SortCompare);
            this->tlpGrids->Controls->Add(dgvSchools, 1, 0);

            // Кнопки
            this->btnExport->Text = L"Экспорт в CSV";
            this->btnExport->Location = System::Drawing::Point(20, 10);
            this->btnExport->Size = System::Drawing::Size(120, 35);
            this->btnExport->Click += gcnew System::EventHandler(this, &StatisticsForm::btnExport_Click);

            this->btnClose->Text = L"Закрыть";
            this->btnClose->Location = System::Drawing::Point(590, 10);
            this->btnClose->Size = System::Drawing::Size(100, 35);
            this->btnClose->Anchor = AnchorStyles::Top | AnchorStyles::Right;
            this->btnClose->Click += gcnew System::EventHandler(this, &StatisticsForm::btnClose_Click);

            this->ClientSize = System::Drawing::Size(710, 550);
            this->MinimumSize = System::Drawing::Size(800, 600);
            this->MaximizeBox = true;
            this->Controls->Add(this->tlpGrids);
            this->Controls->Add(this->pnlTop);
            this->Controls->Add(this->pnlBottom);
            this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::Sizable;
            this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
            this->Text = L"Статистика абитуриентов";
            this->ResumeLayout(false);
            this->PerformLayout();
        }

        /** @brief Обработчик изменения фильтров. */
        System::Void OnFilterChanged(Object^ sender, EventArgs^ e) {
            UpdateStatistics();
        }

        /**
         * @brief Кастомная сортировка для таблицы годов.
         */
        System::Void dgvYears_SortCompare(Object^ sender, DataGridViewSortCompareEventArgs^ e) {
            if (e->Column->Index == 0 || e->Column->Index == 1) {
                int val1 = Convert::ToInt32(e->CellValue1);
                int val2 = Convert::ToInt32(e->CellValue2);
                e->SortResult = val1.CompareTo(val2);
                e->Handled = true;
            }
        }

        /**
         * @brief Кастомная сортировка для таблицы школ (учитывает числовые имена школ).
         */
        System::Void dgvSchools_SortCompare(Object^ sender, DataGridViewSortCompareEventArgs^ e) {
            if (e->Column->Index == 0) { // Колонка "Школа"
                int val1, val2;
                bool isNum1 = Int32::TryParse(e->CellValue1->ToString(), val1);
                bool isNum2 = Int32::TryParse(e->CellValue2->ToString(), val2);
                
                if (isNum1 && isNum2) {
                    e->SortResult = val1.CompareTo(val2);
                    e->Handled = true;
                }
            }
            else if (e->Column->Index == 1) { // Ср. балл
                double val1 = Convert::ToDouble(e->CellValue1);
                double val2 = Convert::ToDouble(e->CellValue2);
                e->SortResult = val1.CompareTo(val2);
                e->Handled = true;
            }
            else if (e->Column->Index == 2) { // Отличники
                int val1 = Convert::ToInt32(e->CellValue1);
                int val2 = Convert::ToInt32(e->CellValue2);
                e->SortResult = val1.CompareTo(val2);
                e->Handled = true;
            }
        }

        /**
         * @brief Пересчитывает статистику и обновляет UI.
         */
        void UpdateStatistics() {
            if (report) delete report;
            
            StatisticsReport r = StatisticsCalculator::calculate(*applicants, (int)nudYearFrom->Value, (int)nudYearTo->Value);
            report = new StatisticsReport(r);
            FillData();
        }

        /**
         * @brief Заполняет таблицы и метрики данными из отчета.
         */
        void FillData() {
            if (!report) return;

            // 1. Форматирование сводки по отличникам
            String^ highLeadersStr = L"нет";
            if (!report->topSchoolsByHighCount.empty()) {
                highLeadersStr = L"";
                for (size_t i = 0; i < report->topSchoolsByHighCount.size(); ++i) {
                    std::string schoolName = report->topSchoolsByHighCount[i];
                    int count = report->schoolHighCount[schoolName];
                    highLeadersStr += String::Format(L"{0} ({1} чел.)", gcnew String(schoolName.c_str()), count);
                    if (i < report->topSchoolsByHighCount.size() - 1) highLeadersStr += L", ";
                }
            }

            // 2. Форматирование ТОП-3 школ по среднему баллу
            String^ topAvgStr = L"нет";
            if (!report->topSchoolsByAverage.empty()) {
                topAvgStr = L"";
                for (size_t i = 0; i < report->topSchoolsByAverage.size(); ++i) {
                    std::string schoolName = report->topSchoolsByAverage[i].first;
                    double avg = report->topSchoolsByAverage[i].second;
                    int total = report->schoolTotalCount[schoolName];
                    topAvgStr += String::Format(L"{0} ({1:F2}, {2} чел.)", 
                        gcnew String(schoolName.c_str()), avg, total);
                    if (i < report->topSchoolsByAverage.size() - 1) topAvgStr += L", ";
                }
            }

            this->lblGeneral->Text = String::Format(
                L"Всего абитуриентов: {0}\n" +
                L"Средний балл по базе: {1:F2} (мин: {2:F1}, макс: {3:F1})\n" +
                L"Школы-лидеры по отличникам (>4.0): {4}\n" +
                L"Топ школы по ср. баллу: {5}",
                report->totalCount, report->averageGrade, report->minGrade, report->maxGrade, highLeadersStr, topAvgStr
            );

            // 3. Заполнение таблицы годов
            dgvYears->Rows->Clear();
            int maxCountInYear = 0;
            for (std::map<int, int>::iterator it = report->yearDistribution.begin(); it != report->yearDistribution.end(); ++it) {
                if (it->second > maxCountInYear) maxCountInYear = it->second;
            }

            for (std::map<int, int>::iterator it = report->yearDistribution.begin(); it != report->yearDistribution.end(); ++it) {
                int year = it->first;
                int count = it->second;
                String^ bar = L"";
                if (maxCountInYear > 0) {
                    int barLength = (int)((double)count / maxCountInYear * 30);
                    for (int i = 0; i < barLength; ++i) bar += L"█";
                }
                dgvYears->Rows->Add(year, count, bar);
            }
            // Сортировка по умолчанию: по году возрастание
            if (dgvYears->Rows->Count > 0) {
                dgvYears->Sort(dgvYears->Columns[0], ListSortDirection::Ascending);
            }

            // 4. Заполнение таблицы школ
            dgvSchools->Rows->Clear();
            for (std::map<std::string, double>::iterator it = report->schoolAverageGrade.begin(); it != report->schoolAverageGrade.end(); ++it) {
                std::string school = it->first;
                double avg = it->second;
                int highCount = 0;
                if (report->schoolHighCount.count(school)) highCount = report->schoolHighCount.at(school);
                dgvSchools->Rows->Add(gcnew String(school.c_str()), avg, highCount);
            }
            // Сортировка по умолчанию: по среднему баллу убывание
            if (dgvSchools->Rows->Count > 0) {
                dgvSchools->Sort(dgvSchools->Columns[1], ListSortDirection::Descending);
            }
        }

        System::Void btnClose_Click(Object^ sender, EventArgs^ e) {
            this->Close();
        }

        System::Void btnExport_Click(Object^ sender, EventArgs^ e) {
            SaveFileDialog^ sfd = gcnew SaveFileDialog();
            sfd->Filter = L"CSV Files (*.csv)|*.csv";
            sfd->FileName = L"statistics_report.csv";
            if (sfd->ShowDialog() == System::Windows::Forms::DialogResult::OK) {
                try {
                    std::string path = msclr::interop::marshal_as<std::string>(sfd->FileName);
                    std::ofstream file(path);
                    if (!file.is_open()) throw std::runtime_error("Cannot open file");

                    file << (char)0xEF << (char)0xBB << (char)0xBF; // UTF-8 BOM
                    file << "Статистический отчет\n";
                    file << "Всего абитуриентов;" << report->totalCount << "\n";
                    file << "Средний балл;" << report->averageGrade << "\n\n";

                    file << "Распределение по годам\nГод;Количество\n";
                    for (std::map<int, int>::iterator it = report->yearDistribution.begin(); it != report->yearDistribution.end(); ++it) {
                        file << it->first << ";" << it->second << "\n";
                    }

                    file << "\nСтатистика по школам\nШкола;Средний балл;Кол-во > 4.0\n";
                    for (std::map<std::string, double>::iterator it = report->schoolAverageGrade.begin(); it != report->schoolAverageGrade.end(); ++it) {
                        int hc = report->schoolHighCount.count(it->first) ? report->schoolHighCount.at(it->first) : 0;
                        file << it->first << ";" << it->second << ";" << hc << "\n";
                    }

                    file.close();
                    MessageBox::Show(L"Отчет успешно сохранен!", L"Экспорт", MessageBoxButtons::OK, MessageBoxIcon::Information);
                }
                catch (const std::exception& ex) {
                    MessageBox::Show(L"Ошибка при сохранении: " + gcnew String(ex.what()), L"Ошибка", MessageBoxButtons::OK, MessageBoxIcon::Error);
                }
            }
        }
    };
}
