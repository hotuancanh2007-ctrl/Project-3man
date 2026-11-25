#pragma once

#include "FormHelper.h"
#include "../Services/CourseService.h"

using namespace System;
using namespace System::Windows::Forms;
using namespace System::Drawing;

public ref class CourseForm : public Form
{
private:
    CourseList *courses;
    CourseSectionList *sections;

    // Controls
    Label ^lblTitle;
    Label ^lblCourseId;
    Label ^lblCourseName;
    Label ^lblCredits;
    Label ^lblPrerequisite;

    TextBox ^txtCourseId;
    TextBox ^txtCourseName;
    NumericUpDown ^numCredits;
    ComboBox ^cboPrerequisite;

    Button ^btnAdd;
    Button ^btnUpdate;
    Button ^btnDelete;
    Button ^btnClear;
    Button ^btnSave;

    DataGridView ^dgvCourses;

public:
    CourseForm(CourseList *c, CourseSectionList *sec)
    {
        courses = c;
        sections = sec;
        InitializeComponent();
        LoadCourseList();
    }

private:
    void InitializeComponent()
    {
        this->Text = L"Quan Ly Mon Hoc (TV2 - CourseList)";
        this->Size = System::Drawing::Size(760, 560);
        this->StartPosition = FormStartPosition::CenterScreen;
        this->BackColor = Color::FromArgb(245, 247, 250);
        this->Font = gcnew Drawing::Font(L"Segoe UI", 9.5f);

        // Tieu de
        lblTitle = gcnew Label();
        lblTitle->Text = L"QUAN LY MON HOC";
        lblTitle->Font = gcnew Drawing::Font(L"Segoe UI", 16.0f, FontStyle::Bold);
        lblTitle->ForeColor = Color::FromArgb(33, 37, 41);
        lblTitle->Location = Point(20, 15);
        lblTitle->Size = Drawing::Size(400, 35);
        this->Controls->Add(lblTitle);

        // Ma mon hoc
        lblCourseId = gcnew Label();
        lblCourseId->Text = L"Ma mon hoc:";
        lblCourseId->Location = Point(20, 65);
        lblCourseId->Size = Drawing::Size(95, 25);
        this->Controls->Add(lblCourseId);

        txtCourseId = gcnew TextBox();
        txtCourseId->Location = Point(125, 62);
        txtCourseId->Size = Drawing::Size(170, 25);
        this->Controls->Add(txtCourseId);

        // Ten mon hoc
        lblCourseName = gcnew Label();
        lblCourseName->Text = L"Ten mon hoc:";
        lblCourseName->Location = Point(20, 105);
        lblCourseName->Size = Drawing::Size(95, 25);
        this->Controls->Add(lblCourseName);

        txtCourseName = gcnew TextBox();
        txtCourseName->Location = Point(125, 102);
        txtCourseName->Size = Drawing::Size(170, 25);
        this->Controls->Add(txtCourseName);

        // So tin chi
        lblCredits = gcnew Label();
        lblCredits->Text = L"So tin chi:";
        lblCredits->Location = Point(20, 145);
        lblCredits->Size = Drawing::Size(95, 25);
        this->Controls->Add(lblCredits);

        numCredits = gcnew NumericUpDown();
        numCredits->Minimum = 1;
        numCredits->Maximum = 15;
        numCredits->Value = 3;
        numCredits->Location = Point(125, 142);
        numCredits->Size = Drawing::Size(170, 25);
        this->Controls->Add(numCredits);

        // Mon tien quyet
        lblPrerequisite = gcnew Label();
        lblPrerequisite->Text = L"Tien quyet:";
        lblPrerequisite->Location = Point(20, 185);
        lblPrerequisite->Size = Drawing::Size(95, 25);
        this->Controls->Add(lblPrerequisite);

        cboPrerequisite = gcnew ComboBox();
        cboPrerequisite->DropDownStyle = ComboBoxStyle::DropDown;
        cboPrerequisite->Location = Point(125, 182);
        cboPrerequisite->Size = Drawing::Size(170, 25);
        this->Controls->Add(cboPrerequisite);

        // Nut Them
        btnAdd = gcnew Button();
        btnAdd->Text = L"Them";
        btnAdd->BackColor = Color::FromArgb(40, 167, 69);
        btnAdd->ForeColor = Color::White;
        btnAdd->FlatStyle = FlatStyle::Flat;
        btnAdd->Location = Point(20, 235);
        btnAdd->Size = Drawing::Size(85, 32);
        btnAdd->Click += gcnew EventHandler(this, &CourseForm::btnAdd_Click);
        this->Controls->Add(btnAdd);

        // Nut Sua
        btnUpdate = gcnew Button();
        btnUpdate->Text = L"Sua";
        btnUpdate->BackColor = Color::FromArgb(0, 123, 255);
        btnUpdate->ForeColor = Color::White;
        btnUpdate->FlatStyle = FlatStyle::Flat;
        btnUpdate->Location = Point(115, 235);
        btnUpdate->Size = Drawing::Size(85, 32);
        btnUpdate->Click += gcnew EventHandler(this, &CourseForm::btnUpdate_Click);
        this->Controls->Add(btnUpdate);

        // Nut Xoa
        btnDelete = gcnew Button();
        btnDelete->Text = L"Xoa";
        btnDelete->BackColor = Color::FromArgb(220, 53, 69);
        btnDelete->ForeColor = Color::White;
        btnDelete->FlatStyle = FlatStyle::Flat;
        btnDelete->Location = Point(210, 235);
        btnDelete->Size = Drawing::Size(85, 32);
        btnDelete->Click += gcnew EventHandler(this, &CourseForm::btnDelete_Click);
        this->Controls->Add(btnDelete);

        // Nut Lam moi
        btnClear = gcnew Button();
        btnClear->Text = L"Lam moi";
        btnClear->BackColor = Color::FromArgb(108, 117, 125);
        btnClear->ForeColor = Color::White;
        btnClear->FlatStyle = FlatStyle::Flat;
        btnClear->Location = Point(20, 280);
        btnClear->Size = Drawing::Size(130, 32);
        btnClear->Click += gcnew EventHandler(this, &CourseForm::btnClear_Click);
        this->Controls->Add(btnClear);

        // Nut Luu File
        btnSave = gcnew Button();
        btnSave->Text = L"Luu File";
        btnSave->BackColor = Color::FromArgb(23, 162, 184);
        btnSave->ForeColor = Color::White;
        btnSave->FlatStyle = FlatStyle::Flat;
        btnSave->Location = Point(165, 280);
        btnSave->Size = Drawing::Size(130, 32);
        btnSave->Click += gcnew EventHandler(this, &CourseForm::btnSave_Click);
        this->Controls->Add(btnSave);

        // DataGridView
        dgvCourses = gcnew DataGridView();
        dgvCourses->Location = Point(315, 62);
        dgvCourses->Size = Drawing::Size(410, 435);
        dgvCourses->ReadOnly = true;
        dgvCourses->AllowUserToAddRows = false;
        dgvCourses->SelectionMode = DataGridViewSelectionMode::FullRowSelect;
        dgvCourses->MultiSelect = false;
        dgvCourses->BackgroundColor = Color::White;
        dgvCourses->RowHeadersVisible = false;
        dgvCourses->AutoSizeColumnsMode = DataGridViewAutoSizeColumnsMode::Fill;

        dgvCourses->Columns->Add(L"CourseId", L"Ma mon");
        dgvCourses->Columns->Add(L"CourseName", L"Ten mon hoc");
        dgvCourses->Columns->Add(L"Credits", L"So TC");
        dgvCourses->Columns->Add(L"Prerequisite", L"Mon tien quyet");

        dgvCourses->Columns[0]->Width = 85;
        dgvCourses->Columns[1]->Width = 160;
        dgvCourses->Columns[2]->Width = 55;
        dgvCourses->Columns[3]->Width = 110;

        dgvCourses->CellClick += gcnew DataGridViewCellEventHandler(this, &CourseForm::dgvCourses_CellClick);
        this->Controls->Add(dgvCourses);
    }

    void RefreshPrerequisiteComboBox()
    {
        cboPrerequisite->Items->Clear();
        cboPrerequisite->Items->Add(L"NONE");

        if (courses != nullptr)
        {
            CourseNode *curr = courses->head;
            while (curr != nullptr)
            {
                cboPrerequisite->Items->Add(FormUtils::ToClrString(curr->data.courseId));
                curr = curr->next;
            }
        }
        cboPrerequisite->SelectedIndex = 0;
    }

    void LoadCourseList()
    {
        dgvCourses->Rows->Clear();
        if (courses == nullptr) return;

        CourseNode *curr = courses->head;
        while (curr != nullptr)
        {
            dgvCourses->Rows->Add(
                FormUtils::ToClrString(curr->data.courseId),
                FormUtils::ToClrString(curr->data.courseName),
                curr->data.credits.ToString(),
                FormUtils::ToClrString(curr->data.prerequisiteId)
            );
            curr = curr->next;
        }

        RefreshPrerequisiteComboBox();
    }

    void dgvCourses_CellClick(Object ^sender, DataGridViewCellEventArgs ^e)
    {
        if (e->RowIndex >= 0 && e->RowIndex < dgvCourses->Rows->Count)
        {
            DataGridViewRow ^row = dgvCourses->Rows[e->RowIndex];
            txtCourseId->Text = row->Cells[L"CourseId"]->Value->ToString();
            txtCourseName->Text = row->Cells[L"CourseName"]->Value->ToString();

            int cr = 3;
            Int32::TryParse(row->Cells[L"Credits"]->Value->ToString(), cr);
            if (cr >= numCredits->Minimum && cr <= numCredits->Maximum)
                numCredits->Value = cr;

            String ^prereq = row->Cells[L"Prerequisite"]->Value->ToString();
            int idx = cboPrerequisite->FindStringExact(prereq);
            if (idx >= 0)
                cboPrerequisite->SelectedIndex = idx;
            else
                cboPrerequisite->Text = prereq;
        }
    }

    void btnAdd_Click(Object ^sender, EventArgs ^e)
    {
        std::string id = FormUtils::ToStdString(txtCourseId->Text);
        std::string name = FormUtils::ToStdString(txtCourseName->Text);
        int credits = (int)numCredits->Value;
        std::string prereq = FormUtils::ToStdString(cboPrerequisite->Text);
        if (prereq.empty()) prereq = "NONE";

        if (id.empty() || name.empty())
        {
            MessageBox::Show(L"Vui long nhap day du Ma mon va Ten mon!", L"Loi", MessageBoxButtons::OK, MessageBoxIcon::Warning);
            return;
        }

        if (findCourseById(*courses, id) != nullptr)
        {
            MessageBox::Show(L"Ma mon hoc da ton tai trong he thong!", L"Trung ma mon", MessageBoxButtons::OK, MessageBoxIcon::Warning);
            return;
        }

        if (findCourseByName(*courses, name) != nullptr)
        {
            MessageBox::Show(L"Ten mon hoc da ton tai trong he thong!", L"Trung ten mon", MessageBoxButtons::OK, MessageBoxIcon::Warning);
            return;
        }

        Course c;
        c.courseId = id;
        c.courseName = name;
        c.credits = credits;
        c.prerequisiteId = prereq;

        if (addCourse(*courses, c))
        {
            MessageBox::Show(L"Them mon hoc thanh cong!", L"Thong bao", MessageBoxButtons::OK, MessageBoxIcon::Information);
            LoadCourseList();
            btnClear_Click(sender, e);
        }
        else
        {
            MessageBox::Show(L"Ma mon hoc da ton tai hoac thong tin khong hop le!", L"Loi", MessageBoxButtons::OK, MessageBoxIcon::Warning);
        }
    }

    void btnUpdate_Click(Object ^sender, EventArgs ^e)
    {
        std::string id = FormUtils::ToStdString(txtCourseId->Text);
        std::string name = FormUtils::ToStdString(txtCourseName->Text);
        int credits = (int)numCredits->Value;
        std::string prereq = FormUtils::ToStdString(cboPrerequisite->Text);
        if (prereq.empty()) prereq = "NONE";

        Course c;
        c.courseId = id;
        c.courseName = name;
        c.credits = credits;
        c.prerequisiteId = prereq;

        if (updateCourse(*courses, c))
        {
            MessageBox::Show(L"Cap nhat mon hoc thanh cong!", L"Thong bao", MessageBoxButtons::OK, MessageBoxIcon::Information);
            LoadCourseList();
        }
        else
        {
            MessageBox::Show(L"Khong tim thay mon hoc hoac thong tin khong hop le!", L"Loi", MessageBoxButtons::OK, MessageBoxIcon::Warning);
        }
    }

    void btnDelete_Click(Object ^sender, EventArgs ^e)
    {
        std::string id = FormUtils::ToStdString(txtCourseId->Text);
        if (id.empty())
        {
            MessageBox::Show(L"Vui long chon mon hoc can xoa!", L"Loi", MessageBoxButtons::OK, MessageBoxIcon::Warning);
            return;
        }

        if (MessageBox::Show(L"Ban co chac muon xoa mon hoc: " + txtCourseId->Text + L"?",
                             L"Xac nhan xoa", MessageBoxButtons::YesNo, MessageBoxIcon::Question) == System::Windows::Forms::DialogResult::Yes)
        {
            if (removeCourse(*courses, *sections, id))
            {
                MessageBox::Show(L"Xoa mon hoc thanh cong!", L"Thong bao", MessageBoxButtons::OK, MessageBoxIcon::Information);
                LoadCourseList();
                btnClear_Click(sender, e);
            }
            else
            {
                MessageBox::Show(L"Khong the xoa mon hoc! Co the mon hoc dang co lop hoc phan mo hoac khong tim thay.", L"Loi", MessageBoxButtons::OK, MessageBoxIcon::Warning);
            }
        }
    }

    void btnClear_Click(Object ^sender, EventArgs ^e)
    {
        txtCourseId->Clear();
        txtCourseName->Clear();
        numCredits->Value = 3;
        if (cboPrerequisite->Items->Count > 0)
            cboPrerequisite->SelectedIndex = 0;
        txtCourseId->Focus();
    }

    void btnSave_Click(Object ^sender, EventArgs ^e)
    {
        if (saveCoursesToFile(*courses, "Data/courses.txt"))
        {
            MessageBox::Show(L"Da luu danh sach mon hoc vao Data/courses.txt!", L"Luu File", MessageBoxButtons::OK, MessageBoxIcon::Information);
        }
        else
        {
            MessageBox::Show(L"Luu file that bai!", L"Loi", MessageBoxButtons::OK, MessageBoxIcon::Error);
        }
    }
};
