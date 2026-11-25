#pragma once

#include "FormHelper.h"
#include "../DataStructures/HashTable.h"
#include "../DataStructures/CourseList.h"
#include "../DataStructures/CourseSectionList.h"

using namespace System;
using namespace System::Windows::Forms;
using namespace System::Drawing;

public ref class ScheduleForm : public Form
{
private:
    HashTable *students;
    CourseList *courses;
    CourseSectionList *sections;

    Label ^lblTitle;
    Label ^lblMSSV;
    Label ^lblStudentInfo;
    TextBox ^txtMSSV;
    Button ^btnView;

    DataGridView ^dgvSchedule;

public:
    ScheduleForm(HashTable *st, CourseList *c, CourseSectionList *sec)
    {
        students = st;
        courses = c;
        sections = sec;
        InitializeComponent();
    }

private:
    void InitializeComponent()
    {
        this->Text = L"Thoi Khoa Bieu Sinh Vien";
        this->Size = System::Drawing::Size(860, 560);
        this->StartPosition = FormStartPosition::CenterScreen;
        this->BackColor = Color::FromArgb(245, 247, 250);
        this->Font = gcnew Drawing::Font(L"Segoe UI", 9.5f);

        lblTitle = gcnew Label();
        lblTitle->Text = L"THOI KHOA BIEU SINH VIEN";
        lblTitle->Font = gcnew Drawing::Font(L"Segoe UI", 16.0f, FontStyle::Bold);
        lblTitle->ForeColor = Color::FromArgb(33, 37, 41);
        lblTitle->Location = Point(20, 15);
        lblTitle->Size = Drawing::Size(450, 35);
        this->Controls->Add(lblTitle);

        lblMSSV = gcnew Label();
        lblMSSV->Text = L"Nhap MSSV:";
        lblMSSV->Location = Point(20, 65);
        lblMSSV->Size = Drawing::Size(85, 25);
        this->Controls->Add(lblMSSV);

        txtMSSV = gcnew TextBox();
        txtMSSV->Location = Point(110, 62);
        txtMSSV->Size = Drawing::Size(180, 25);
        this->Controls->Add(txtMSSV);

        btnView = gcnew Button();
        btnView->Text = L"Xem TKB";
        btnView->BackColor = Color::FromArgb(0, 123, 255);
        btnView->ForeColor = Color::White;
        btnView->FlatStyle = FlatStyle::Flat;
        btnView->Location = Point(300, 60);
        btnView->Size = Drawing::Size(100, 29);
        btnView->Click += gcnew EventHandler(this, &ScheduleForm::btnView_Click);
        this->Controls->Add(btnView);

        lblStudentInfo = gcnew Label();
        lblStudentInfo->Text = L"";
        lblStudentInfo->ForeColor = Color::FromArgb(40, 167, 69);
        lblStudentInfo->Font = gcnew Drawing::Font(L"Segoe UI", 10.0f, FontStyle::Bold);
        lblStudentInfo->Location = Point(20, 105);
        lblStudentInfo->Size = Drawing::Size(800, 25);
        this->Controls->Add(lblStudentInfo);

        dgvSchedule = gcnew DataGridView();
        dgvSchedule->Location = Point(20, 140);
        dgvSchedule->Size = Drawing::Size(800, 360);
        dgvSchedule->ReadOnly = true;
        dgvSchedule->AllowUserToAddRows = false;
        dgvSchedule->SelectionMode = DataGridViewSelectionMode::FullRowSelect;
        dgvSchedule->MultiSelect = false;
        dgvSchedule->BackgroundColor = Color::White;
        dgvSchedule->RowHeadersVisible = false;
        dgvSchedule->AutoSizeColumnsMode = DataGridViewAutoSizeColumnsMode::Fill;

        dgvSchedule->Columns->Add(L"STT", L"STT");
        dgvSchedule->Columns->Add(L"SectionId", L"Ma lop");
        dgvSchedule->Columns->Add(L"CourseName", L"Ten mon hoc");
        dgvSchedule->Columns->Add(L"Credits", L"So TC");
        dgvSchedule->Columns->Add(L"Day", L"Thu");
        dgvSchedule->Columns->Add(L"Period", L"Tiet hoc");
        dgvSchedule->Columns->Add(L"RegTime", L"Thoi gian DK");

        dgvSchedule->Columns[0]->Width = 45;
        dgvSchedule->Columns[1]->Width = 80;
        dgvSchedule->Columns[2]->Width = 220;
        dgvSchedule->Columns[3]->Width = 65;
        dgvSchedule->Columns[4]->Width = 70;
        dgvSchedule->Columns[5]->Width = 90;
        dgvSchedule->Columns[6]->Width = 170;

        this->Controls->Add(dgvSchedule);
    }

    void btnView_Click(Object ^sender, EventArgs ^e)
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
            lblStudentInfo->Text = L"Khong tim thay sinh vien co MSSV: " + txtMSSV->Text;
            lblStudentInfo->ForeColor = Color::Red;
            dgvSchedule->Rows->Clear();
            return;
        }

        dgvSchedule->Rows->Clear();
        int stt = 1;
        int totalCredits = 0;

        SectionNode *p = sections->head;
        while (p != nullptr)
        {
            RegistrationNode *r = searchRegistration(p->registrations, mssv, p->data.sectionId);
            if (r != nullptr)
            {
                CourseNode *c = findCourseById(*courses, p->data.courseId);
                int cr = (c != nullptr) ? c->data.credits : 0;
                totalCredits += cr;

                String ^courseName = (c != nullptr) ? FormUtils::ToClrString(c->data.courseName) : FormUtils::ToClrString(p->data.sectionName);
                String ^dayStr = (p->data.dayOfWeek == 8) ? L"Chu nhat" : String::Format(L"Thu {0}", p->data.dayOfWeek);
                String ^periodStr = String::Format(L"Tiet {0} - {1}", p->data.startPeriod, p->data.startPeriod + p->data.numPeriods - 1);
                String ^regTime = FormUtils::ToClrString(r->data.registrationTime);

                dgvSchedule->Rows->Add(
                    stt++,
                    FormUtils::ToClrString(p->data.sectionId),
                    courseName,
                    cr.ToString(),
                    dayStr,
                    periodStr,
                    regTime
                );
            }
            p = p->next;
        }

        lblStudentInfo->ForeColor = Color::FromArgb(40, 167, 69);
        lblStudentInfo->Text = String::Format(L"Sinh vien: {0} ({1}) - Nam hoc: {2} | Tong so tin chi da dang ky: {3} / 25 tin chi",
            FormUtils::ToClrString(st->data.FullName),
            FormUtils::ToClrString(st->data.MSSV),
            st->data.SchoolYears,
            totalCredits
        );

        if (stt == 1)
        {
            MessageBox::Show(L"Sinh vien nay chua dang ky lop hoc phan nao!", L"Thong bao", MessageBoxButtons::OK, MessageBoxIcon::Information);
        }
    }
};
