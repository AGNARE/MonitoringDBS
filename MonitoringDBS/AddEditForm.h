// File: AddEditForm.h
#pragma once
#include "Abitura.h"
#include <msclr/marshal_cppstd.h>

namespace MonitoringDBS {
    using namespace System;
    using namespace System::ComponentModel;
    using namespace System::Collections;
    using namespace System::Windows::Forms;
    using namespace System::Data;
    using namespace System::Drawing;

    public ref class AddEditForm : public System::Windows::Forms::Form {
    private:
        System::Windows::Forms::TextBox^ txtFullName;
        System::Windows::Forms::NumericUpDown^ numBirthYear;
        System::Windows::Forms::TextBox^ txtSchool;
        System::Windows::Forms::NumericUpDown^ numAvgGrade;
        System::Windows::Forms::Button^ btnOK;
        System::Windows::Forms::Button^ btnCancel;
        System::Windows::Forms::Label^ lblName;
        System::Windows::Forms::Label^ lblYear;
        System::Windows::Forms::Label^ lblSchool;
        System::Windows::Forms::Label^ lblGrade;

    public:
        AddEditForm(void) {
            InitializeComponent();
            this->numBirthYear->Maximum = Decimal(DateTime::Now.Year);
            this->numBirthYear->Minimum = 1950;
            this->numAvgGrade->DecimalPlaces = 1;
            this->numAvgGrade->Increment = Decimal(0.1);
            this->numAvgGrade->Minimum = Decimal(2.0);
            this->numAvgGrade->Maximum = Decimal(5.0);
        }

        void SetData(const Abitura& a) {
            txtFullName->Text = gcnew String(a.getFullName().c_str());
            numBirthYear->Value = Decimal(a.getBirthYear());
            txtSchool->Text = gcnew String(a.getSchool().c_str());
            numAvgGrade->Value = Decimal(a.getAvgGrade());
        }

        Abitura GetData() {
            std::string name = msclr::interop::marshal_as<std::string>(txtFullName->Text->Trim());
            int year = (int)numBirthYear->Value;
            std::string school = msclr::interop::marshal_as<std::string>(txtSchool->Text->Trim());
            double grade = (double)numAvgGrade->Value;
            return Abitura(0, name, year, school, grade);
        }

    protected:
        ~AddEditForm() {
            if (components) delete components;
        }

    private:
        System::ComponentModel::Container^ components;

        void InitializeComponent(void) {
            this->txtFullName = (gcnew System::Windows::Forms::TextBox());
            this->numBirthYear = (gcnew System::Windows::Forms::NumericUpDown());
            this->txtSchool = (gcnew System::Windows::Forms::TextBox());
            this->numAvgGrade = (gcnew System::Windows::Forms::NumericUpDown());
            this->btnOK = (gcnew System::Windows::Forms::Button());
            this->btnCancel = (gcnew System::Windows::Forms::Button());
            this->lblName = (gcnew System::Windows::Forms::Label());
            this->lblYear = (gcnew System::Windows::Forms::Label());
            this->lblSchool = (gcnew System::Windows::Forms::Label());
            this->lblGrade = (gcnew System::Windows::Forms::Label());
            
            this->SuspendLayout();

            this->BackColor = Color::White;
            this->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9));

            // Labels
            this->lblName->Text = L"ФИО:";
            this->lblName->Location = System::Drawing::Point(25, 25);
            this->lblName->ForeColor = Color::FromArgb(64, 64, 64);
            
            this->lblYear->Text = L"Год рождения:";
            this->lblYear->Location = System::Drawing::Point(25, 65);
            this->lblYear->AutoSize = true;
            this->lblYear->ForeColor = Color::FromArgb(64, 64, 64);

            this->lblSchool->Text = L"Школа:";
            this->lblSchool->Location = System::Drawing::Point(25, 105);
            this->lblSchool->ForeColor = Color::FromArgb(64, 64, 64);

            this->lblGrade->Text = L"Ср. балл:";
            this->lblGrade->Location = System::Drawing::Point(25, 145);
            this->lblGrade->ForeColor = Color::FromArgb(64, 64, 64);

            // Inputs
            this->txtFullName->Location = System::Drawing::Point(130, 25);
            this->txtFullName->Size = System::Drawing::Size(200, 23);
            
            this->numBirthYear->Location = System::Drawing::Point(130, 65);
            this->numBirthYear->Size = System::Drawing::Size(200, 23);

            this->txtSchool->Location = System::Drawing::Point(130, 105);
            this->txtSchool->Size = System::Drawing::Size(200, 23);

            this->numAvgGrade->Location = System::Drawing::Point(130, 145);
            this->numAvgGrade->Size = System::Drawing::Size(200, 23);

            // Buttons
            this->btnOK->Text = L"Сохранить";
            this->btnOK->Location = System::Drawing::Point(100, 200);
            this->btnOK->Size = System::Drawing::Size(110, 35);
            this->btnOK->FlatStyle = FlatStyle::Flat;
            this->btnOK->BackColor = Color::FromArgb(0, 122, 204);
            this->btnOK->ForeColor = Color::White;
            this->btnOK->FlatAppearance->BorderSize = 0;
            this->btnOK->DialogResult = System::Windows::Forms::DialogResult::OK;
            this->btnOK->Click += gcnew System::EventHandler(this, &AddEditForm::btnOK_Click);

            this->btnCancel->Text = L"Отмена";
            this->btnCancel->Location = System::Drawing::Point(220, 200);
            this->btnCancel->Size = System::Drawing::Size(110, 35);
            this->btnCancel->FlatStyle = FlatStyle::Flat;
            this->btnCancel->BackColor = Color::FromArgb(240, 240, 240);
            this->btnCancel->FlatAppearance->BorderSize = 0;
            this->btnCancel->DialogResult = System::Windows::Forms::DialogResult::Cancel;

            // Form
            this->ClientSize = System::Drawing::Size(350, 240);
            this->Controls->Add(this->txtFullName);
            this->Controls->Add(this->numBirthYear);
            this->Controls->Add(this->txtSchool);
            this->Controls->Add(this->numAvgGrade);
            this->Controls->Add(this->btnOK);
            this->Controls->Add(this->btnCancel);
            this->Controls->Add(this->lblName);
            this->Controls->Add(this->lblYear);
            this->Controls->Add(this->lblSchool);
            this->Controls->Add(this->lblGrade);
            this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
            this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
            this->Text = L"Данные абитуриента";
            this->AcceptButton = this->btnOK;
            this->CancelButton = this->btnCancel;
            this->ResumeLayout(false);
            this->PerformLayout();
        }

        System::Void btnOK_Click(System::Object^ sender, System::EventArgs^ e) {
            if (String::IsNullOrWhiteSpace(txtFullName->Text) || String::IsNullOrWhiteSpace(txtSchool->Text)) {
                MessageBox::Show(L"Пожалуйста, заполните все поля.", L"Предупреждение", 
                    MessageBoxButtons::OK, MessageBoxIcon::Warning);
                this->DialogResult = System::Windows::Forms::DialogResult::None;
            }
        }
    };
}
