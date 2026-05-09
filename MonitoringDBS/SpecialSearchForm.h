// File: SpecialSearchForm.h
#pragma once
#include <vector>
#include <string>

namespace MonitoringDBS {
    using namespace System;
    using namespace System::ComponentModel;
    using namespace System::Collections;
    using namespace System::Windows::Forms;
    using namespace System::Data;
    using namespace System::Drawing;

    public ref class SpecialSearchForm : public System::Windows::Forms::Form {
    private:
        System::Windows::Forms::ListBox^ lstResults;
        System::Windows::Forms::Button^ btnOK;
        System::Windows::Forms::Label^ lblTitle;
        System::Windows::Forms::Label^ lblInfo;
        System::Windows::Forms::PictureBox^ picIcon;

    public:
        SpecialSearchForm(const std::vector<std::string>& results) {
            InitializeComponent();
            if (results.empty()) {
                lstResults->Items->Add(L"В базе данных нет абитуриентов");
                lstResults->Items->Add(L"со средним баллом выше 4.0.");
            } else {
                for (const auto& res : results) {
                    lstResults->Items->Add(gcnew String(res.c_str()));
                }
            }
        }

    protected:
        ~SpecialSearchForm() {
            if (components) delete components;
        }

    private:
        System::ComponentModel::Container^ components;

        void InitializeComponent(void) {
            this->lstResults = (gcnew System::Windows::Forms::ListBox());
            this->btnOK = (gcnew System::Windows::Forms::Button());
            this->lblTitle = (gcnew System::Windows::Forms::Label());
            this->lblInfo = (gcnew System::Windows::Forms::Label());
            this->picIcon = (gcnew System::Windows::Forms::PictureBox());

            this->SuspendLayout();

            // Заголовок
            this->lblTitle->Text = L"Аналитический отчет по школам";
            this->lblTitle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 12, System::Drawing::FontStyle::Bold));
            this->lblTitle->ForeColor = System::Drawing::Color::FromArgb(0, 122, 204);
            this->lblTitle->Location = System::Drawing::Point(70, 20);
            this->lblTitle->AutoSize = true;

            // Описание задачи
            this->lblInfo->Text = L"Результат поиска учебных заведений, которые подготовили\nмаксимальное количество абитуриентов с баллом выше 4.0:";
            this->lblInfo->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9));
            this->lblInfo->Location = System::Drawing::Point(20, 60);
            this->lblInfo->Size = System::Drawing::Size(450, 40);

            // Список результатов
            this->lstResults->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10));
            this->lstResults->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
            this->lstResults->Location = System::Drawing::Point(20, 110);
            this->lstResults->Size = System::Drawing::Size(440, 120);
            this->lstResults->ItemHeight = 25;

            // Кнопка закрытия
            this->btnOK->Text = L"Понятно";
            this->btnOK->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9));
            this->btnOK->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->btnOK->Location = System::Drawing::Point(190, 245);
            this->btnOK->Size = System::Drawing::Size(100, 35);
            this->btnOK->DialogResult = System::Windows::Forms::DialogResult::OK;

            // Форма
            this->ClientSize = System::Drawing::Size(480, 300);
            this->Controls->Add(this->lstResults);
            this->Controls->Add(this->btnOK);
            this->Controls->Add(this->lblTitle);
            this->Controls->Add(this->lblInfo);
            this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
            this->MaximizeBox = false;
            this->MinimizeBox = false;
            this->Padding = System::Windows::Forms::Padding(20);
            this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
            this->Text = L"Результаты анализа";
            this->AcceptButton = this->btnOK;
            this->ResumeLayout(false);
            this->PerformLayout();
        }
    };
}
