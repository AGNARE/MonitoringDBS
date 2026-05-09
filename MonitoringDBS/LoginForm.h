#pragma once

#include <string>

namespace MonitoringDBS {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;
	using namespace System::Security::Cryptography; // Для работы с криптографией
	using namespace System::Text;

	public ref class LoginForm : public System::Windows::Forms::Form
	{
	public:
		LoginForm(void)
		{
			InitializeComponent();
		}

	protected:
		~LoginForm()
		{
			if (components)
			{
				delete components;
			}
		}

	private:
		System::Windows::Forms::Label^ lblTitle;
		System::Windows::Forms::TextBox^ txtLogin;
		System::Windows::Forms::TextBox^ txtPassword;
		System::Windows::Forms::Button^ btnLogin;
		System::Windows::Forms::Label^ lblLogin;
		System::Windows::Forms::Label^ lblPassword;
		System::Windows::Forms::LinkLabel^ lnkRegister;
		System::ComponentModel::Container ^components;

#pragma region Windows Form Designer generated code
		void InitializeComponent(void)
		{
			this->lblTitle = (gcnew System::Windows::Forms::Label());
			this->txtLogin = (gcnew System::Windows::Forms::TextBox());
			this->txtPassword = (gcnew System::Windows::Forms::TextBox());
			this->btnLogin = (gcnew System::Windows::Forms::Button());
			this->lblLogin = (gcnew System::Windows::Forms::Label());
			this->lblPassword = (gcnew System::Windows::Forms::Label());
			this->lnkRegister = (gcnew System::Windows::Forms::LinkLabel());
			this->SuspendLayout();
			
			// Настройки окна
			this->BackColor = System::Drawing::Color::White;
			this->ClientSize = System::Drawing::Size(300, 320);
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
			this->MaximizeBox = false;
			this->MinimizeBox = false;
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;
			this->Text = L"Авторизация";
			this->AcceptButton = this->btnLogin;
			this->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9));

			// Заголовок
			this->lblTitle->Dock = System::Windows::Forms::DockStyle::Top;
			this->lblTitle->Font = (gcnew System::Drawing::Font(L"Segoe UI Semibold", 16));
			this->lblTitle->ForeColor = Color::FromArgb(45, 45, 45);
			this->lblTitle->Height = 80;
			this->lblTitle->Text = L"Вход в систему";
			this->lblTitle->TextAlign = System::Drawing::ContentAlignment::MiddleCenter;

			// Логин
			this->lblLogin->Text = L"Логин:";
			this->lblLogin->Location = System::Drawing::Point(40, 80);
			this->lblLogin->ForeColor = Color::Gray;
			this->lblLogin->AutoSize = true;

			this->txtLogin->Location = System::Drawing::Point(40, 100);
			this->txtLogin->Size = System::Drawing::Size(220, 25);
			this->txtLogin->Text = L"admin";

			// Пароль
			this->lblPassword->Text = L"Пароль:";
			this->lblPassword->Location = System::Drawing::Point(40, 140);
			this->lblPassword->ForeColor = Color::Gray;
			this->lblPassword->AutoSize = true;

			this->txtPassword->Location = System::Drawing::Point(40, 160);
			this->txtPassword->Size = System::Drawing::Size(220, 25);
			this->txtPassword->PasswordChar = '*';

			// Кнопка войти
			this->btnLogin->BackColor = System::Drawing::Color::FromArgb(0, 122, 204);
			this->btnLogin->ForeColor = System::Drawing::Color::White;
			this->btnLogin->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			this->btnLogin->FlatAppearance->BorderSize = 0;
			this->btnLogin->Font = (gcnew System::Drawing::Font(L"Segoe UI Semibold", 10));
			this->btnLogin->Location = System::Drawing::Point(40, 210);
			this->btnLogin->Size = System::Drawing::Size(220, 45);
			this->btnLogin->Text = L"Войти";
			this->btnLogin->Cursor = Cursors::Hand;
			this->btnLogin->Click += gcnew System::EventHandler(this, &LoginForm::btnLogin_Click);

			// Ссылка на регистрацию
			this->lnkRegister->Text = L"Зарегистрироваться";
			this->lnkRegister->Location = System::Drawing::Point(85, 270);
			this->lnkRegister->LinkColor = Color::FromArgb(0, 122, 204);
			this->lnkRegister->ActiveLinkColor = Color::FromArgb(0, 100, 180);
			this->lnkRegister->AutoSize = true;

			this->Controls->Add(this->lblTitle);
			this->Controls->Add(this->lblLogin);
			this->Controls->Add(this->txtLogin);
			this->Controls->Add(this->lblPassword);
			this->Controls->Add(this->txtPassword);
			this->Controls->Add(this->btnLogin);
			this->Controls->Add(this->lnkRegister);

			this->ResumeLayout(false);
			this->PerformLayout();
		}
#pragma endregion

	private:
		// Метод хеширования (Объяснение для защиты: 
		// "Мы не храним пароль, а превращаем его в уникальную строку фиксированной длины. 
		// Даже если базу украдут, пароль из хеша восстановить почти невозможно.")
		String^ ComputeHash(String^ input) {
			// Используем стандартный алгоритм SHA256 из библиотеки .NET Security
			SHA256^ sha256 = SHA256::Create();
			
			// Переводим строку в массив байтов (UTF8)
			array<Byte>^ bytes = Encoding::UTF8->GetBytes(input);
			
			// Вычисляем хеш
			array<Byte>^ hash = sha256->ComputeHash(bytes);
			
			// Переводим байты обратно в читаемую строку (в 16-ричном формате)
			StringBuilder^ sb = gcnew StringBuilder();
			for (int i = 0; i < hash->Length; i++) {
				sb->Append(hash[i].ToString(L"x2"));
			}
			return sb->ToString();
		}

		System::Void btnLogin_Click(System::Object^ sender, System::EventArgs^ e) {
			// Используем try-catch для обработки непредвиденных ошибок (требование 2 курса)
			try {
				String^ login = txtLogin->Text;
				String^ password = txtPassword->Text;

				if (String::IsNullOrWhiteSpace(login) || String::IsNullOrWhiteSpace(password)) {
					MessageBox::Show(L"Введите логин и пароль!", L"Внимание", MessageBoxButtons::OK, MessageBoxIcon::Warning);
					return;
				}

				// Хеш для пароля "1234"
				String^ adminHash = L"03ac674216f3e15c761ee1a5e255f067953623c8b388b4459e13f978d7c846f4";

				if (login == L"admin" && ComputeHash(password) == adminHash) {
					this->DialogResult = System::Windows::Forms::DialogResult::OK;
					this->Close();
				}
				else {
					MessageBox::Show(L"Неверный логин или пароль!", L"Ошибка доступа", MessageBoxButtons::OK, MessageBoxIcon::Error);
				}
			}
			catch (Exception^ ex) {
				// Если что-то пошло не так (например, системная ошибка)
				MessageBox::Show(L"Критическая ошибка: " + ex->Message, L"Ошибка", MessageBoxButtons::OK, MessageBoxIcon::Stop);
			}
		}

		System::Void lnkRegister_LinkClicked(System::Object^ sender, System::Windows::Forms::LinkLabelLinkClickedEventArgs^ e) {
			MessageBox::Show(L"Модуль регистрации находится в разработке.", L"Информация");
		}
	};
}
