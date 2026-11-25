#pragma once

#include "Forms/FormHelper.h"
#include "Forms/StudentForm.h"
#include "Forms/CourseForm.h"
#include "Forms/CourseSectionForm.h"
#include "Forms/RegistrationForm.h"
#include "Forms/ScheduleForm.h"
#include "Forms/StatisticsForm.h"

#include "Services/StudentManager.h"
#include "Services/CourseService.h"
#include "Services/CompletedCourseService.h"
#include "Services/RegistrationService.h"

using namespace System;
using namespace System::Windows::Forms;
using namespace System::Drawing;

public
ref class MainForm : public Form
{
private:
    HashTable *students;
    CourseList *courses;
    CourseSectionList *sections;
    CompletedCourseList *completedCourses;

    // Shell Layout
    Panel ^ sidebarPanel;
    Panel ^ brandPanel;
    Label ^ lblBrandLogo;
    Label ^ lblBrandTitle;
    Label ^ lblBrandSub;
    Panel ^ navPanel;

    Button ^ btnNavDashboard;
    Button ^ btnNavStudent;
    Button ^ btnNavCourse;
    Button ^ btnNavSection;
    Button ^ btnNavRegister;
    Button ^ btnNavSchedule;
    Button ^ btnNavStats;

    Panel ^ sidebarBottomPanel;
    Button ^ btnSaveAll;
    Button ^ btnReloadAll;
    Label ^ lblStatusDot;

    Panel ^ topbarPanel;
    Label ^ lblHeaderTitle;
    Label ^ lblHeaderBreadcrumb;
    Label ^ lblSemesterBadge;
    Label ^ lblHeaderStatsBadge;

    Panel ^ panelContent;
    Panel ^ panelDashboardView;

    // Dashboard Metric Labels
    Label ^ lblKpiStudentVal;
    Label ^ lblKpiCourseVal;
    Label ^ lblKpiSectionVal;

    Form ^ activeChildForm;
    Button ^ currentActiveNavBtn;

public:
    MainForm()
    {
        InitData();
        InitializeComponent();
        ShowDashboard();
    }

    ~MainForm()
    {
        this->!MainForm();
    }

protected:
    !MainForm()
    {
        if (activeChildForm != nullptr)
        {
            activeChildForm->Close();
            delete activeChildForm;
            activeChildForm = nullptr;
        }

        if (students != nullptr)
        {
            destroyHashTable(*students);
            delete students;
            students = nullptr;
        }
        if (courses != nullptr)
        {
            clearCourseList(*courses);
            delete courses;
            courses = nullptr;
        }
        if (sections != nullptr)
        {
            clearSectionList(*sections);
            delete sections;
            sections = nullptr;
        }
        if (completedCourses != nullptr)
        {
            clearCompletedCourseList(*completedCourses);
            delete completedCourses;
            completedCourses = nullptr;
        }
    }

private:
    void InitData()
    {
        students = new HashTable();
        initHashTable(*students, 101);

        courses = new CourseList();
        initCourseList(*courses);

        sections = new CourseSectionList();
        initSectionList(*sections);

        completedCourses = new CompletedCourseList();
        initCompletedCourseList(*completedCourses);

        loadStudentsFromFile(*students, "Data/students_large.txt");
        loadCoursesFromFile(*courses, "Data/courses.txt");
        loadSectionsFromFile(*courses, *sections, "Data/classes.txt");
        loadCompletedCoursesFromFile(*completedCourses, "Data/completed_courses.txt");
        loadRegistrationsFromFile(*sections, "Data/registrations.txt");
        loadWaitingQueuesFromFile(*students, *sections, "Data/waiting_queues.txt");
    }

    void InitializeComponent()
    {
        this->Text = L"PORTAL QUAN LY DANG KY HOC PHAN - WEB DASHBOARD";
        this->Size = System::Drawing::Size(1260, 780);
        this->MinimumSize = System::Drawing::Size(1100, 700);
        this->StartPosition = FormStartPosition::CenterScreen;
        this->BackColor = FormUtils::ColorContentBg();
        this->Font = gcnew Drawing::Font(L"Segoe UI", 9.5f);

        activeChildForm = nullptr;
        currentActiveNavBtn = nullptr;

        // ==========================================
        // 1. SIDEBAR PANEL (Left, Dark Theme)
        // ==========================================
        sidebarPanel = gcnew Panel();
        sidebarPanel->Dock = DockStyle::Left;
        sidebarPanel->Width = 250;
        sidebarPanel->BackColor = FormUtils::ColorDarkBg();
        this->Controls->Add(sidebarPanel);

        // 1.1 Brand Header (Top of Sidebar)
        brandPanel = gcnew Panel();
        brandPanel->Dock = DockStyle::Top;
        brandPanel->Height = 85;
        brandPanel->BackColor = FormUtils::ColorDarkBg();
        sidebarPanel->Controls->Add(brandPanel);

        lblBrandLogo = gcnew Label();
        lblBrandLogo->Text = L"[PORTAL]";
        lblBrandLogo->Font = gcnew Drawing::Font(L"Segoe UI", 8.0f, FontStyle::Bold);
        lblBrandLogo->ForeColor = Color::FromArgb(59, 130, 246);
        lblBrandLogo->BackColor = Color::FromArgb(30, 41, 59);
        lblBrandLogo->Location = Point(18, 16);
        lblBrandLogo->Size = Drawing::Size(70, 20);
        lblBrandLogo->TextAlign = ContentAlignment::MiddleCenter;
        brandPanel->Controls->Add(lblBrandLogo);

        lblBrandTitle = gcnew Label();
        lblBrandTitle->Text = L"DANG KY HOC PHAN";
        lblBrandTitle->Font = gcnew Drawing::Font(L"Segoe UI", 11.5f, FontStyle::Bold);
        lblBrandTitle->ForeColor = Color::White;
        lblBrandTitle->Location = Point(16, 38);
        lblBrandTitle->Size = Drawing::Size(220, 24);
        brandPanel->Controls->Add(lblBrandTitle);

        lblBrandSub = gcnew Label();
        lblBrandSub->Text = L"He Thong Tin Chi v2.0 - Web UI";
        lblBrandSub->Font = gcnew Drawing::Font(L"Segoe UI", 8.5f, FontStyle::Regular);
        lblBrandSub->ForeColor = FormUtils::ColorTextLight();
        lblBrandSub->Location = Point(18, 62);
        lblBrandSub->Size = Drawing::Size(220, 18);
        brandPanel->Controls->Add(lblBrandSub);

        // 1.2 Sidebar Bottom Panel (File Actions & Status)
        sidebarBottomPanel = gcnew Panel();
        sidebarBottomPanel->Dock = DockStyle::Bottom;
        sidebarBottomPanel->Height = 135;
        sidebarBottomPanel->BackColor = Color::FromArgb(11, 17, 32);
        sidebarPanel->Controls->Add(sidebarBottomPanel);

        btnSaveAll = gcnew Button();
        btnSaveAll->Text = L"Luu Tat Ca Ra File";
        btnSaveAll->Location = Point(16, 12);
        btnSaveAll->Size = Drawing::Size(218, 34);
        FormUtils::ApplyModernButton(btnSaveAll, Color::FromArgb(30, 41, 59), Color::FromArgb(226, 232, 240));
        btnSaveAll->Click += gcnew EventHandler(this, &MainForm::btnSaveAll_Click);
        sidebarBottomPanel->Controls->Add(btnSaveAll);

        btnReloadAll = gcnew Button();
        btnReloadAll->Text = L"Nap Lai Tu File";
        btnReloadAll->Location = Point(16, 52);
        btnReloadAll->Size = Drawing::Size(218, 34);
        FormUtils::ApplyModernButton(btnReloadAll, Color::FromArgb(30, 41, 59), Color::FromArgb(148, 163, 184));
        btnReloadAll->Click += gcnew EventHandler(this, &MainForm::btnReloadAll_Click);
        sidebarBottomPanel->Controls->Add(btnReloadAll);

        lblStatusDot = gcnew Label();
        lblStatusDot->Text = L"* Du lieu he thong da dong bo";
        lblStatusDot->Font = gcnew Drawing::Font(L"Segoe UI", 8.0f, FontStyle::Regular);
        lblStatusDot->ForeColor = Color::FromArgb(16, 185, 129);
        lblStatusDot->Location = Point(16, 95);
        lblStatusDot->Size = Drawing::Size(218, 20);
        lblStatusDot->TextAlign = ContentAlignment::MiddleCenter;
        sidebarBottomPanel->Controls->Add(lblStatusDot);

        // 1.3 Navigation Menu Buttons
        navPanel = gcnew Panel();
        navPanel->Dock = DockStyle::Fill;
        navPanel->BackColor = FormUtils::ColorDarkBg();
        navPanel->AutoScroll = true;
        sidebarPanel->Controls->Add(navPanel);

        Label ^ lblNavSection = gcnew Label();
        lblNavSection->Text = L"MENU CHINH";
        lblNavSection->Font = gcnew Drawing::Font(L"Segoe UI", 7.5f, FontStyle::Bold);
        lblNavSection->ForeColor = Color::FromArgb(100, 116, 139);
        lblNavSection->Location = Point(18, 10);
        lblNavSection->Size = Drawing::Size(200, 18);
        navPanel->Controls->Add(lblNavSection);

        btnNavDashboard = CreateNavButton(L"  Tong Quan (Dashboard)", 32, gcnew EventHandler(this, &MainForm::btnNavDashboard_Click));
        btnNavStudent = CreateNavButton(L"  Quan Ly Sinh Vien", 78, gcnew EventHandler(this, &MainForm::btnNavStudent_Click));
        btnNavCourse = CreateNavButton(L"  Quan Ly Mon Hoc", 124, gcnew EventHandler(this, &MainForm::btnNavCourse_Click));
        btnNavSection = CreateNavButton(L"  Lop Hoc Phan & Lich", 170, gcnew EventHandler(this, &MainForm::btnNavSection_Click));
        btnNavRegister = CreateNavButton(L"  Dang Ky Hoc Phan", 216, gcnew EventHandler(this, &MainForm::btnNavRegister_Click));
        btnNavSchedule = CreateNavButton(L"  Thoi Khoa Bieu", 262, gcnew EventHandler(this, &MainForm::btnNavSchedule_Click));
        btnNavStats = CreateNavButton(L"  Thong Ke & Hang Doi", 308, gcnew EventHandler(this, &MainForm::btnNavStats_Click));

        navPanel->Controls->Add(btnNavDashboard);
        navPanel->Controls->Add(btnNavStudent);
        navPanel->Controls->Add(btnNavCourse);
        navPanel->Controls->Add(btnNavSection);
        navPanel->Controls->Add(btnNavRegister);
        navPanel->Controls->Add(btnNavSchedule);
        navPanel->Controls->Add(btnNavStats);

        // ==========================================
        // 2. TOPBAR PANEL (White Web Header)
        // ==========================================
        topbarPanel = gcnew Panel();
        topbarPanel->Dock = DockStyle::Top;
        topbarPanel->Height = 65;
        topbarPanel->BackColor = Color::White;
        this->Controls->Add(topbarPanel);

        lblHeaderTitle = gcnew Label();
        lblHeaderTitle->Text = L"BANG TIN TONG QUAN";
        lblHeaderTitle->Font = gcnew Drawing::Font(L"Segoe UI", 13.0f, FontStyle::Bold);
        lblHeaderTitle->ForeColor = FormUtils::ColorTextDark();
        lblHeaderTitle->Location = Point(20, 12);
        lblHeaderTitle->Size = Drawing::Size(450, 24);
        topbarPanel->Controls->Add(lblHeaderTitle);

        lblHeaderBreadcrumb = gcnew Label();
        lblHeaderBreadcrumb->Text = L"Trang chu > Bang tin tong quan";
        lblHeaderBreadcrumb->Font = gcnew Drawing::Font(L"Segoe UI", 8.5f, FontStyle::Regular);
        lblHeaderBreadcrumb->ForeColor = FormUtils::ColorTextMuted();
        lblHeaderBreadcrumb->Location = Point(21, 38);
        lblHeaderBreadcrumb->Size = Drawing::Size(450, 18);
        topbarPanel->Controls->Add(lblHeaderBreadcrumb);

        lblSemesterBadge = gcnew Label();
        lblSemesterBadge->Text = L"Hoc Ky 1 / 2024 - 2025";
        lblSemesterBadge->Font = gcnew Drawing::Font(L"Segoe UI", 8.5f, FontStyle::Bold);
        lblSemesterBadge->ForeColor = Color::FromArgb(29, 78, 216);
        lblSemesterBadge->BackColor = Color::FromArgb(239, 246, 255);
        lblSemesterBadge->Location = Point(670, 18);
        lblSemesterBadge->Size = Drawing::Size(175, 28);
        lblSemesterBadge->TextAlign = ContentAlignment::MiddleCenter;
        lblSemesterBadge->Anchor = AnchorStyles::Top | AnchorStyles::Right;
        topbarPanel->Controls->Add(lblSemesterBadge);

        lblHeaderStatsBadge = gcnew Label();
        lblHeaderStatsBadge->Text = L"0 SV | 0 Mon | 0 Lop";
        lblHeaderStatsBadge->Font = gcnew Drawing::Font(L"Segoe UI", 8.5f, FontStyle::Bold);
        lblHeaderStatsBadge->ForeColor = Color::FromArgb(6, 95, 70);
        lblHeaderStatsBadge->BackColor = Color::FromArgb(236, 253, 245);
        lblHeaderStatsBadge->Location = Point(860, 18);
        lblHeaderStatsBadge->Size = Drawing::Size(180, 28);
        lblHeaderStatsBadge->TextAlign = ContentAlignment::MiddleCenter;
        lblHeaderStatsBadge->Anchor = AnchorStyles::Top | AnchorStyles::Right;
        topbarPanel->Controls->Add(lblHeaderStatsBadge);

        // Divider under topbar
        Panel ^ topbarDivider = gcnew Panel();
        topbarDivider->Dock = DockStyle::Bottom;
        topbarDivider->Height = 1;
        topbarDivider->BackColor = FormUtils::ColorBorder();
        topbarPanel->Controls->Add(topbarDivider);

        // ==========================================
        // 3. MAIN CONTENT CONTAINER
        // ==========================================
        panelContent = gcnew Panel();
        panelContent->Dock = DockStyle::Fill;
        panelContent->BackColor = FormUtils::ColorContentBg();
        panelContent->AutoScroll = true;
        this->Controls->Add(panelContent);

        // Bring sidebar and topbar on top of Z-order
        topbarPanel->BringToFront();
        sidebarPanel->BringToFront();
        panelContent->BringToFront();

        // 3.1 Build the Modern Dashboard Home View
        BuildDashboardView();
    }

    Button ^ CreateNavButton(String ^ text, int y, EventHandler ^ handler)
    {
        Button ^ btn = gcnew Button();
        btn->Text = text;
        btn->Location = Point(10, y);
        btn->Size = Drawing::Size(230, 42);
        btn->FlatStyle = FlatStyle::Flat;
        btn->FlatAppearance->BorderSize = 0;
        btn->BackColor = FormUtils::ColorDarkBg();
        btn->ForeColor = Color::FromArgb(203, 213, 225);
        btn->Font = gcnew Drawing::Font(L"Segoe UI", 9.5f, FontStyle::Regular);
        btn->TextAlign = ContentAlignment::MiddleLeft;
        btn->Padding = System::Windows::Forms::Padding(12, 0, 0, 0);
        btn->Cursor = Cursors::Hand;
        btn->Click += handler;
        return btn;
    }

    void HighlightNavButton(Button ^ activeBtn)
    {
        cli::array<Button ^> ^ allBtns = gcnew cli::array<Button ^>{
            btnNavDashboard, btnNavStudent, btnNavCourse, btnNavSection,
            btnNavRegister, btnNavSchedule, btnNavStats};

        for each (Button ^ b in allBtns)
        {
            if (b != nullptr)
            {
                b->BackColor = FormUtils::ColorDarkBg();
                b->ForeColor = Color::FromArgb(203, 213, 225);
                b->Font = gcnew Drawing::Font(L"Segoe UI", 9.5f, FontStyle::Regular);
            }
        }

        if (activeBtn != nullptr)
        {
            activeBtn->BackColor = FormUtils::ColorNavActive();
            activeBtn->ForeColor = Color::White;
            activeBtn->Font = gcnew Drawing::Font(L"Segoe UI", 9.5f, FontStyle::Bold);
            currentActiveNavBtn = activeBtn;
        }
    }

    // ==========================================
    // BUILD DASHBOARD HOME VIEW (Web SaaS Style)
    // ==========================================
    void BuildDashboardView()
    {
        panelDashboardView = gcnew Panel();
        panelDashboardView->Dock = DockStyle::Fill;
        panelDashboardView->BackColor = FormUtils::ColorContentBg();
        panelDashboardView->AutoScroll = true;
        panelDashboardView->Padding = System::Windows::Forms::Padding(20);

        // 1. Welcome Hero Banner
        Panel ^ heroCard = gcnew Panel();
        heroCard->Location = Point(20, 20);
        heroCard->Size = Drawing::Size(960, 95);
        heroCard->BackColor = Color::FromArgb(30, 41, 59);
        panelDashboardView->Controls->Add(heroCard);

        Label ^ lblHeroBadge = gcnew Label();
        lblHeroBadge->Text = L"HOC KY I  *  NAM HOC 2024-2025";
        lblHeroBadge->Font = gcnew Drawing::Font(L"Segoe UI", 8.0f, FontStyle::Bold);
        lblHeroBadge->ForeColor = Color::FromArgb(59, 130, 246);
        lblHeroBadge->Location = Point(20, 15);
        lblHeroBadge->Size = Drawing::Size(300, 16);
        heroCard->Controls->Add(lblHeroBadge);

        Label ^ lblHeroTitle = gcnew Label();
        lblHeroTitle->Text = L"CHAO MUNG DEN VOI HE THONG DANG KY HOC PHAN";
        lblHeroTitle->Font = gcnew Drawing::Font(L"Segoe UI", 14.0f, FontStyle::Bold);
        lblHeroTitle->ForeColor = Color::White;
        lblHeroTitle->Location = Point(18, 35);
        lblHeroTitle->Size = Drawing::Size(600, 28);
        heroCard->Controls->Add(lblHeroTitle);

        Label ^ lblHeroDesc = gcnew Label();
        lblHeroDesc->Text = L"Ung dung quan ly hoc vu hien dai, ap dung CTDL Hash Table, Linked List va Priority Queue.";
        lblHeroDesc->Font = gcnew Drawing::Font(L"Segoe UI", 9.0f, FontStyle::Regular);
        lblHeroDesc->ForeColor = Color::FromArgb(148, 163, 184);
        lblHeroDesc->Location = Point(20, 65);
        lblHeroDesc->Size = Drawing::Size(650, 20);
        heroCard->Controls->Add(lblHeroDesc);

        // 2. Metric KPI Cards (Row of 4 Cards)
        Panel ^ card1 = CreateKpiCard(20, 130, 225, L"TONG SINH VIEN", L"0 SV", L"Hash Table O(1)", Color::FromArgb(37, 99, 235));
        Panel ^ card2 = CreateKpiCard(265, 130, 225, L"MON HOC DAO TAO", L"0 Mon", L"CourseList Singly-Linked", Color::FromArgb(16, 185, 129));
        Panel ^ card3 = CreateKpiCard(510, 130, 225, L"LOP HOC PHAN MO", L"0 Lop", L"SectionList & Xep lich", Color::FromArgb(245, 158, 11));
        Panel ^ card4 = CreateKpiCard(755, 130, 225, L"HANG DOI UU TIEN", L"Multi-Queue", L"Nam 4 > Nam 1-3", Color::FromArgb(124, 58, 237));

        lblKpiStudentVal = (Label ^) card1->Tag;
        lblKpiCourseVal = (Label ^) card2->Tag;
        lblKpiSectionVal = (Label ^) card3->Tag;

        panelDashboardView->Controls->Add(card1);
        panelDashboardView->Controls->Add(card2);
        panelDashboardView->Controls->Add(card3);
        panelDashboardView->Controls->Add(card4);

        // 3. Quick Action Shortcut Grid (4 Cards)
        Label ^ lblQuickTitle = gcnew Label();
        lblQuickTitle->Text = L"TRUY CAP NHANH CAC PHAN HE";
        lblQuickTitle->Font = gcnew Drawing::Font(L"Segoe UI", 11.0f, FontStyle::Bold);
        lblQuickTitle->ForeColor = FormUtils::ColorTextDark();
        lblQuickTitle->Location = Point(20, 260);
        lblQuickTitle->Size = Drawing::Size(400, 22);
        panelDashboardView->Controls->Add(lblQuickTitle);

        Panel ^ qa1 = CreateQuickActionCard(20, 290, 225, L"Dang Ky Hoc Phan", L"Thuc hien DKHP & hang cho uu tien", Color::FromArgb(37, 99, 235), gcnew EventHandler(this, &MainForm::btnNavRegister_Click));
        Panel ^ qa2 = CreateQuickActionCard(265, 290, 225, L"Quan Ly Sinh Vien", L"Them, sua, xoa va tim kiem SV", Color::FromArgb(16, 185, 129), gcnew EventHandler(this, &MainForm::btnNavStudent_Click));
        Panel ^ qa3 = CreateQuickActionCard(510, 290, 225, L"Thoi Khoa Bieu", L"Xem lich hoc ca nhan theo tuan", Color::FromArgb(14, 165, 233), gcnew EventHandler(this, &MainForm::btnNavSchedule_Click));
        Panel ^ qa4 = CreateQuickActionCard(755, 290, 225, L"Thong Ke & Queue", L"Bao cao si so & 2 hang doi cho", Color::FromArgb(225, 29, 72), gcnew EventHandler(this, &MainForm::btnNavStats_Click));

        panelDashboardView->Controls->Add(qa1);
        panelDashboardView->Controls->Add(qa2);
        panelDashboardView->Controls->Add(qa3);
        panelDashboardView->Controls->Add(qa4);

        // 4. Academic Rules Summary Card
        Panel ^ rulesCard = gcnew Panel();
        rulesCard->Location = Point(20, 420);
        rulesCard->Size = Drawing::Size(960, 160);
        rulesCard->BackColor = Color::White;
        panelDashboardView->Controls->Add(rulesCard);

        Label ^ lblRulesTitle = gcnew Label();
        lblRulesTitle->Text = L"QUY TAC RANG BUOC DANG KY HOC PHAN TRONG HE THONG";
        lblRulesTitle->Font = gcnew Drawing::Font(L"Segoe UI", 10.5f, FontStyle::Bold);
        lblRulesTitle->ForeColor = FormUtils::ColorTextDark();
        lblRulesTitle->Location = Point(18, 14);
        lblRulesTitle->Size = Drawing::Size(600, 22);
        rulesCard->Controls->Add(lblRulesTitle);

        Label ^ lblR1 = gcnew Label();
        lblR1->Text = L"- Sinh vien phai ton tai trong Hash Table va Lop hoc phan dang o trang thai MO.";
        lblR1->Location = Point(20, 44);
        lblR1->Size = Drawing::Size(440, 20);
        lblR1->ForeColor = FormUtils::ColorTextMuted();
        rulesCard->Controls->Add(lblR1);

        Label ^ lblR2 = gcnew Label();
        lblR2->Text = L"- Mon tien quyet: Sinh vien bat buoc da tich luy mon tien quyet truoc khi dang ky.";
        lblR2->Location = Point(20, 72);
        lblR2->Size = Drawing::Size(440, 20);
        lblR2->ForeColor = FormUtils::ColorTextMuted();
        rulesCard->Controls->Add(lblR2);

        Label ^ lblR3 = gcnew Label();
        lblR3->Text = L"- Xung dot lich: Tu dong phat hien giao thoa tiet hoc trong cung mot thu trong tuan.";
        lblR3->Location = Point(20, 100);
        lblR3->Size = Drawing::Size(440, 20);
        lblR3->ForeColor = FormUtils::ColorTextMuted();
        rulesCard->Controls->Add(lblR3);

        Label ^ lblR4 = gcnew Label();
        lblR4->Text = L"- Gioi han tin chi: Tong so tin chi dang ky khong duoc vuot qua 25 tin chi/hoc ky.";
        lblR4->Location = Point(490, 44);
        lblR4->Size = Drawing::Size(440, 20);
        lblR4->ForeColor = FormUtils::ColorTextMuted();
        rulesCard->Controls->Add(lblR4);

        Label ^ lblR5 = gcnew Label();
        lblR5->Text = L"- Hang doi uu tien: Lop day si so tu dong dua SV nam 4 vao seniorQueue truoc.";
        lblR5->Location = Point(490, 72);
        lblR5->Size = Drawing::Size(440, 20);
        lblR5->ForeColor = FormUtils::ColorTextMuted();
        rulesCard->Controls->Add(lblR5);

        Label ^ lblR6 = gcnew Label();
        lblR6->Text = L"- Don hang cho tu dong: Khi co SV huy dang ky, he thong tu dong don SV cho vao lop.";
        lblR6->Location = Point(490, 100);
        lblR6->Size = Drawing::Size(440, 20);
        lblR6->ForeColor = FormUtils::ColorTextMuted();
        rulesCard->Controls->Add(lblR6);
    }

    Panel ^ CreateKpiCard(int x, int y, int w, String ^ title, String ^ val, String ^ sub, Color accentCol)
    {
        Panel ^ card = gcnew Panel();
        card->Location = Point(x, y);
        card->Size = Drawing::Size(w, 105);
        card->BackColor = Color::White;

        // Top accent line
        Panel ^ topLine = gcnew Panel();
        topLine->Dock = DockStyle::Top;
        topLine->Height = 4;
        topLine->BackColor = accentCol;
        card->Controls->Add(topLine);

        Label ^ lblT = gcnew Label();
        lblT->Text = title;
        lblT->Font = gcnew Drawing::Font(L"Segoe UI", 7.5f, FontStyle::Bold);
        lblT->ForeColor = FormUtils::ColorTextMuted();
        lblT->Location = Point(14, 14);
        lblT->Size = Drawing::Size(w - 28, 16);
        card->Controls->Add(lblT);

        Label ^ lblV = gcnew Label();
        lblV->Text = val;
        lblV->Font = gcnew Drawing::Font(L"Segoe UI", 16.0f, FontStyle::Bold);
        lblV->ForeColor = FormUtils::ColorTextDark();
        lblV->Location = Point(12, 32);
        lblV->Size = Drawing::Size(w - 24, 32);
        card->Controls->Add(lblV);

        Label ^ lblS = gcnew Label();
        lblS->Text = sub;
        lblS->Font = gcnew Drawing::Font(L"Segoe UI", 8.0f, FontStyle::Regular);
        lblS->ForeColor = FormUtils::ColorTextLight();
        lblS->Location = Point(14, 68);
        lblS->Size = Drawing::Size(w - 28, 20);
        card->Controls->Add(lblS);

        card->Tag = lblV;
        return card;
    }

    Panel ^ CreateQuickActionCard(int x, int y, int w, String ^ title, String ^ desc, Color btnCol, EventHandler ^ handler)
    {
        Panel ^ card = gcnew Panel();
        card->Location = Point(x, y);
        card->Size = Drawing::Size(w, 110);
        card->BackColor = Color::White;
        card->Cursor = Cursors::Hand;
        card->Click += handler;

        Label ^ lblT = gcnew Label();
        lblT->Text = title;
        lblT->Font = gcnew Drawing::Font(L"Segoe UI", 10.5f, FontStyle::Bold);
        lblT->ForeColor = btnCol;
        lblT->Location = Point(14, 14);
        lblT->Size = Drawing::Size(w - 28, 24);
        lblT->Click += handler;
        card->Controls->Add(lblT);

        Label ^ lblD = gcnew Label();
        lblD->Text = desc;
        lblD->Font = gcnew Drawing::Font(L"Segoe UI", 8.5f, FontStyle::Regular);
        lblD->ForeColor = FormUtils::ColorTextMuted();
        lblD->Location = Point(14, 40);
        lblD->Size = Drawing::Size(w - 28, 36);
        lblD->Click += handler;
        card->Controls->Add(lblD);

        Label ^ lblAction = gcnew Label();
        lblAction->Text = L"Mo module ->";
        lblAction->Font = gcnew Drawing::Font(L"Segoe UI", 8.5f, FontStyle::Bold);
        lblAction->ForeColor = btnCol;
        lblAction->Location = Point(14, 80);
        lblAction->Size = Drawing::Size(w - 28, 20);
        lblAction->Click += handler;
        card->Controls->Add(lblAction);

        return card;
    }

    void UpdateDashboardStats()
    {
        int studentCount = 0;
        if (students != nullptr && students->buckets != nullptr)
        {
            for (int i = 0; i < students->capacity; i++)
            {
                StudentNode *p = students->buckets[i];
                while (p != nullptr)
                {
                    studentCount++;
                    p = p->next;
                }
            }
        }
        int courseCount = (courses != nullptr) ? courses->size : 0;
        int sectionCount = (sections != nullptr) ? sections->size : 0;

        if (lblKpiStudentVal != nullptr)
            lblKpiStudentVal->Text = String::Format(L"{0} SV", studentCount);
        if (lblKpiCourseVal != nullptr)
            lblKpiCourseVal->Text = String::Format(L"{0} Mon", courseCount);
        if (lblKpiSectionVal != nullptr)
            lblKpiSectionVal->Text = String::Format(L"{0} Lop", sectionCount);
    }

    void UpdateStatsSummary()
    {
        int studentCount = 0;
        if (students != nullptr && students->buckets != nullptr)
        {
            for (int i = 0; i < students->capacity; i++)
            {
                StudentNode *p = students->buckets[i];
                while (p != nullptr)
                {
                    studentCount++;
                    p = p->next;
                }
            }
        }
        int courseCount = (courses != nullptr) ? courses->size : 0;
        int sectionCount = (sections != nullptr) ? sections->size : 0;

        lblHeaderStatsBadge->Text = String::Format(
            L"{0} SV  |  {1} Mon  |  {2} Lop",
            studentCount, courseCount, sectionCount);
    }

    // ==========================================
    // SPA NAVIGATION DISPATCHERS
    // ==========================================
    void ShowDashboard()
    {
        if (activeChildForm != nullptr)
        {
            activeChildForm->Close();
            delete activeChildForm;
            activeChildForm = nullptr;
        }

        HighlightNavButton(btnNavDashboard);
        lblHeaderTitle->Text = L"BANG TIN TONG QUAN HE THONG";
        lblHeaderBreadcrumb->Text = L"Trang chu > Bang tin tong quan & chi so hoc vu";

        panelContent->Controls->Clear();
        panelContent->Controls->Add(panelDashboardView);
        UpdateDashboardStats();
        UpdateStatsSummary();
    }

    void OpenChildForm(Form ^ childForm, Button ^ activeBtn, String ^ pageTitle, String ^ breadcrumb)
    {
        if (activeChildForm != nullptr)
        {
            activeChildForm->Close();
            delete activeChildForm;
            activeChildForm = nullptr;
        }

        HighlightNavButton(activeBtn);
        lblHeaderTitle->Text = pageTitle;
        lblHeaderBreadcrumb->Text = breadcrumb;

        activeChildForm = childForm;
        childForm->TopLevel = false;
        childForm->FormBorderStyle = System::Windows::Forms::FormBorderStyle::None;
        childForm->Dock = DockStyle::Fill;
        childForm->BackColor = FormUtils::ColorContentBg();

        panelContent->Controls->Clear();
        panelContent->Controls->Add(childForm);
        childForm->BringToFront();
        childForm->Show();

        UpdateStatsSummary();
    }

    void btnNavDashboard_Click(Object ^ sender, EventArgs ^ e)
    {
        ShowDashboard();
    }

    void btnNavStudent_Click(Object ^ sender, EventArgs ^ e)
    {
        StudentForm ^ frm = gcnew StudentForm(students);
        OpenChildForm(frm, btnNavStudent, L"QUAN LY HO SO SINH VIEN", L"Portal > Quan ly sinh vien (Hash Table)");
    }

    void btnNavCourse_Click(Object ^ sender, EventArgs ^ e)
    {
        CourseForm ^ frm = gcnew CourseForm(courses, sections);
        OpenChildForm(frm, btnNavCourse, L"QUAN LY DANH MUC MON HOC", L"Portal > Quan ly mon hoc (CourseList)");
    }

    void btnNavSection_Click(Object ^ sender, EventArgs ^ e)
    {
        CourseSectionForm ^ frm = gcnew CourseSectionForm(courses, sections);
        OpenChildForm(frm, btnNavSection, L"QUAN LY LOP HOC PHAN & LICH HOC", L"Portal > Quan ly lop hoc phan (SectionList & Sort)");
    }

    void btnNavRegister_Click(Object ^ sender, EventArgs ^ e)
    {
        RegistrationForm ^ frm = gcnew RegistrationForm(students, courses, sections, completedCourses);
        OpenChildForm(frm, btnNavRegister, L"DANG KY & HUY DANG KY HOC PHAN", L"Portal > Dang ky hoc phan (Priority Queue & Validation)");
    }

    void btnNavSchedule_Click(Object ^ sender, EventArgs ^ e)
    {
        ScheduleForm ^ frm = gcnew ScheduleForm(students, courses, sections);
        OpenChildForm(frm, btnNavSchedule, L"THOI KHOA BIEU SINH VIEN", L"Portal > Thoi khoa bieu ca nhan theo tuan");
    }

    void btnNavStats_Click(Object ^ sender, EventArgs ^ e)
    {
        StatisticsForm ^ frm = gcnew StatisticsForm(students, sections);
        OpenChildForm(frm, btnNavStats, L"THONG KE SI SO & HANG CHO UU TIEN", L"Portal > Thong ke lop & Chi tiet 2 hang doi Queue");
    }

    void btnSaveAll_Click(Object ^ sender, EventArgs ^ e)
    {
        bool ok1 = saveStudentsToFile(*students, "Data/students.txt");
        bool ok2 = saveCoursesToFile(*courses, "Data/courses.txt");
        bool ok3 = saveSectionsToFile(*sections, "Data/classes.txt");
        bool ok4 = saveCompletedCoursesToFile(*completedCourses, "Data/completed_courses.txt");
        bool ok5 = saveRegistrationsToFile(*sections, "Data/registrations.txt");
        bool ok6 = saveWaitingQueuesToFile(*sections, "Data/waiting_queues.txt");

        if (ok1 && ok2 && ok3 && ok4 && ok5 && ok6)
        {
            MessageBox::Show(L"Da luu thanh cong tat ca du lieu vao thu muc Data/!",
                             L"Thanh Cong", MessageBoxButtons::OK, MessageBoxIcon::Information);
        }
        else
        {
            MessageBox::Show(L"Co loi khi luu mot so file du lieu!",
                             L"Canh Bao", MessageBoxButtons::OK, MessageBoxIcon::Warning);
        }
    }

    void btnReloadAll_Click(Object ^ sender, EventArgs ^ e)
    {
        loadStudentsFromFile(*students, "Data/students.txt");
        loadCoursesFromFile(*courses, "Data/courses.txt");
        loadSectionsFromFile(*courses, *sections, "Data/classes.txt");
        loadCompletedCoursesFromFile(*completedCourses, "Data/completed_courses.txt");
        loadRegistrationsFromFile(*sections, "Data/registrations.txt");
        loadWaitingQueuesFromFile(*students, *sections, "Data/waiting_queues.txt");

        UpdateDashboardStats();
        UpdateStatsSummary();
        MessageBox::Show(L"Da nap lai toan bo du lieu tu thu muc Data/!",
                         L"Thong Bao", MessageBoxButtons::OK, MessageBoxIcon::Information);
    }
};
