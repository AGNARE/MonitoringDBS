// File: MainForm.h
#pragma once
#include "Abitura.h"
#include "Controller.h"
#include "AddEditForm.h"
#include "SearchForm.h"
#include "StatisticsCalculator.h"
#include "ExcelImporter.h"
#include <msclr/marshal_cppstd.h>
#include <vector>
#include <fstream>

namespace MonitoringDBS {
    using namespace System;
    using namespace System::ComponentModel;
    using namespace System::Collections;
    using namespace System::Windows::Forms;
    using namespace System::Data;
    using namespace System::Drawing;

    /**
     * @brief Компаратор для сортировки школ по среднему баллу.
     * Вынесен из RefreshStatisticsPage для обхода ошибки C3923 (лямбды в управляемых классах).
     */
    static bool CompareSchoolsByAvg(const std::pair<std::string, double>& a, const std::pair<std::string, double>& b) {
        return a.second > b.second;
    }

    /**
     * @class MainForm
     * @brief Главная форма приложения с поддержкой адаптивного интерфейса и вкладок.
     * Добавлена поддержка масштабирования элементов управления и полноэкранного режима.
     */
    public ref class MainForm : public System::Windows::Forms::Form {
    private:
        Controller* controller; 
        System::ComponentModel::BackgroundWorker^ bwStats;
        System::Windows::Forms::Panel^ pnlLoadingOverlay;
        System::Windows::Forms::Label^ lblLoading;
        StatisticsReport* lastReport;

        System::Windows::Forms::Panel^ pnlSideBar;
        System::Windows::Forms::Label^ lblLogo1;
        System::Windows::Forms::Label^ lblLogo2;
        System::Windows::Forms::Button^ btnDatabase;
        System::Windows::Forms::Button^ btnTrash;
        System::Windows::Forms::Button^ btnStats;
        System::Windows::Forms::Button^ btnLogout;

        System::Windows::Forms::TabControl^ tabControl1;
        System::Windows::Forms::TabPage^ tabPageMain;
        System::Windows::Forms::TabPage^ tabPageTrash;
        System::Windows::Forms::TabPage^ tabPageStats;

        System::Windows::Forms::DataGridView^ dgvMain;
        System::Windows::Forms::DataGridView^ dgvTrash;
        
        // Компоненты страницы статистики
        System::Windows::Forms::Panel^ pnlStatsContent;
        System::Windows::Forms::Label^ lblStatsTitle;
        System::Windows::Forms::Label^ lblStatsSubTitle;
        System::Windows::Forms::TableLayoutPanel^ tlpStatsCards;
        
        // Карточки статистики
        System::Windows::Forms::Panel^ pnlCardTotal;
        System::Windows::Forms::Panel^ pnlCardAvg;
        System::Windows::Forms::Panel^ pnlCardHigh;
        System::Windows::Forms::Panel^ pnlCardSchools;

        System::Windows::Forms::Button^ btnExportStats;
        
        System::Windows::Forms::NumericUpDown^ nudStatsYearFrom;
        System::Windows::Forms::NumericUpDown^ nudStatsYearTo;
        System::Windows::Forms::Label^ lblStatsYearFrom;
        System::Windows::Forms::Label^ lblStatsYearTo;
        System::Windows::Forms::Label^ lblStatsFilterTitle;

        System::Windows::Forms::TableLayoutPanel^ tlpStatsGrids;
        System::Windows::Forms::FlowLayoutPanel^ flpStatsFilters;
        
        // Контейнеры для графиков
        System::Windows::Forms::Panel^ pnlYearChart;
        System::Windows::Forms::Panel^ pnlSchoolRating;
        System::Windows::Forms::FlowLayoutPanel^ flpYearBars;
        System::Windows::Forms::FlowLayoutPanel^ flpSchoolRating;
        System::Windows::Forms::Label^ lblYearLegend;
        System::Windows::Forms::Label^ lblSchoolLegend;

        System::Windows::Forms::Panel^ pnlTopActions;
        System::Windows::Forms::FlowLayoutPanel^ flpMainActions;
        System::Windows::Forms::Button^ btnAdd;
        System::Windows::Forms::Button^ btnEdit;
        System::Windows::Forms::Button^ btnDelete;
        System::Windows::Forms::Button^ btnSearch;
        System::Windows::Forms::Button^ btnResetSearch;
        System::Windows::Forms::Button^ btnImport;

        System::Windows::Forms::Panel^ pnlTrashActions;
        System::Windows::Forms::Button^ btnRestore;
        System::Windows::Forms::Button^ btnRestoreAll;
        System::Windows::Forms::Button^ btnClearTrash;

        System::Windows::Forms::StatusStrip^ statusStrip1;
        System::Windows::Forms::ToolStripStatusLabel^ statusLabel;
        
        System::Windows::Forms::Panel^ pnlSidebarIndicator;

        void SetDoubleBuffered(Control^ c) {
            auto prop = c->GetType()->GetProperty("DoubleBuffered", System::Reflection::BindingFlags::Instance | System::Reflection::BindingFlags::NonPublic);
            if (prop) prop->SetValue(c, true);
        }

        void UpdateSidebarButtons(Button^ activeBtn) {
            // Сбрасываем стиль для всех кнопок
            array<Button^>^ buttons = { btnDatabase, btnTrash, btnStats, btnLogout };
            for each (Button ^ btn in buttons) {
                if (btn == nullptr) continue;
                btn->BackColor = Color::Transparent;
                btn->ForeColor = Color::FromArgb(160, 174, 192);
            }

            if (activeBtn != nullptr) {
                activeBtn->BackColor = Color::FromArgb(45, 55, 72);
                activeBtn->ForeColor = Color::White;
                pnlSidebarIndicator->Visible = true;
                pnlSidebarIndicator->Location = Point(0, activeBtn->Location.Y);
                pnlSidebarIndicator->BringToFront();
            }
        }

    public:
        MainForm(void) {
            lastReport = new StatisticsReport();
            InitializeComponent();
            
            // Глобальные настройки отрисовки
            this->DoubleBuffered = true;
            this->SetStyle(ControlStyles::OptimizedDoubleBuffer | ControlStyles::AllPaintingInWmPaint | ControlStyles::UserPaint, true);
            
            // Включаем DoubleBuffering для всех контейнеров
            SetDoubleBuffered(this->pnlSideBar);
            SetDoubleBuffered(this->pnlStatsContent);
            SetDoubleBuffered(this->flpYearBars);
            SetDoubleBuffered(this->flpSchoolRating);
            SetDoubleBuffered(this->tabControl1);

            try {
                controller = new Controller("students.dat");
                UpdateSidebarButtons(btnDatabase);
                RefreshAllGrids();
            }
            catch (const std::exception& ex) {
                MessageBox::Show(gcnew String(ex.what()), L"Ошибка БД", MessageBoxButtons::OK, MessageBoxIcon::Error);
            }
        }

    protected:
        ~MainForm() {
            if (components) delete components;
            if (controller) delete controller;
            if (lastReport) delete lastReport;
        }

    private:
        System::ComponentModel::Container^ components;

        void AddHeaderLabel(Panel^ header, String^ txt, int x, int w) {
            Label^ l = gcnew Label();
            l->Text = txt;
            l->Location = Point(x, 0);
            l->Size = System::Drawing::Size(w, 30);
            l->Font = gcnew System::Drawing::Font(L"Segoe UI", 7, FontStyle::Bold);
            l->ForeColor = Color::FromArgb(160, 174, 192); // Более мягкий цвет
            l->TextAlign = ContentAlignment::MiddleCenter;
            header->Controls->Add(l);
        }

        System::Void bwStats_DoWork(Object^ sender, System::ComponentModel::DoWorkEventArgs^ e) {
            array<Object^>^ args = safe_cast<array<Object^>^>(e->Argument);
            int yearFrom = (int)args[0];
            int yearTo = (int)args[1];
            // Возвращаем указатель на новый отчет через IntPtr для обхода ограничений Object^
            e->Result = gcnew IntPtr(new StatisticsReport(StatisticsCalculator::calculate(controller->getActive(), yearFrom, yearTo)));
        }

        System::Void bwStats_RunWorkerCompleted(Object^ sender, System::ComponentModel::RunWorkerCompletedEventArgs^ e) {
            if (e->Error != nullptr) {
                MessageBox::Show(L"Ошибка при расчете статистики: " + gcnew String(e->Error->Message), L"Ошибка", MessageBoxButtons::OK, MessageBoxIcon::Error);
            }
            else {
                IntPtr ptr = (IntPtr)e->Result;
                StatisticsReport* res = (StatisticsReport*)ptr.ToPointer();
                if (res) {
                    *lastReport = *res;
                    delete res;
                    UpdateStatisticsUI(*lastReport);
                }
            }
            pnlLoadingOverlay->Visible = false;
        }

        void SetupMenuBtn(Button^ btn, String^ text, int y) {
            btn->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            btn->FlatAppearance->BorderSize = 0;
            btn->FlatAppearance->MouseOverBackColor = Color::FromArgb(45, 55, 72);
            btn->FlatAppearance->MouseDownBackColor = Color::FromArgb(26, 32, 44);
            btn->ForeColor = Color::FromArgb(160, 174, 192);
            btn->BackColor = Color::Transparent;
            btn->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10));
            btn->Text = text;
            btn->Size = System::Drawing::Size(220, 50);
            btn->Location = System::Drawing::Point(0, y);
            btn->TextAlign = System::Drawing::ContentAlignment::MiddleLeft;
            btn->Padding = System::Windows::Forms::Padding(25, 0, 0, 0);
            btn->Cursor = System::Windows::Forms::Cursors::Hand;
            this->pnlSideBar->Controls->Add(btn);
        }

        void SetupActionBtn(Button^ btn, String^ text, int x, Color color, Control^ parent) {
            btn->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            btn->BackColor = color;
            btn->ForeColor = Color::White;
            btn->Text = text;
            btn->Size = System::Drawing::Size(120, 38);
            btn->Location = System::Drawing::Point(x, 10);
            btn->Font = (gcnew System::Drawing::Font(L"Segoe UI Semibold", 9));
            btn->FlatAppearance->BorderSize = 0;
            parent->Controls->Add(btn);
        }

        void SetupStatsCard(Panel^ pnl, String^ title, String^ value, String^ footer, Color valColor) {
            pnl->Dock = DockStyle::Fill;
            pnl->BackColor = Color::White;
            pnl->Margin = System::Windows::Forms::Padding(0, 0, 20, 0);

            // Тень и скругление имитируем через рамку (WinForms ограничение)
            pnl->Paint += gcnew PaintEventHandler(this, &MainForm::OnCardPaint);

            Label^ lblTitle = gcnew Label();
            lblTitle->Text = title;
            lblTitle->Font = gcnew System::Drawing::Font(L"Segoe UI Semibold", 7);
            lblTitle->ForeColor = Color::FromArgb(160, 174, 192);
            lblTitle->AutoSize = true;
            lblTitle->Location = Point(20, 18);
            pnl->Controls->Add(lblTitle);

            Label^ lblVal = gcnew Label();
            lblVal->Name = L"lblValue";
            lblVal->Text = value;
            lblVal->Font = gcnew System::Drawing::Font(L"Segoe UI Bold", 20);
            lblVal->ForeColor = valColor;
            lblVal->AutoSize = true;
            lblVal->Location = Point(18, 38);
            pnl->Controls->Add(lblVal);

            Label^ lblFoot = gcnew Label();
            lblFoot->Name = L"lblFooter";
            lblFoot->Text = footer;
            lblFoot->Font = gcnew System::Drawing::Font(L"Segoe UI", 7);
            lblFoot->ForeColor = Color::FromArgb(160, 174, 192);
            lblFoot->AutoSize = true;
            lblFoot->Location = Point(20, 82);
            pnl->Controls->Add(lblFoot);
        }

        System::Void OnCardPaint(Object^ sender, PaintEventArgs^ e) {
            Panel^ p = safe_cast<Panel^>(sender);
            e->Graphics->SmoothingMode = System::Drawing::Drawing2D::SmoothingMode::AntiAlias;
            // Рисуем легкую рамку вместо тени
            Pen^ pen = gcnew Pen(Color::FromArgb(237, 242, 247), 1);
            e->Graphics->DrawRectangle(pen, 0, 0, p->Width - 1, p->Height - 1);
        }

        void SetupGridPanel(Panel^ p, String^ title) {
            p->Dock = DockStyle::Fill;
            p->BackColor = Color::White;
            p->Padding = System::Windows::Forms::Padding(25);

            Label^ lbl = gcnew Label();
            lbl->Text = title;
            lbl->Font = gcnew System::Drawing::Font(L"Segoe UI Bold", 10);
            lbl->ForeColor = Color::FromArgb(113, 128, 150);
            lbl->AutoSize = true;
            lbl->Location = Point(25, 20);
            p->Controls->Add(lbl);
        }

        void InitializeComponent(void) {
            this->pnlSideBar = (gcnew System::Windows::Forms::Panel());
            this->bwStats = (gcnew System::ComponentModel::BackgroundWorker());
            this->bwStats->WorkerSupportsCancellation = true; // Поддержка отмены
            
            this->pnlLoadingOverlay = (gcnew System::Windows::Forms::Panel());
            this->lblLoading = (gcnew System::Windows::Forms::Label());
            
            this->bwStats->DoWork += gcnew System::ComponentModel::DoWorkEventHandler(this, &MainForm::bwStats_DoWork);
            this->bwStats->RunWorkerCompleted += gcnew System::ComponentModel::RunWorkerCompletedEventHandler(this, &MainForm::bwStats_RunWorkerCompleted);

            this->tabControl1 = (gcnew System::Windows::Forms::TabControl());
            this->tabPageMain = (gcnew System::Windows::Forms::TabPage());
            this->tabPageTrash = (gcnew System::Windows::Forms::TabPage());
            this->tabPageStats = (gcnew System::Windows::Forms::TabPage());
            this->dgvMain = (gcnew System::Windows::Forms::DataGridView());
            this->dgvTrash = (gcnew System::Windows::Forms::DataGridView());
            this->pnlTopActions = (gcnew System::Windows::Forms::Panel());
            this->flpMainActions = (gcnew System::Windows::Forms::FlowLayoutPanel());
            this->pnlTrashActions = (gcnew System::Windows::Forms::Panel());
            this->statusStrip1 = (gcnew System::Windows::Forms::StatusStrip());
            this->statusLabel = (gcnew System::Windows::Forms::ToolStripStatusLabel());
            
            this->nudStatsYearFrom = (gcnew System::Windows::Forms::NumericUpDown());
            this->nudStatsYearTo = (gcnew System::Windows::Forms::NumericUpDown());
            this->lblStatsYearFrom = (gcnew System::Windows::Forms::Label());
            this->lblStatsYearTo = (gcnew System::Windows::Forms::Label());
            this->lblStatsFilterTitle = (gcnew System::Windows::Forms::Label());
            this->tlpStatsGrids = (gcnew System::Windows::Forms::TableLayoutPanel());
            this->flpStatsFilters = (gcnew System::Windows::Forms::FlowLayoutPanel());
            
            this->pnlStatsContent = (gcnew System::Windows::Forms::Panel());
            this->lblStatsTitle = (gcnew System::Windows::Forms::Label());
            this->lblStatsSubTitle = (gcnew System::Windows::Forms::Label());
            this->tlpStatsCards = (gcnew System::Windows::Forms::TableLayoutPanel());
            
            this->pnlCardTotal = (gcnew System::Windows::Forms::Panel());
            this->pnlCardAvg = (gcnew System::Windows::Forms::Panel());
            this->pnlCardHigh = (gcnew System::Windows::Forms::Panel());
            this->pnlCardSchools = (gcnew System::Windows::Forms::Panel());

            this->btnExportStats = (gcnew System::Windows::Forms::Button());

            this->pnlYearChart = (gcnew System::Windows::Forms::Panel());
            this->pnlSchoolRating = (gcnew System::Windows::Forms::Panel());
            this->flpYearBars = (gcnew System::Windows::Forms::FlowLayoutPanel());
            this->flpSchoolRating = (gcnew System::Windows::Forms::FlowLayoutPanel());
            this->lblYearLegend = (gcnew System::Windows::Forms::Label());
            this->lblSchoolLegend = (gcnew System::Windows::Forms::Label());

            this->btnAdd = (gcnew System::Windows::Forms::Button());
            this->btnEdit = (gcnew System::Windows::Forms::Button());
            this->btnDelete = (gcnew System::Windows::Forms::Button());
            this->btnSearch = (gcnew System::Windows::Forms::Button());
            this->btnResetSearch = (gcnew System::Windows::Forms::Button());
            this->btnImport = (gcnew System::Windows::Forms::Button());
            
            this->btnRestore = (gcnew System::Windows::Forms::Button());
            this->btnRestoreAll = (gcnew System::Windows::Forms::Button());
            this->btnClearTrash = (gcnew System::Windows::Forms::Button());

            this->lblLogo1 = (gcnew System::Windows::Forms::Label());
            this->lblLogo2 = (gcnew System::Windows::Forms::Label());
            this->btnDatabase = (gcnew System::Windows::Forms::Button());
            this->btnTrash = (gcnew System::Windows::Forms::Button());
            this->btnStats = (gcnew System::Windows::Forms::Button());
            this->btnLogout = (gcnew System::Windows::Forms::Button());
            
            this->pnlSidebarIndicator = (gcnew System::Windows::Forms::Panel());

            this->SuspendLayout();

            // Sidebar
            this->pnlSideBar->BackColor = Color::FromArgb(26, 32, 44); 
            this->pnlSideBar->Dock = DockStyle::Left;
            this->pnlSideBar->Size = System::Drawing::Size(220, 650);
            
            this->lblLogo1->Text = L"MONITORING";
            this->lblLogo1->Font = (gcnew System::Drawing::Font(L"Segoe UI Semibold", 10));
            this->lblLogo1->ForeColor = Color::White;
            this->lblLogo1->Location = System::Drawing::Point(20, 30);
            this->lblLogo1->AutoSize = true;
            this->pnlSideBar->Controls->Add(this->lblLogo1);

            this->lblLogo2->Text = L"DBS";
            this->lblLogo2->Font = (gcnew System::Drawing::Font(L"Segoe UI Bold", 10));
            this->lblLogo2->ForeColor = Color::White;
            this->lblLogo2->Location = System::Drawing::Point(115, 30); 
            this->lblLogo2->AutoSize = true;
            this->pnlSideBar->Controls->Add(this->lblLogo2);

            this->pnlSidebarIndicator->BackColor = Color::FromArgb(66, 153, 225);
            this->pnlSidebarIndicator->Size = System::Drawing::Size(4, 50);
            this->pnlSidebarIndicator->Visible = false;
            this->pnlSideBar->Controls->Add(pnlSidebarIndicator);

            SetupMenuBtn(this->btnDatabase, L"   База данных", 100);
            SetupMenuBtn(this->btnTrash, L"   Корзина", 150);
            SetupMenuBtn(this->btnStats, L"   Статистика", 200);
            
            SetupMenuBtn(this->btnLogout, L"   Выход", 500);
            this->btnLogout->Anchor = AnchorStyles::Bottom | AnchorStyles::Left;
            this->btnLogout->Location = Point(0, this->pnlSideBar->Height - 70);
            
            this->btnDatabase->Click += gcnew System::EventHandler(this, &MainForm::btnDatabase_Click);
            this->btnTrash->Click += gcnew System::EventHandler(this, &MainForm::btnTrash_Click);
            this->btnStats->Click += gcnew System::EventHandler(this, &MainForm::btnStats_Click);
            this->btnLogout->Click += gcnew System::EventHandler(this, &MainForm::btnLogout_Click);

            // TabControl
            this->tabControl1->Appearance = TabAppearance::FlatButtons;
            this->tabControl1->ItemSize = System::Drawing::Size(0, 1);
            this->tabControl1->SizeMode = TabSizeMode::Fixed;
            this->tabControl1->Dock = System::Windows::Forms::DockStyle::Fill;
            this->tabControl1->Location = System::Drawing::Point(220, 0);
            this->tabControl1->SelectedIndexChanged += gcnew System::EventHandler(this, &MainForm::tabControl1_SelectedIndexChanged);

            // Tab Stats
            this->tabPageStats->BackColor = Color::FromArgb(247, 250, 252);
            this->pnlStatsContent->Dock = DockStyle::Fill;
            this->pnlStatsContent->Padding = System::Windows::Forms::Padding(40);
            this->pnlStatsContent->AutoScroll = true;
            this->tabPageStats->Controls->Add(pnlStatsContent);

            this->lblStatsTitle->Text = L"Аналитический отчёт по базе данных";
            this->lblStatsTitle->Font = (gcnew System::Drawing::Font(L"Segoe UI Bold", 18));
            this->lblStatsTitle->ForeColor = Color::FromArgb(45, 55, 72);
            this->lblStatsTitle->AutoSize = true;
            this->lblStatsTitle->Location = Point(40, 40);
            this->pnlStatsContent->Controls->Add(lblStatsTitle);

            this->lblStatsSubTitle->Text = L"Активных записей: 0 • данные актуальны";
            this->lblStatsSubTitle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10));
            this->lblStatsSubTitle->ForeColor = Color::FromArgb(160, 174, 192);
            this->lblStatsSubTitle->AutoSize = true;
            this->lblStatsSubTitle->Location = Point(42, 75);
            this->pnlStatsContent->Controls->Add(lblStatsSubTitle);

            // Кнопка экспорта и фильтры в один ряд (сверху для доступности)
            this->flpStatsFilters->Location = Point(40, 115);
            this->flpStatsFilters->Size = System::Drawing::Size(1000, 50);
            this->flpStatsFilters->FlowDirection = FlowDirection::LeftToRight;
            this->pnlStatsContent->Controls->Add(flpStatsFilters);

            this->btnExportStats->Text = L"Экспортировать CSV";
            this->btnExportStats->FlatStyle = FlatStyle::Flat;
            this->btnExportStats->BackColor = Color::FromArgb(66, 153, 225);
            this->btnExportStats->ForeColor = Color::White;
            this->btnExportStats->Font = gcnew System::Drawing::Font(L"Segoe UI Semibold", 9);
            this->btnExportStats->Size = System::Drawing::Size(180, 40);
            this->btnExportStats->FlatAppearance->BorderSize = 0;
            this->btnExportStats->Margin = System::Windows::Forms::Padding(0, 0, 20, 0);
            this->btnExportStats->Click += gcnew System::EventHandler(this, &MainForm::btnExportStats_Click);
            this->flpStatsFilters->Controls->Add(btnExportStats);

            Button^ btnRefresh = gcnew Button();
            Label^ lblF = gcnew Label();
            Label^ lblT = gcnew Label();

            btnRefresh->Text = L"Обновить";
            btnRefresh->FlatStyle = FlatStyle::Flat;
            btnRefresh->BackColor = Color::FromArgb(72, 187, 120);
            btnRefresh->ForeColor = Color::White;
            btnRefresh->Font = gcnew System::Drawing::Font(L"Segoe UI Semibold", 9);
            btnRefresh->Size = System::Drawing::Size(120, 40);
            btnRefresh->FlatAppearance->BorderSize = 0;
            btnRefresh->Margin = System::Windows::Forms::Padding(0, 0, 40, 0);
            btnRefresh->Click += gcnew System::EventHandler(this, &MainForm::OnStatsFilterChanged);
            this->flpStatsFilters->Controls->Add(btnRefresh);

            lblF->Text = L"Год от:"; lblF->AutoSize = true; lblF->Margin = System::Windows::Forms::Padding(0, 12, 5, 0);
            this->flpStatsFilters->Controls->Add(lblF);
            
            this->nudStatsYearFrom->Minimum = 1900; this->nudStatsYearFrom->Maximum = 2100;
            this->nudStatsYearFrom->Value = 1990; this->nudStatsYearFrom->Size = System::Drawing::Size(70, 40);
            this->nudStatsYearFrom->Margin = System::Windows::Forms::Padding(0, 8, 20, 0);
            this->flpStatsFilters->Controls->Add(nudStatsYearFrom);

            lblT->Text = L"до:"; lblT->AutoSize = true; lblT->Margin = System::Windows::Forms::Padding(0, 12, 5, 0);
            this->flpStatsFilters->Controls->Add(lblT);

            this->nudStatsYearTo->Minimum = 1900; this->nudStatsYearTo->Maximum = 2100;
            this->nudStatsYearTo->Value = 2026; this->nudStatsYearTo->Size = System::Drawing::Size(70, 40);
            this->nudStatsYearTo->Margin = System::Windows::Forms::Padding(0, 8, 0, 0);
            this->flpStatsFilters->Controls->Add(nudStatsYearTo);

            // Карточки (сдвинуты вниз)
            this->tlpStatsCards->Location = Point(40, 175);
            this->tlpStatsCards->Size = System::Drawing::Size(1000, 130);
            this->tlpStatsCards->ColumnCount = 4;
            this->tlpStatsCards->RowCount = 1;
            this->tlpStatsCards->ColumnStyles->Add(gcnew ColumnStyle(SizeType::Percent, 25));
            this->tlpStatsCards->ColumnStyles->Add(gcnew ColumnStyle(SizeType::Percent, 25));
            this->tlpStatsCards->ColumnStyles->Add(gcnew ColumnStyle(SizeType::Percent, 25));
            this->tlpStatsCards->ColumnStyles->Add(gcnew ColumnStyle(SizeType::Percent, 25));
            this->tlpStatsCards->Anchor = AnchorStyles::Top | AnchorStyles::Left | AnchorStyles::Right;
            this->pnlStatsContent->Controls->Add(tlpStatsCards);

            SetupStatsCard(pnlCardTotal, L"АБИТУРИЕНТОВ", L"0", L"в базе данных", Color::FromArgb(66, 153, 225));
            SetupStatsCard(pnlCardAvg, L"СРЕДНИЙ БАЛЛ", L"0,00", L"мин 0.0 • макс 0.0", Color::FromArgb(72, 187, 120));
            SetupStatsCard(pnlCardHigh, L"ОТЛИЧНИКИ >4,0", L"0", L"≈ 0% от базы", Color::FromArgb(237, 137, 54));
            SetupStatsCard(pnlCardSchools, L"ШКОЛ В БАЗЕ", L"0", L"лидер: нет", Color::FromArgb(66, 153, 225));

            this->tlpStatsCards->Controls->Add(pnlCardTotal, 0, 0);
            this->tlpStatsCards->Controls->Add(pnlCardAvg, 1, 0);
            this->tlpStatsCards->Controls->Add(pnlCardHigh, 2, 0);
            this->tlpStatsCards->Controls->Add(pnlCardSchools, 3, 0);

            // Сетка графиков (сдвинута вниз)
            this->tlpStatsGrids->Location = Point(40, 335);
            this->tlpStatsGrids->Size = System::Drawing::Size(1000, 450);
            this->tlpStatsGrids->ColumnCount = 2;
            this->tlpStatsGrids->RowCount = 1;
            this->tlpStatsGrids->ColumnStyles->Add(gcnew ColumnStyle(SizeType::Percent, 60));
            this->tlpStatsGrids->ColumnStyles->Add(gcnew ColumnStyle(SizeType::Percent, 40));
            this->tlpStatsGrids->Anchor = AnchorStyles::Top | AnchorStyles::Left | AnchorStyles::Right;
            this->pnlStatsContent->Controls->Add(tlpStatsGrids);

            this->pnlYearChart->Margin = System::Windows::Forms::Padding(0, 0, 20, 0);
            SetupGridPanel(pnlYearChart, L"ПО ГОДУ РОЖДЕНИЯ");
            SetupGridPanel(pnlSchoolRating, L"РЕЙТИНГ ШКОЛ");
            
            this->tlpStatsGrids->Controls->Add(pnlYearChart, 0, 0);
            this->tlpStatsGrids->Controls->Add(pnlSchoolRating, 1, 0);

            this->flpYearBars->Location = Point(25, 60);
            this->flpYearBars->Size = System::Drawing::Size(530, 320);
            this->flpYearBars->FlowDirection = FlowDirection::TopDown;
            this->flpYearBars->WrapContents = false;
            this->flpYearBars->AutoScroll = true;
            this->flpYearBars->Anchor = AnchorStyles::Top | AnchorStyles::Left | AnchorStyles::Right | AnchorStyles::Bottom;
            this->pnlYearChart->Controls->Add(flpYearBars);

            this->flpSchoolRating->Location = Point(25, 60);
            this->flpSchoolRating->Size = System::Drawing::Size(330, 320);
            this->flpSchoolRating->FlowDirection = FlowDirection::TopDown;
            this->flpSchoolRating->WrapContents = false;
            this->flpSchoolRating->AutoScroll = true;
            this->flpSchoolRating->Anchor = AnchorStyles::Top | AnchorStyles::Left | AnchorStyles::Right | AnchorStyles::Bottom;
            this->pnlSchoolRating->Controls->Add(flpSchoolRating);

            // Легенды
            this->lblYearLegend->Text = L"● лидирующий год   ● остальные годы";
            this->lblYearLegend->Font = gcnew System::Drawing::Font(L"Segoe UI", 8);
            this->lblYearLegend->ForeColor = Color::FromArgb(160, 174, 192);
            this->lblYearLegend->AutoSize = true;
            this->lblYearLegend->Location = Point(25, 395);
            this->lblYearLegend->Anchor = AnchorStyles::Bottom | AnchorStyles::Left;
            this->pnlYearChart->Controls->Add(lblYearLegend);

            this->lblSchoolLegend->Text = L"● ≥ 4,5   ● 4,0–4,4";
            this->lblSchoolLegend->Font = gcnew System::Drawing::Font(L"Segoe UI", 8);
            this->lblSchoolLegend->ForeColor = Color::FromArgb(160, 174, 192);
            this->lblSchoolLegend->AutoSize = true;
            this->lblSchoolLegend->Location = Point(25, 395);
            this->lblSchoolLegend->Anchor = AnchorStyles::Bottom | AnchorStyles::Left;
            this->pnlSchoolRating->Controls->Add(lblSchoolLegend);

            // Остальные табы
            SetupGrid(dgvMain); 
            dgvMain->Dock = DockStyle::Fill;
            
            this->pnlTopActions->Dock = DockStyle::Top;
            this->pnlTopActions->Height = 60;
            this->pnlTopActions->BackColor = Color::White;
            
            this->flpMainActions->Dock = DockStyle::Fill;
            this->flpMainActions->Padding = System::Windows::Forms::Padding(10);
            this->pnlTopActions->Controls->Add(flpMainActions);

            SetupActionBtn(this->btnAdd, L"Добавить", 0, Color::FromArgb(72, 187, 120), flpMainActions);
            SetupActionBtn(this->btnEdit, L"Изменить", 0, Color::FromArgb(66, 153, 225), flpMainActions);
            SetupActionBtn(this->btnDelete, L"Удалить", 0, Color::FromArgb(245, 101, 101), flpMainActions);
            SetupActionBtn(this->btnSearch, L"Поиск", 0, Color::FromArgb(160, 174, 192), flpMainActions);
            SetupActionBtn(this->btnResetSearch, L"Сброс", 0, Color::FromArgb(160, 174, 192), flpMainActions);
            SetupActionBtn(this->btnImport, L"Импорт Excel", 0, Color::FromArgb(113, 128, 150), flpMainActions);

            this->btnAdd->Click += gcnew System::EventHandler(this, &MainForm::btnAdd_Click);
            this->btnEdit->Click += gcnew System::EventHandler(this, &MainForm::btnEdit_Click);
            this->btnDelete->Click += gcnew System::EventHandler(this, &MainForm::btnDelete_Click);
            this->btnSearch->Click += gcnew System::EventHandler(this, &MainForm::btnSearch_Click);
            this->btnResetSearch->Click += gcnew System::EventHandler(this, &MainForm::btnResetSearch_Click);
            this->btnImport->Click += gcnew System::EventHandler(this, &MainForm::btnImport_Click);

            this->tabPageMain->Controls->Add(dgvMain);
            this->tabPageMain->Controls->Add(pnlTopActions);

            SetupGrid(dgvTrash); 
            dgvTrash->Dock = DockStyle::Fill;
            
            this->pnlTrashActions->Dock = DockStyle::Top;
            this->pnlTrashActions->Height = 60;
            this->pnlTrashActions->BackColor = Color::White;
            
            SetupActionBtn(this->btnRestore, L"Восстановить", 20, Color::FromArgb(72, 187, 120), pnlTrashActions);
            SetupActionBtn(this->btnRestoreAll, L"Восст. всё", 150, Color::FromArgb(66, 153, 225), pnlTrashActions);
            SetupActionBtn(this->btnClearTrash, L"Очистить", 280, Color::FromArgb(245, 101, 101), pnlTrashActions);

            this->btnRestore->Click += gcnew System::EventHandler(this, &MainForm::btnRestore_Click);
            this->btnRestoreAll->Click += gcnew System::EventHandler(this, &MainForm::btnRestoreAll_Click);
            this->btnClearTrash->Click += gcnew System::EventHandler(this, &MainForm::btnClearTrash_Click);

            this->tabPageTrash->Controls->Add(dgvTrash);
            this->tabPageTrash->Controls->Add(pnlTrashActions);

            this->tabControl1->TabPages->Add(tabPageMain);
            this->tabControl1->TabPages->Add(tabPageTrash);
            this->tabControl1->TabPages->Add(tabPageStats);

            // Status Strip
            this->statusStrip1->Items->Add(this->statusLabel);
            this->statusLabel->Text = L"Готово";
            this->Controls->Add(this->statusStrip1);

            // Overlay
            this->pnlLoadingOverlay->BackColor = Color::FromArgb(200, Color::White);
            this->pnlLoadingOverlay->Dock = DockStyle::Fill;
            this->pnlLoadingOverlay->Visible = false;
            Label^ lLoad = gcnew Label();
            lLoad->Text = L"Подготовка отчета...";
            lLoad->Font = gcnew System::Drawing::Font(L"Segoe UI Semibold", 12);
            lLoad->ForeColor = Color::FromArgb(66, 153, 225);
            lLoad->AutoSize = true;
            lLoad->Location = Point(450, 300);
            this->pnlLoadingOverlay->Controls->Add(lLoad);
            this->tabPageStats->Controls->Add(pnlLoadingOverlay);

            this->ClientSize = System::Drawing::Size(1280, 800);
            this->MinimumSize = System::Drawing::Size(1024, 768);
            this->MaximizeBox = true;
            this->Controls->Add(this->tabControl1);
            this->Controls->Add(this->pnlSideBar);
            this->Name = L"MainForm";
            this->Text = L"Monitoring DBS";
            this->Resize += gcnew System::EventHandler(this, &MainForm::MainForm_Resize);
            this->ResumeLayout(false);
            this->PerformLayout();
        }

        System::Void MainForm_Resize(Object^ sender, EventArgs^ e) {
            if (tabControl1->SelectedTab == tabPageStats) {
                // Подгоняем ширину элементов статистики при изменении размера окна
                int barWidth = flpYearBars->Width - 40;
                for each (Control ^ ctrl in flpYearBars->Controls) {
                    ctrl->Width = barWidth;
                    for each (Control ^ sub in ctrl->Controls) {
                        if (sub->GetType() == Panel::typeid && sub->BackColor == Color::FromArgb(237, 242, 247)) {
                            sub->Width = barWidth - 140; // track
                        }
                        if (sub->GetType() == Label::typeid && sub->Location.X > 200) {
                            sub->Left = barWidth - 70; // val labels
                        }
                    }
                }
                int ratingWidth = flpSchoolRating->Width - 20;
                for each (Control ^ ctrl in flpSchoolRating->Controls) {
                    ctrl->Width = ratingWidth;
                }
            }
        }

        void SetupStatsGrid(DataGridView^ dgv) {
            dgv->AllowUserToAddRows = false;
            dgv->RowHeadersVisible = false;
            dgv->AutoSizeColumnsMode = DataGridViewAutoSizeColumnsMode::Fill;
            dgv->BackgroundColor = Color::White;
            dgv->BorderStyle = BorderStyle::FixedSingle;
            dgv->ReadOnly = true;
            dgv->SelectionMode = DataGridViewSelectionMode::FullRowSelect;
            dgv->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9));
            dgv->EnableHeadersVisualStyles = false;
            dgv->ColumnHeadersDefaultCellStyle->BackColor = Color::FromArgb(240, 240, 240);
            dgv->ColumnHeadersDefaultCellStyle->Font = gcnew System::Drawing::Font(L"Segoe UI", 9, FontStyle::Bold);
            dgv->ColumnHeadersHeight = 35;
        }

        void SetupGrid(DataGridView^ dgv) {
            dgv->AllowUserToAddRows = false;
            dgv->RowHeadersVisible = false;
            dgv->AutoSizeColumnsMode = DataGridViewAutoSizeColumnsMode::Fill;
            dgv->BackgroundColor = Color::White;
            dgv->BorderStyle = BorderStyle::None;
            dgv->SelectionMode = DataGridViewSelectionMode::FullRowSelect;
            dgv->MultiSelect = false;
            dgv->ReadOnly = true;
            dgv->EnableHeadersVisualStyles = false;
            dgv->ColumnHeadersDefaultCellStyle->BackColor = Color::FromArgb(247, 250, 252);
            dgv->ColumnHeadersDefaultCellStyle->ForeColor = Color::FromArgb(113, 128, 150);
            dgv->ColumnHeadersDefaultCellStyle->Font = gcnew System::Drawing::Font(L"Segoe UI Bold", 8);
            dgv->ColumnHeadersHeight = 45;
            dgv->RowTemplate->Height = 40;
            dgv->GridColor = Color::FromArgb(237, 242, 247);
            
            dgv->ColumnCount = 6;
            dgv->Columns[0]->Name = L"№";
            dgv->Columns[0]->Width = 50;
            dgv->Columns[0]->FillWeight = 10;

            dgv->Columns[1]->Name = L"ФИО";
            dgv->Columns[1]->FillWeight = 40;
            dgv->Columns[2]->Name = L"Год";
            dgv->Columns[2]->FillWeight = 15;
            dgv->Columns[3]->Name = L"Школа";
            dgv->Columns[3]->FillWeight = 20;
            dgv->Columns[4]->Name = L"Ср. балл";
            dgv->Columns[4]->FillWeight = 15;
            dgv->Columns[5]->Name = L"ID";
            dgv->Columns[5]->Visible = false;

            dgv->Sorted += gcnew System::EventHandler(this, &MainForm::dgv_Sorted);
        }

        void RefreshAllGrids() {
            RefreshGrid(dgvMain, controller->getActive());
            RefreshGrid(dgvTrash, controller->getDeleted());
            if (tabControl1->SelectedTab == tabPageStats) {
                RefreshStatisticsPage();
            }
        }

        void RefreshGrid(DataGridView^ dgv, const std::vector<Abitura>& records) {
            dgv->Rows->Clear();
            int num = 1;
            for (const auto& rec : records) {
                dgv->Rows->Add(
                    num++,
                    gcnew String(rec.getFullName().c_str()),
                    rec.getBirthYear(),
                    gcnew String(rec.getSchool().c_str()),
                    rec.getAvgGrade().ToString("F2"),
                    rec.getId()
                );
            }
            if (dgv == dgvMain)
                lblStatsSubTitle->Text = String::Format(L"Активных записей: {0} • данные актуальны", records.size());
        }

        /** @brief Пересчет порядковых номеров после сортировки пользователем. */
        System::Void dgv_Sorted(Object^ sender, EventArgs^ e) {
            DataGridView^ dgv = safe_cast<DataGridView^>(sender);
            for (int i = 0; i < dgv->Rows->Count; i++) {
                dgv->Rows[i]->Cells[0]->Value = i + 1;
            }
        }

        System::Void btnAdd_Click(Object^ sender, EventArgs^ e) {
            AddEditForm^ form = gcnew AddEditForm();
            if (form->ShowDialog() == System::Windows::Forms::DialogResult::OK) {
                Abitura abi = form->GetData();
                if (controller->isDuplicate(abi)) {
                    if (MessageBox::Show(L"Такая запись уже существует. Всё равно добавить?", 
                        L"Дубликат", MessageBoxButtons::YesNo, MessageBoxIcon::Question) == System::Windows::Forms::DialogResult::No) {
                        return;
                    }
                }
                
                if (!controller->addRecord(abi)) {
                    MessageBox::Show(gcnew String(controller->getLastError().c_str()), L"Ошибка", MessageBoxButtons::OK, MessageBoxIcon::Error);
                }
                RefreshAllGrids();
            }
        }

        System::Void btnEdit_Click(Object^ sender, EventArgs^ e) {
            if (dgvMain->CurrentRow == nullptr) return;
            int id = (int)dgvMain->CurrentRow->Cells[L"ID"]->Value;
            
            // Находим запись по ID через обычный цикл (лямбды запрещены в ref class)
            std::vector<Abitura> active = controller->getActive();
            const Abitura* found = nullptr;
            for (size_t i = 0; i < active.size(); ++i) {
                if (active[i].getId() == id) {
                    found = &active[i];
                    break;
                }
            }

            if (found == nullptr) return;

            AddEditForm^ form = gcnew AddEditForm();
            form->SetData(*found);
            if (form->ShowDialog() == System::Windows::Forms::DialogResult::OK) {
                if (!controller->editRecord(id, form->GetData())) {
                    MessageBox::Show(gcnew String(controller->getLastError().c_str()), L"Ошибка", MessageBoxButtons::OK, MessageBoxIcon::Error);
                }
                RefreshAllGrids();
            }
        }

        System::Void btnDelete_Click(Object^ sender, EventArgs^ e) {
            if (dgvMain->CurrentRow == nullptr) return;
            int id = (int)dgvMain->CurrentRow->Cells[L"ID"]->Value;
            if (MessageBox::Show(L"Переместить запись в корзину?", L"Удаление", MessageBoxButtons::YesNo) == System::Windows::Forms::DialogResult::Yes) {
                controller->deleteRecord(id);
                RefreshAllGrids();
            }
        }

        System::Void btnRestore_Click(Object^ sender, EventArgs^ e) {
            if (dgvTrash->CurrentRow == nullptr) return;
            int id = (int)dgvTrash->CurrentRow->Cells[L"ID"]->Value;
            
            // Проверка дубликатов при восстановлении через обычный цикл
            std::vector<Abitura> deleted = controller->getDeleted();
            const Abitura* found = nullptr;
            for (size_t i = 0; i < deleted.size(); ++i) {
                if (deleted[i].getId() == id) {
                    found = &deleted[i];
                    break;
                }
            }

            if (found != nullptr) {
                if (controller->isDuplicate(*found)) {
                    if (MessageBox::Show(L"Восстановление создаст дубликат в основной таблице. Продолжить?", 
                        L"Предупреждение", MessageBoxButtons::YesNo, MessageBoxIcon::Warning) == System::Windows::Forms::DialogResult::No) {
                        return;
                    }
                }
            }

            controller->restoreRecord(id);
            RefreshAllGrids();
        }

        System::Void btnRestoreAll_Click(Object^ sender, EventArgs^ e) {
            std::vector<Abitura> deleted = controller->getDeleted();
            if (deleted.empty()) return;

            int restoredCount = 0;
            int duplicateCount = 0;

            for (const auto& abi : deleted) {
                if (controller->isDuplicate(abi)) {
                    duplicateCount++;
                    continue; // Пропускаем дубликаты при массовом восстановлении для безопасности
                }
                if (controller->restoreRecord(abi.getId())) {
                    restoredCount++;
                }
            }

            RefreshAllGrids();
            
            String^ msg = gcnew String(L"Восстановление завершено.\nУспешно восстановлено: ") + restoredCount;
            if (duplicateCount > 0) {
                msg += gcnew String(L"\nПропущено дубликатов: ") + duplicateCount + L"\n(Их можно восстановить по одному вручную)";
            }
            MessageBox::Show(msg, L"Результат", MessageBoxButtons::OK, MessageBoxIcon::Information);
        }

        System::Void btnClearTrash_Click(Object^ sender, EventArgs^ e) {
            if (MessageBox::Show(L"Вы уверены, что хотите физически удалить все записи из корзины? Это действие необратимо.", 
                L"Очистка корзины", MessageBoxButtons::YesNo, MessageBoxIcon::Warning) == System::Windows::Forms::DialogResult::Yes) {
                controller->clearTrash();
                RefreshAllGrids();
            }
        }

        System::Void btnSearch_Click(Object^ sender, EventArgs^ e) {
            SearchForm^ form = gcnew SearchForm();
            if (form->ShowDialog() == System::Windows::Forms::DialogResult::OK) {
                std::string field = msclr::interop::marshal_as<std::string>(form->GetField());
                std::string value = msclr::interop::marshal_as<std::string>(form->GetValue());
                RefreshGrid(dgvMain, controller->search(field, value));
            }
        }

        System::Void btnResetSearch_Click(Object^ sender, EventArgs^ e) {
            RefreshAllGrids();
        }

        System::Void btnDatabase_Click(Object^ sender, EventArgs^ e) {
            UpdateSidebarButtons(btnDatabase);
            tabControl1->SelectedTab = tabPageMain;
            RefreshAllGrids();
        }

        System::Void btnTrash_Click(Object^ sender, EventArgs^ e) {
            UpdateSidebarButtons(btnTrash);
            tabControl1->SelectedTab = tabPageTrash;
            RefreshAllGrids();
        }

        System::Void btnStats_Click(Object^ sender, EventArgs^ e) {
            UpdateSidebarButtons(btnStats);
            tabControl1->SelectedTab = tabPageStats;
            RefreshStatisticsPage();
        }

        System::Void OnStatsFilterChanged(Object^ sender, EventArgs^ e) {
            RefreshStatisticsPage();
        }

        System::Void OnRankCirclePaint(Object^ sender, PaintEventArgs^ e) {
            Panel^ p = safe_cast<Panel^>(sender);
            bool isTop3 = (bool)p->Tag;
            e->Graphics->SmoothingMode = System::Drawing::Drawing2D::SmoothingMode::AntiAlias;
            Color circleColor = isTop3 ? Color::FromArgb(255, 243, 230) : Color::FromArgb(242, 245, 249);
            e->Graphics->FillEllipse(gcnew SolidBrush(circleColor), 0, 0, p->Width - 1, p->Height - 1);
        }

        void RefreshStatisticsPage() {
            if (bwStats->IsBusy) return;
            
            pnlLoadingOverlay->Visible = true;
            pnlLoadingOverlay->BringToFront();
            
            array<Object^>^ args = gcnew array<Object^>(2);
            args[0] = (int)nudStatsYearFrom->Value;
            args[1] = (int)nudStatsYearTo->Value;
            
            bwStats->RunWorkerAsync(args);
        }

        void UpdateStatisticsUI(StatisticsReport report) {
            this->pnlStatsContent->SuspendLayout();
            
            lblStatsSubTitle->Text = String::Format(L"Активных записей: {0} • данные актуальны", report.totalCount);

            pnlCardTotal->Controls[L"lblValue"]->Text = report.totalCount.ToString();
            pnlCardAvg->Controls[L"lblValue"]->Text = report.averageGrade.ToString("F2");
            pnlCardAvg->Controls[L"lblFooter"]->Text = String::Format(L"мин {0:F1} • макс {1:F1}", report.minGrade, report.maxGrade);
            
            int totalHigh = 0;
            for (std::map<std::string, int>::iterator it = report.schoolHighCount.begin(); it != report.schoolHighCount.end(); ++it) {
                totalHigh += it->second;
            }
            pnlCardHigh->Controls[L"lblValue"]->Text = totalHigh.ToString();
            double highPercent = report.totalCount > 0 ? (double)totalHigh / report.totalCount * 100 : 0;
            pnlCardHigh->Controls[L"lblFooter"]->Text = String::Format(L"≈ {0:F0}% от базы", highPercent);
            
            pnlCardSchools->Controls[L"lblValue"]->Text = report.schoolAverageGrade.size().ToString();
            String^ leader = L"нет";
            if (!report.topSchoolsByHighCount.empty()) {
                leader = L"лидер шк. №" + gcnew String(report.topSchoolsByHighCount[0].c_str());
            }
            pnlCardSchools->Controls[L"lblFooter"]->Text = leader;

            // Распределение по годам
            flpYearBars->Controls->Clear();
            int maxCountInYear = 0;
            int peakYear = -1;
            for (std::map<int, int>::iterator it = report.yearDistribution.begin(); it != report.yearDistribution.end(); ++it) {
                if (it->second > maxCountInYear) { maxCountInYear = it->second; peakYear = it->first; }
            }

            for (std::map<int, int>::iterator it = report.yearDistribution.begin(); it != report.yearDistribution.end(); ++it) {
                Panel^ row = gcnew Panel();
                row->Size = System::Drawing::Size(flpYearBars->Width - 40, 40);
                row->Margin = System::Windows::Forms::Padding(0, 0, 0, 10);

                Label^ lblYear = gcnew Label();
                lblYear->Text = it->first.ToString();
                lblYear->Size = System::Drawing::Size(50, 40);
                lblYear->TextAlign = ContentAlignment::MiddleLeft;
                lblYear->ForeColor = Color::FromArgb(74, 85, 104);
                row->Controls->Add(lblYear);

                Panel^ track = gcnew Panel();
                track->Height = 24;
                track->Width = row->Width - 140;
                track->Location = Point(60, 8);
                track->BackColor = Color::FromArgb(237, 242, 247);
                // Скругление через Region
                System::Drawing::Drawing2D::GraphicsPath^ path = gcnew System::Drawing::Drawing2D::GraphicsPath();
                path->AddArc(0, 0, 10, 24, 90, 180);
                path->AddArc(track->Width - 10, 0, 10, 24, 270, 180);
                track->Region = gcnew System::Drawing::Region(path);
                row->Controls->Add(track);

                Panel^ bar = gcnew Panel();
                int barWidth = maxCountInYear > 0 ? (int)((double)it->second / maxCountInYear * track->Width) : 0;
                bar->Size = System::Drawing::Size(barWidth, 24);
                bar->BackColor = (it->first == peakYear) ? Color::FromArgb(72, 187, 120) : Color::FromArgb(66, 153, 225);
                
                Label^ lblInner = gcnew Label();
                lblInner->Text = it->second.ToString();
                lblInner->ForeColor = Color::White;
                lblInner->Font = gcnew System::Drawing::Font(L"Segoe UI Bold", 8);
                lblInner->TextAlign = ContentAlignment::MiddleLeft;
                lblInner->Padding = System::Windows::Forms::Padding(10, 0, 0, 0);
                lblInner->Dock = DockStyle::Fill;
                bar->Controls->Add(lblInner);
                track->Controls->Add(bar);

                Label^ lblVal = gcnew Label();
                lblVal->Text = it->second.ToString();
                lblVal->Location = Point(row->Width - 70, 0);
                lblVal->Size = System::Drawing::Size(30, 40);
                lblVal->TextAlign = ContentAlignment::MiddleLeft;
                lblVal->Font = gcnew System::Drawing::Font(L"Segoe UI Bold", 9);
                row->Controls->Add(lblVal);

                if (it->first == peakYear) {
                    Label^ lblPeak = gcnew Label();
                    lblPeak->Text = L"пик";
                    lblPeak->ForeColor = Color::FromArgb(66, 153, 225);
                    lblPeak->Font = gcnew System::Drawing::Font(L"Segoe UI Bold", 7);
                    lblPeak->Location = Point(row->Width - 70, 22);
                    row->Controls->Add(lblPeak);
                }

                flpYearBars->Controls->Add(row);
            }

            // Рейтинг школ
            flpSchoolRating->Controls->Clear();
            std::vector<std::pair<std::string, double>> schoolList;
            for (std::map<std::string, double>::iterator it = report.schoolAverageGrade.begin(); it != report.schoolAverageGrade.end(); ++it) {
                schoolList.push_back(std::make_pair(it->first, it->second));
            }
            std::sort(schoolList.begin(), schoolList.end(), CompareSchoolsByAvg);

            Panel^ header = gcnew Panel();
            header->Size = System::Drawing::Size(flpSchoolRating->Width - 20, 30);
            AddHeaderLabel(header, L"ШК.", 70, 50);
            AddHeaderLabel(header, L"ЧЕЛ.", 160, 50);
            AddHeaderLabel(header, L"БАЛЛ", 250, 60);
            flpSchoolRating->Controls->Add(header);

            for (size_t i = 0; i < schoolList.size(); ++i) {
                Panel^ row = gcnew Panel();
                row->Size = System::Drawing::Size(flpSchoolRating->Width - 20, 45);
                row->Margin = System::Windows::Forms::Padding(0, 0, 0, 5);

                Panel^ pnlRank = gcnew Panel();
                pnlRank->Size = System::Drawing::Size(28, 28);
                pnlRank->Location = Point(10, 8);
                pnlRank->Tag = (i < 3);
                pnlRank->Paint += gcnew PaintEventHandler(this, &MainForm::OnRankCirclePaint);
                
                Label^ lblRank = gcnew Label();
                lblRank->Text = (i + 1).ToString();
                lblRank->Dock = DockStyle::Fill;
                lblRank->TextAlign = ContentAlignment::MiddleCenter;
                lblRank->Font = gcnew System::Drawing::Font(L"Segoe UI Bold", 9);
                lblRank->ForeColor = (i < 3) ? Color::FromArgb(237, 137, 54) : Color::FromArgb(74, 85, 104);
                lblRank->BackColor = Color::Transparent;
                pnlRank->Controls->Add(lblRank);
                row->Controls->Add(pnlRank);

                Label^ lblSchool = gcnew Label();
                lblSchool->Text = gcnew String(schoolList[i].first.c_str());
                lblSchool->Location = Point(70, 0); lblSchool->Size = System::Drawing::Size(50, 45);
                lblSchool->TextAlign = ContentAlignment::MiddleCenter;
                lblSchool->Font = gcnew System::Drawing::Font(L"Segoe UI Bold", 10);
                row->Controls->Add(lblSchool);

                Label^ lblCount = gcnew Label();
                lblCount->Text = report.schoolTotalCount[schoolList[i].first].ToString();
                lblCount->Location = Point(160, 0); lblCount->Size = System::Drawing::Size(50, 45);
                lblCount->TextAlign = ContentAlignment::MiddleCenter;
                row->Controls->Add(lblCount);

                Label^ lblScore = gcnew Label();
                double score = schoolList[i].second;
                lblScore->Text = score.ToString("F2");
                lblScore->Size = System::Drawing::Size(55, 26);
                lblScore->Location = Point(255, 10);
                lblScore->TextAlign = ContentAlignment::MiddleCenter;
                lblScore->Font = gcnew System::Drawing::Font(L"Segoe UI Bold", 9);
                
                // Закругление плашки балла
                System::Drawing::Drawing2D::GraphicsPath^ path = gcnew System::Drawing::Drawing2D::GraphicsPath();
                path->AddEllipse(0, 0, 55, 26); // Упрощенно
                lblScore->Region = gcnew System::Drawing::Region(path);

                if (score >= 4.5) { lblScore->BackColor = Color::FromArgb(240, 255, 244); lblScore->ForeColor = Color::FromArgb(56, 161, 105); }
                else if (score >= 4.0) { lblScore->BackColor = Color::FromArgb(255, 255, 240); lblScore->ForeColor = Color::FromArgb(214, 158, 46); }
                else { lblScore->BackColor = Color::FromArgb(247, 250, 252); lblScore->ForeColor = Color::FromArgb(113, 128, 150); }
                row->Controls->Add(lblScore);

                flpSchoolRating->Controls->Add(row);
            }
            
            this->pnlStatsContent->ResumeLayout();
        }

        System::Void btnExportStats_Click(Object^ sender, EventArgs^ e) {
            SaveFileDialog^ sfd = gcnew SaveFileDialog();
            sfd->Filter = L"CSV Files (*.csv)|*.csv";
            sfd->FileName = L"monitoring_report.csv";
            if (sfd->ShowDialog() == System::Windows::Forms::DialogResult::OK) {
                try {
                    StatisticsReport report = StatisticsCalculator::calculate(controller->getActive());
                    std::string path = msclr::interop::marshal_as<std::string>(sfd->FileName);
                    std::ofstream file(path);
                    
                    if (!file.is_open()) throw std::runtime_error("Cannot open file");

                    file << (char)0xEF << (char)0xBB << (char)0xBF; // UTF-8 BOM

                    file << "Статистический отчет\n";
                    file << "Всего абитуриентов;" << report.totalCount << "\n";
                    file << "Средний балл;" << report.averageGrade << "\n\n";

                    file << "Распределение по годам\nГод;Количество\n";
                    for (std::map<int, int>::iterator it = report.yearDistribution.begin(); it != report.yearDistribution.end(); ++it) {
                        file << it->first << ";" << it->second << "\n";
                    }

                    file << "\nСтатистика по школам\nШкола;Средний балл;Кол-во отличников (> 4.0)\n";
                    for (std::map<std::string, double>::iterator it = report.schoolAverageGrade.begin(); it != report.schoolAverageGrade.end(); ++it) {
                        int highCount = 0;
                        if (report.schoolHighCount.count(it->first)) highCount = report.schoolHighCount.at(it->first);
                        file << it->first << ";" << it->second << ";" << highCount << "\n";
                    }

                    file.close();
                    MessageBox::Show(L"Отчет успешно сохранен!", L"Экспорт", MessageBoxButtons::OK, MessageBoxIcon::Information);
                }
                catch (const std::exception& ex) {
                    MessageBox::Show(L"Ошибка при сохранении: " + gcnew String(ex.what()), L"Ошибка", MessageBoxButtons::OK, MessageBoxIcon::Error);
                }
            }
        }

        System::Void btnLogout_Click(Object^ sender, EventArgs^ e) {
            Application::Exit();
        }

        System::Void tabControl1_SelectedIndexChanged(Object^ sender, EventArgs^ e) {
            if (tabControl1->SelectedTab == tabPageStats) {
                RefreshStatisticsPage();
            } else {
                RefreshAllGrids();
            }
        }

        System::Void btnImport_Click(Object^ sender, EventArgs^ e) {
            OpenFileDialog^ ofd = gcnew OpenFileDialog();
            ofd->Filter = L"Excel Files (*.xlsx)|*.xlsx";
            if (ofd->ShowDialog() == System::Windows::Forms::DialogResult::OK) {
                std::string path = msclr::interop::marshal_as<std::string>(ofd->FileName);
                IImporter* importer = new ExcelImporter();
                try {
                    this->Cursor = Cursors::WaitCursor;
                    std::vector<Abitura> imported = importer->import(path);
                    
                    int success = 0;
                    int duplicates = 0;
                    for (const auto& abi : imported) {
                        if (controller->isDuplicate(abi)) {
                            duplicates++;
                            continue;
                        }
                        if (controller->addRecord(abi)) success++;
                    }

                    RefreshAllGrids();
                    this->Cursor = Cursors::Default;

                    String^ msg = String::Format(L"Импорт завершён.\nДобавлено: {0} записей.\nОбнаружено дубликатов: {1} (пропущены).", 
                        success, duplicates);
                    
                    std::vector<std::string> errs = importer->getErrors();
                    if (!errs.empty()) {
                        msg += gcnew String(L"\n\nОшибки данных: ") + errs.size();
                    }

                    MessageBox::Show(msg, L"Результат импорта", MessageBoxButtons::OK, MessageBoxIcon::Information);
                }
                catch (const std::exception& ex) {
                    this->Cursor = Cursors::Default;
                    MessageBox::Show(gcnew String(ex.what()), L"Ошибка импорта", MessageBoxButtons::OK, MessageBoxIcon::Error);
                }
                delete importer;
            }
        }
    };
}
