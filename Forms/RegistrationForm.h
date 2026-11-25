#pragma once

#include "FormHelper.h"
#include "../Services/RegistrationService.h"

using namespace System;
using namespace System::Windows::Forms;
using namespace System::Drawing;

public
ref class RegistrationForm : public Form
{
private:
    HashTable *students;
    CourseList *courses;
    CourseSectionList *sections;
    CompletedCourseList *completedCourses;

    // Controls
    Label ^ lblTitle;
    Label ^ lblMSSV;
    Label ^ lblSectionID;
    Label ^ lblStudentInfo;
    Label ^ lblSectionListTitle;
    Label ^ lblRegisteredListTitle;

    TextBox ^ txtMSSV;
    TextBox ^ txtSectionID;

    Button ^ btnCheckStudent;
    Button ^ btnRegister;
    Button ^ btnCancel;
    Button ^ btnClear;

    DataGridView ^ dgvSections;
    DataGridView ^ dgvRegistered;

public:
    RegistrationForm(
        HashTable *st,
        CourseList *c,
        CourseSectionList *sec,
        CompletedCourseList *cc)
    {
        students = st;
        courses = c;
        sections = sec;
        completedCourses = cc;

        InitializeComponent();
        LoadAvailableSections();
    }

private:
    void InitializeComponent()
    {
        this->Text = L"Dang Ky Hoc Phan (TV3)";
        this->Size = System::Drawing::Size(960, 640);
        this->StartPosition = FormStartPosition::CenterScreen;
        this->BackColor = Color::FromArgb(245, 247, 250);
        this->Font = gcnew Drawing::Font(L"Segoe UI", 9.5f);

        // Tiêu đề
        lblTitle = gcnew Label();
        lblTitle->Text = L"Dang Ky Hoc Phan";
        lblTitle->Font = gcnew Drawing::Font(L"Segoe UI", 16.0f, FontStyle::Bold);
        lblTitle->ForeColor = Color::FromArgb(33, 37, 41);
        lblTitle->Location = Point(20, 15);
        lblTitle->Size = Drawing::Size(400, 35);
        this->Controls->Add(lblTitle);

        // MSSV
        lblMSSV = gcnew Label();
        lblMSSV->Text = L"Ma Sinh Vien:";
        lblMSSV->Location = Point(20, 65);
        lblMSSV->Size = Drawing::Size(95, 25);
        this->Controls->Add(lblMSSV);

        txtMSSV = gcnew TextBox();
        txtMSSV->Location = Point(125, 62);
        txtMSSV->Size = Drawing::Size(150, 25);
        this->Controls->Add(txtMSSV);

        btnCheckStudent = gcnew Button();
        btnCheckStudent->Text = L"Kiem Tra";
        btnCheckStudent->BackColor = Color::FromArgb(52, 58, 64);
        btnCheckStudent->ForeColor = Color::White;
        btnCheckStudent->FlatStyle = FlatStyle::Flat;
        btnCheckStudent->Location = Point(285, 60);
        btnCheckStudent->Size = Drawing::Size(80, 28);
        btnCheckStudent->Click += gcnew EventHandler(this, &RegistrationForm::btnCheckStudent_Click);
        this->Controls->Add(btnCheckStudent);

        lblStudentInfo = gcnew Label();
        lblStudentInfo->Text = L"";
        lblStudentInfo->ForeColor = Color::FromArgb(0, 102, 204);
        lblStudentInfo->Font = gcnew Drawing::Font(L"Segoe UI", 9.5f, FontStyle::Bold);
        lblStudentInfo->Location = Point(380, 65);
        lblStudentInfo->Size = Drawing::Size(540, 25);
        this->Controls->Add(lblStudentInfo);

        // Mã lớp học phần
        lblSectionID = gcnew Label();
        lblSectionID->Text = L"Ma Lop HP:";
        lblSectionID->Location = Point(20, 105);
        lblSectionID->Size = Drawing::Size(95, 25);
        this->Controls->Add(lblSectionID);

        txtSectionID = gcnew TextBox();
        txtSectionID->Location = Point(125, 102);
        txtSectionID->Size = Drawing::Size(150, 25);
        this->Controls->Add(txtSectionID);

        // Nút Đăng ký
        btnRegister = gcnew Button();
        btnRegister->Text = L"Dang Ky";
        btnRegister->BackColor = Color::FromArgb(40, 167, 69);
        btnRegister->ForeColor = Color::White;
        btnRegister->FlatStyle = FlatStyle::Flat;
        btnRegister->Location = Point(285, 100);
        btnRegister->Size = Drawing::Size(100, 32);
        btnRegister->Click += gcnew EventHandler(this, &RegistrationForm::btnRegister_Click);
        this->Controls->Add(btnRegister);

        // Nút Hủy đăng ký
        btnCancel = gcnew Button();
        btnCancel->Text = L"Huy Dang Ky";
        btnCancel->BackColor = Color::FromArgb(220, 53, 69);
        btnCancel->ForeColor = Color::White;
        btnCancel->FlatStyle = FlatStyle::Flat;
        btnCancel->Location = Point(395, 100);
        btnCancel->Size = Drawing::Size(110, 32);
        btnCancel->Click += gcnew EventHandler(this, &RegistrationForm::btnCancel_Click);
        this->Controls->Add(btnCancel);

        // Nút Làm mới
        btnClear = gcnew Button();
        btnClear->Text = L"Lam Moi";
        btnClear->BackColor = Color::FromArgb(108, 117, 125);
        btnClear->ForeColor = Color::White;
        btnClear->FlatStyle = FlatStyle::Flat;
        btnClear->Location = Point(515, 100);
        btnClear->Size = Drawing::Size(90, 32);
        btnClear->Click += gcnew EventHandler(this, &RegistrationForm::btnClear_Click);
        this->Controls->Add(btnClear);

        // Tiêu đề bảng lớp mở
        lblSectionListTitle = gcnew Label();
        lblSectionListTitle->Text = L"DANH SACH LOP HOC PHAN (Click Chon Ma Lop):";
        lblSectionListTitle->Font = gcnew Drawing::Font(L"Segoe UI", 10.0f, FontStyle::Bold);
        lblSectionListTitle->Location = Point(20, 145);
        lblSectionListTitle->Size = Drawing::Size(450, 25);
        this->Controls->Add(lblSectionListTitle);

        // DataGridView lớp mở
        dgvSections = gcnew DataGridView();
        dgvSections->Location = Point(20, 175);
        dgvSections->Size = Drawing::Size(480, 410);
        dgvSections->ReadOnly = true;
        dgvSections->AllowUserToAddRows = false;
        dgvSections->SelectionMode = DataGridViewSelectionMode::FullRowSelect;
        dgvSections->MultiSelect = false;
        dgvSections->BackgroundColor = Color::White;
        dgvSections->RowHeadersVisible = false;
        dgvSections->AutoSizeColumnsMode = DataGridViewAutoSizeColumnsMode::Fill;

        dgvSections->Columns->Add(L"SectionId", L"Ma Lop");
        dgvSections->Columns->Add(L"CourseId", L"Ma Mon");
        dgvSections->Columns->Add(L"SectionName", L"Ten Lop");
        dgvSections->Columns->Add(L"Enrolled", L"Si So");
        dgvSections->Columns->Add(L"Schedule", L"Lich Hoc");
        dgvSections->Columns->Add(L"Status", L"Trang Thai");

        dgvSections->Columns[0]->Width = 65;
        dgvSections->Columns[1]->Width = 65;
        dgvSections->Columns[2]->Width = 140;
        dgvSections->Columns[3]->Width = 65;
        dgvSections->Columns[4]->Width = 85;
        dgvSections->Columns[5]->Width = 60;

        dgvSections->CellClick += gcnew DataGridViewCellEventHandler(this, &RegistrationForm::dgvSections_CellClick);
        this->Controls->Add(dgvSections);

        // Tieu de bang lop da dang ky cua SV
        lblRegisteredListTitle = gcnew Label();
        lblRegisteredListTitle->Text = L"CAC LOP HOC PHAN DA DANG KY CUA SINH VIEN:";
        lblRegisteredListTitle->Font = gcnew Drawing::Font(L"Segoe UI", 10.0f, FontStyle::Bold);
        lblRegisteredListTitle->Location = Point(515, 145);
        lblRegisteredListTitle->Size = Drawing::Size(400, 25);
        this->Controls->Add(lblRegisteredListTitle);

        // DataGridView lop da dang ky
        dgvRegistered = gcnew DataGridView();
        dgvRegistered->Location = Point(515, 175);
        dgvRegistered->Size = Drawing::Size(410, 410);
        dgvRegistered->ReadOnly = true;
        dgvRegistered->AllowUserToAddRows = false;
        dgvRegistered->SelectionMode = DataGridViewSelectionMode::FullRowSelect;
        dgvRegistered->MultiSelect = false;
        dgvRegistered->BackgroundColor = Color::White;
        dgvRegistered->RowHeadersVisible = false;
        dgvRegistered->AutoSizeColumnsMode = DataGridViewAutoSizeColumnsMode::Fill;

        dgvRegistered->Columns->Add(L"SectionId", L"Ma lop");
        dgvRegistered->Columns->Add(L"CourseName", L"Ten mon");
        dgvRegistered->Columns->Add(L"Credits", L"So TC");
        dgvRegistered->Columns->Add(L"Time", L"Lich hoc");

        dgvRegistered->Columns[0]->Width = 65;
        dgvRegistered->Columns[1]->Width = 160;
        dgvRegistered->Columns[2]->Width = 60;
        dgvRegistered->Columns[3]->Width = 125;

        dgvRegistered->CellClick += gcnew DataGridViewCellEventHandler(this, &RegistrationForm::dgvRegistered_CellClick);
        this->Controls->Add(dgvRegistered);
    }

    void LoadAvailableSections()
    {
        dgvSections->Rows->Clear();
        if (sections == nullptr)
            return;

        SectionNode *curr = sections->head;
        while (curr != nullptr)
        {
            String ^ sched = String::Format(L"T{0}, t{1}-{2}",
                                            curr->data.dayOfWeek,
                                            curr->data.startPeriod,
                                            curr->data.startPeriod + curr->data.numPeriods - 1);
            String ^ enrolledStr = String::Format(L"{0}/{1}", curr->data.currentEnrolled, curr->data.maxCapacity);
            String ^ statusStr = curr->data.isOpen ? L"Mo" : L"Dong";

            dgvSections->Rows->Add(
                FormUtils::ToClrString(curr->data.sectionId),
                FormUtils::ToClrString(curr->data.courseId),
                FormUtils::ToClrString(curr->data.sectionName),
                enrolledStr,
                sched,
                statusStr);
            curr = curr->next;
        }
    }

    void LoadStudentRegisteredSections(const std::string &mssv)
    {
        dgvRegistered->Rows->Clear();
        if (mssv.empty() || sections == nullptr || courses == nullptr)
            return;

        int totalCredits = 0;
        SectionNode *p = sections->head;
        while (p != nullptr)
        {
            if (searchRegistration(p->registrations, mssv, p->data.sectionId) != nullptr)
            {
                CourseNode *c = findCourseById(*courses, p->data.courseId);
                int cr = (c != nullptr) ? c->data.credits : 0;
                totalCredits += cr;

                String ^ courseName = (c != nullptr) ? FormUtils::ToClrString(c->data.courseName) : FormUtils::ToClrString(p->data.sectionName);
                String ^ sched = String::Format(L"T{0}, t{1}-{2}",
                                                p->data.dayOfWeek,
                                                p->data.startPeriod,
                                                p->data.startPeriod + p->data.numPeriods - 1);

                dgvRegistered->Rows->Add(
                    FormUtils::ToClrString(p->data.sectionId),
                    courseName,
                    cr.ToString(),
                    sched);
            }
            p = p->next;
        }

        StudentNode *st = searchStudent(*students, mssv);
        if (st != nullptr)
        {
            lblStudentInfo->Text = String::Format(L"SV: {0} ({1}) - Nam {2} | Da dang ky: {3} tin chi (Toi da: 25)",
                                                  FormUtils::ToClrString(st->data.FullName),
                                                  FormUtils::ToClrString(st->data.MSSV),
                                                  st->data.SchoolYears,
                                                  totalCredits);
        }
    }

    void dgvSections_CellClick(Object ^ sender, DataGridViewCellEventArgs ^ e)
    {
        if (e->RowIndex >= 0 && e->RowIndex < dgvSections->Rows->Count)
        {
            txtSectionID->Text = dgvSections->Rows[e->RowIndex]->Cells[L"SectionId"]->Value->ToString();
        }
    }

    void dgvRegistered_CellClick(Object ^ sender, DataGridViewCellEventArgs ^ e)
    {
        if (e->RowIndex >= 0 && e->RowIndex < dgvRegistered->Rows->Count)
        {
            txtSectionID->Text = dgvRegistered->Rows[e->RowIndex]->Cells[L"SectionId"]->Value->ToString();
        }
    }

    void btnCheckStudent_Click(Object ^ sender, EventArgs ^ e)
    {
        std::string mssv = FormUtils::ToStdString(txtMSSV->Text);
        if (mssv.empty())
        {
            MessageBox::Show(L"Vui long nhap MSSV!", L"Loi", MessageBoxButtons::OK, MessageBoxIcon::Warning);
            return;
        }

        StudentNode *st = searchStudent(*students, mssv);
        if (st == nullptr)
        {
            lblStudentInfo->Text = L"Khong tim thay sinh vien co MSSV nay!";
            lblStudentInfo->ForeColor = Color::Red;
            dgvRegistered->Rows->Clear();
            return;
        }

        lblStudentInfo->ForeColor = Color::FromArgb(0, 102, 204);
        LoadStudentRegisteredSections(mssv);
    }

    void btnRegister_Click(Object ^ sender, EventArgs ^ e)
    {
        std::string mssv = FormUtils::ToStdString(txtMSSV->Text);
        std::string sectionID = FormUtils::ToStdString(txtSectionID->Text);

        if (mssv.empty() || sectionID.empty())
        {
            MessageBox::Show(L"Vui long nhap day du MSSV va Ma lop hoc phan!", L"Loi", MessageBoxButtons::OK, MessageBoxIcon::Warning);
            return;
        }

        RegistrationResult result = registerForSection(
            *students,
            *courses,
            *sections,
            *completedCourses,
            mssv,
            sectionID);

        showRegistrationResult(result);
        LoadAvailableSections();
        LoadStudentRegisteredSections(mssv);
    }

    void btnCancel_Click(Object ^ sender, EventArgs ^ e)
    {
        std::string mssv = FormUtils::ToStdString(txtMSSV->Text);
        std::string sectionID = FormUtils::ToStdString(txtSectionID->Text);

        if (mssv.empty() || sectionID.empty())
        {
            MessageBox::Show(L"Vui long nhap day du MSSV va Ma lop hoc phan can huy!", L"Loi", MessageBoxButtons::OK, MessageBoxIcon::Warning);
            return;
        }

        RegistrationResult result = cancelRegistration(
            *students,
            *courses,
            *sections,
            *completedCourses,
            mssv,
            sectionID);

        if (result == SUCCESS)
        {
            MessageBox::Show(L"Huy dang ky thanh cong! (Neu co SV trong hang doi, he thong da tu dong don vao lop)",
                             L"Thong bao", MessageBoxButtons::OK, MessageBoxIcon::Information);
        }
        else if (result == SECTION_NOT_FOUND)
        {
            MessageBox::Show(L"Khong tim thay lop hoc phan!", L"Loi", MessageBoxButtons::OK, MessageBoxIcon::Warning);
        }
        else
        {
            MessageBox::Show(L"Huy dang ky that bai! Sinh vien chua tung dang ky lop nay.", L"Loi", MessageBoxButtons::OK, MessageBoxIcon::Warning);
        }

        LoadAvailableSections();
        LoadStudentRegisteredSections(mssv);
    }

    void btnClear_Click(Object ^ sender, EventArgs ^ e)
    {
        txtMSSV->Clear();
        txtSectionID->Clear();
        lblStudentInfo->Text = L"";
        dgvRegistered->Rows->Clear();
        txtMSSV->Focus();
    }

    void showRegistrationResult(RegistrationResult result)
    {
        switch (result)
        {
        case SUCCESS:
            MessageBox::Show(L"Dang ky hoc phan thanh cong!", L"Thanh cong", MessageBoxButtons::OK, MessageBoxIcon::Information);
            break;

        case WAITING:
            MessageBox::Show(L"Lop da day si so! Sinh vien da duoc them vao hang doi uu tien (Nam cuoi uu tien hang dau).",
                             L"Thong bao hang doi", MessageBoxButtons::OK, MessageBoxIcon::Information);
            break;

        case STUDENT_NOT_FOUND:
            MessageBox::Show(L"Khong tim thay sinh vien trong he thong!", L"Loi", MessageBoxButtons::OK, MessageBoxIcon::Warning);
            break;

        case SECTION_NOT_FOUND:
            MessageBox::Show(L"Khong tim thay lop hoc phan!", L"Loi", MessageBoxButtons::OK, MessageBoxIcon::Warning);
            break;

        case SECTION_CLOSED:
            MessageBox::Show(L"Lop hoc phan nay hien dang dong dang ky!", L"Loi", MessageBoxButtons::OK, MessageBoxIcon::Warning);
            break;

        case ALREADY_REGISTERED:
            MessageBox::Show(L"Sinh vien da dang ky hoac dang trong danh sach cho cua lop nay roi!", L"Loi", MessageBoxButtons::OK, MessageBoxIcon::Warning);
            break;

        case DUPLICATE_COURSE:
            MessageBox::Show(L"Trung mon hoc! Sinh vien da dang ky (hoac dang cho) mot lop hoc phan khac cua mon hoc nay roi!", L"Trung mon hoc", MessageBoxButtons::OK, MessageBoxIcon::Warning);
            break;

        case COURSE_ALREADY_COMPLETED:
            MessageBox::Show(L"Mon da hoan thanh! Sinh vien da hoan thanh mon hoc nay trong cac ky truoc, khong the dang ky lai!", L"Mon da hoan thanh", MessageBoxButtons::OK, MessageBoxIcon::Warning);
            break;

        case PREREQUISITE_NOT_MET:
            MessageBox::Show(L"Sinh vien chua hoan thanh mon hoc tien quyet bat buoc!", L"Loi", MessageBoxButtons::OK, MessageBoxIcon::Warning);
            break;

        case SCHEDULE_CONFLICT:
            MessageBox::Show(L"Lich hoc cua lop nay bi trung voi mot mon hoc phan khac sinh vien da dang ky!", L"Trung lich", MessageBoxButtons::OK, MessageBoxIcon::Warning);
            break;

        case CREDIT_LIMIT_EXCEEDED:
            MessageBox::Show(L"Khong the dang ky: Tong so tin chi se vuot qua gioi han cho phep (25 tin chi)!", L"Vuot so tin chi", MessageBoxButtons::OK, MessageBoxIcon::Warning);
            break;

        default:
            MessageBox::Show(L"Co loi xay ra trong qua trinh dang ky!", L"Loi", MessageBoxButtons::OK, MessageBoxIcon::Error);
            break;
        }
    }
};
