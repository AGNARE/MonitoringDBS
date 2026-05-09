// File: MainForm.cpp
#include "MainForm.h"
#include "LoginForm.h"

using namespace System;
using namespace System::Windows::Forms;

[STAThreadAttribute]
int main(array<String^>^ args) {
    Application::EnableVisualStyles();
    Application::SetCompatibleTextRenderingDefault(false);

    // 1. Показываем форму логина
    MonitoringDBS::LoginForm^ loginForm = gcnew MonitoringDBS::LoginForm();
    
    // Если вход успешен
    try {
        if (loginForm->ShowDialog() == DialogResult::OK) {
            // 2. Запускаем основную форму
            MonitoringDBS::MainForm^ mainForm = gcnew MonitoringDBS::MainForm();
            Application::Run(mainForm);
        }
    }
    catch (Exception^ ex) {
        MessageBox::Show(L"Критическая ошибка при запуске: " + ex->Message, L"Ошибка", MessageBoxButtons::OK, MessageBoxIcon::Stop);
    }
    
    // Если форма закрыта или отмена — приложение завершится само
    return 0;
}
