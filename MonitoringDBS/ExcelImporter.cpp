/**
 * @file ExcelImporter.cpp
 * @brief Реализация импорта через Microsoft Excel Automation (Interop).
 * @author Багылов А.Б., гр. ПИ-3-24
 * @date 27.04.2026
 */

#include "ExcelImporter.h"
#include "Abitura.h"
#include <msclr/marshal_cppstd.h>

#pragma managed

using namespace System;
using namespace System::Reflection;
using namespace System::Runtime::InteropServices;

/**
 * @brief Импортирует данные абитуриентов, напрямую управляя приложением Excel.
 * В этой версии полностью удалены лямбда-выражения для совместимости с C++/CLI.
 */
std::vector<Abitura> ExcelImporter::import(const std::string& filePath) {
    std::vector<Abitura> results;
    errors.clear();

    Object^ excelApp = nullptr;
    Object^ workbooks = nullptr;
    Object^ workbook = nullptr;
    Object^ sheets = nullptr;
    Object^ sheet = nullptr;
    
    Type^ excelType = Type::GetTypeFromProgID("Excel.Application");

    try {
        if (excelType == nullptr) {
            throw gcnew Exception("Microsoft Excel не обнаружен.");
        }

        // Создаем экземпляр Excel
        excelApp = Activator::CreateInstance(excelType);
        
        // Настройки видимости
        excelType->InvokeMember("Visible", BindingFlags::SetProperty, nullptr, excelApp, gcnew array<Object^> { false });
        excelType->InvokeMember("DisplayAlerts", BindingFlags::SetProperty, nullptr, excelApp, gcnew array<Object^> { false });

        // Открываем файл
        workbooks = excelType->InvokeMember("Workbooks", BindingFlags::GetProperty, nullptr, excelApp, nullptr);
        array<Object^>^ openArgs = { gcnew String(filePath.c_str()) };
        workbook = workbooks->GetType()->InvokeMember("Open", BindingFlags::InvokeMethod, nullptr, workbooks, openArgs);

        // Получаем первый лист
        sheets = workbook->GetType()->InvokeMember("Worksheets", BindingFlags::GetProperty, nullptr, workbook, nullptr);
        sheet = sheets->GetType()->InvokeMember("Item", BindingFlags::GetProperty, nullptr, sheets, gcnew array<Object^> { 1 });

        // Определяем количество строк
        Object^ usedRange = sheet->GetType()->InvokeMember("UsedRange", BindingFlags::GetProperty, nullptr, sheet, nullptr);
        Object^ rows = usedRange->GetType()->InvokeMember("Rows", BindingFlags::GetProperty, nullptr, usedRange, nullptr);
        int rowCount = (int)rows->GetType()->InvokeMember("Count", BindingFlags::GetProperty, nullptr, rows, nullptr);

        for (int i = 2; i <= rowCount; i++) {
            try {
                // Прямое чтение ячеек без использования лямбд

                // 1. ФИО (Столбец A)
                array<Object^>^ args1 = { i, 1 };
                Object^ cell1 = sheet->GetType()->InvokeMember("Cells", BindingFlags::GetProperty, nullptr, sheet, args1);
                Object^ val1 = cell1->GetType()->InvokeMember("Value2", BindingFlags::GetProperty, nullptr, cell1, nullptr);
                String^ name = (val1 != nullptr) ? val1->ToString() : "";
                
                if (String::IsNullOrWhiteSpace(name)) continue;

                // 2. Год (Столбец B)
                array<Object^>^ args2 = { i, 2 };
                Object^ cell2 = sheet->GetType()->InvokeMember("Cells", BindingFlags::GetProperty, nullptr, sheet, args2);
                Object^ val2 = cell2->GetType()->InvokeMember("Value2", BindingFlags::GetProperty, nullptr, cell2, nullptr);
                String^ sYear = (val2 != nullptr) ? val2->ToString() : "0";
                int year = Convert::ToInt32(sYear);

                // 3. Школа (Столбец C)
                array<Object^>^ args3 = { i, 3 };
                Object^ cell3 = sheet->GetType()->InvokeMember("Cells", BindingFlags::GetProperty, nullptr, sheet, args3);
                Object^ val3 = cell3->GetType()->InvokeMember("Value2", BindingFlags::GetProperty, nullptr, cell3, nullptr);
                String^ school = (val3 != nullptr) ? val3->ToString() : "";

                // 4. Балл (Столбец D)
                array<Object^>^ args4 = { i, 4 };
                Object^ cell4 = sheet->GetType()->InvokeMember("Cells", BindingFlags::GetProperty, nullptr, sheet, args4);
                Object^ val4 = cell4->GetType()->InvokeMember("Value2", BindingFlags::GetProperty, nullptr, cell4, nullptr);
                String^ sGrade = (val4 != nullptr) ? val4->ToString() : "0";
                
                // Обработка разделителя дробной части
                sGrade = sGrade->Replace(".", ",");
                double grade = Convert::ToDouble(sGrade);

                // Конвертация в нативные типы для конструктора Abitura
                std::string stdName = msclr::interop::marshal_as<std::string>(name->Trim());
                std::string stdSchool = msclr::interop::marshal_as<std::string>(school->Trim());

                Abitura abi(0, stdName, year, stdSchool, grade);
                abi.validateOrThrow();
                results.push_back(abi);
            }
            catch (Exception^ ex) {
                // Запись ошибки в лог импорта
                std::string err = msclr::interop::marshal_as<std::string>(ex->Message);
                errors.push_back("Строка " + std::to_string(i) + ": " + err);
            }
        }
    }
    catch (Exception^ ex) {
        std::string fatal = msclr::interop::marshal_as<std::string>(ex->Message);
        throw std::runtime_error("Критическая ошибка Excel: " + fatal);
    }
    finally {
        // Гарантированное освобождение ресурсов COM
        if (workbook != nullptr) {
            workbook->GetType()->InvokeMember("Close", BindingFlags::InvokeMethod, nullptr, workbook, gcnew array<Object^> { false });
            Marshal::ReleaseComObject(workbook);
        }
        if (excelApp != nullptr) {
            excelType->InvokeMember("Quit", BindingFlags::InvokeMethod, nullptr, excelApp, nullptr);
            Marshal::ReleaseComObject(excelApp);
        }
        
        if (sheet != nullptr) Marshal::ReleaseComObject(sheet);
        if (sheets != nullptr) Marshal::ReleaseComObject(sheets);
        if (workbooks != nullptr) Marshal::ReleaseComObject(workbooks);
        
        // Принудительный сбор мусора для очистки процессов Excel
        GC::Collect();
        GC::WaitForPendingFinalizers();
    }

    return results;
}
