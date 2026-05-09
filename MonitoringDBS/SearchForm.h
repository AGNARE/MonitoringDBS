// File: SearchForm.h
#pragma once
#include <string>
#include <msclr/marshal_cppstd.h>

namespace MonitoringDBS {
    using namespace System;
    using namespace System::ComponentModel;
    using namespace System::Collections;
    using namespace System::Windows::Forms;
    using namespace System::Data;
    using namespace System::Drawing;

    public ref class SearchForm : public System::Windows::Forms::Form {
    private:
        System::Windows::Forms::ComboBox^ cmbField;
        System::Windows::Forms::TextBox^ txtValue;
        System::Windows::Forms::Button^ btnFind;
        System::Windows::Forms::Button^ btnCancel;
        System::Windows::Forms::Label^ lblField;
        System::Windows::Forms::Label^ lblValue;

    public:
        SearchForm(void) {
            InitializeComponent();
            cmbField->Items->Add(L"ФИО");
            cmbField->Items->Add(L"Год рождения");
            cmbField->Items->Add(L"Школа");
            cmbField->Items->Add(L"Средний балл");
            cmbField->SelectedIndex = 0;
        }

        String^ GetField() {
            switch (cmbField->SelectedIndex) {
                case 0: return L"fullName";
                case 1: return L"birthYear";
                case 2: return L"school";
                case 3: return L"avgGrade";
                default: return L"fullName";
            }
        }

        String^ GetValue() { return txtValue->Text->Trim(); }

    protected:
        ~SearchForm() {
            if (components) delete components;
        }

    private:
        System::ComponentModel::Container^ components;

        void InitializeComponent(void) {
            this->cmbField = (gcnew System::Windows::Forms::ComboBox());
            this->txtValue = (gcnew System::Windows::Forms::TextBox());
            this->btnFind = (gcnew System::Windows::Forms::Button());
            this->btnCancel = (gcnew System::Windows::Forms::Button());
            this->lblField = (gcnew System::Windows::Forms::Label());
            this->lblValue = (gcnew System::Windows::Forms::Label());

            this->SuspendLayout();

            this->BackColor = Color::White;
            this->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9));

            this->lblField->Text = L"Поле:";
            this->lblField->Location = System::Drawing::Point(25, 25);
            this->lblField->ForeColor = Color::FromArgb(64, 64, 64);

            this->cmbField->Location = System::Drawing::Point(100, 25);
            this->cmbField->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
            this->cmbField->Size = System::Drawing::Size(180, 23);

            this->lblValue->Text = L"Значение:";
            this->lblValue->Location = System::Drawing::Point(25, 65);
            this->lblValue->ForeColor = Color::FromArgb(64, 64, 64);

            this->txtValue->Location = System::Drawing::Point(100, 65);
            this->txtValue->Size = System::Drawing::Size(180, 23);

            this->btnFind->Text = L"Найти";
            this->btnFind->Location = System::Drawing::Point(70, 110);
            this->btnFind->Size = System::Drawing::Size(100, 35);
            this->btnFind->FlatStyle = FlatStyle::Flat;
            this->btnFind->BackColor = Color::FromArgb(0, 122, 204);
            this->btnFind->ForeColor = Color::White;
            this->btnFind->FlatAppearance->BorderSize = 0;
            this->btnFind->DialogResult = System::Windows::Forms::DialogResult::OK;

            this->btnCancel->Text = L"Отмена";
            this->btnCancel->Location = System::Drawing::Point(180, 110);
            this->btnCancel->Size = System::Drawing::Size(100, 35);
            this->btnCancel->FlatStyle = FlatStyle::Flat;
            this->btnCancel->BackColor = Color::FromArgb(240, 240, 240);
            this->btnCancel->FlatAppearance->BorderSize = 0;
            this->btnCancel->DialogResult = System::Windows::Forms::DialogResult::Cancel;

            this->ClientSize = System::Drawing::Size(310, 170);
            this->Controls->Add(this->cmbField);
            this->Controls->Add(this->txtValue);
            this->Controls->Add(this->btnFind);
            this->Controls->Add(this->btnCancel);
            this->Controls->Add(this->lblField);
            this->Controls->Add(this->lblValue);
            this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
            this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
            this->Text = L"Поиск";
            this->AcceptButton = this->btnFind;
            this->CancelButton = this->btnCancel;
            this->ResumeLayout(false);
            this->PerformLayout();
        }
    };
}
