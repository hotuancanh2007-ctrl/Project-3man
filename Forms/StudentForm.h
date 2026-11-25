#pragma once

#include "FormHelper.h"
#include "../Services/StudentManager.h"

using namespace System;
using namespace System::Windows::Forms;
using namespace System::Drawing;

public ref class StudentForm : public Form
{
private:
    HashTable *students;

    // Controls
    Label ^lblTitle;
    Label ^lblMSSV;
    Label ^lblName;
    Label ^lblYear;
    Label ^lblSearch;

    TextBox ^txtMSSV;
    TextBox ^txtName;
    ComboBox ^cboYear;
    TextBox ^txtSearch;

    Button ^btnAdd;
    Button ^btnUpdate;
    Button ^btnDelete;
    Button ^btnClear;
    Button ^btnSearch;
    Button ^btnReload;
    Button ^btnSave;

    DataGridView ^dgvStudents;

public:
    StudentForm(HashTable *st)
    {
        students = st;
        InitializeComponent();
        LoadStudentList();
    }

private:
    void InitializeComponent()
    {
        this->Text = L"Quan Ly Sinh Vien (TV1 - Hash Table)";
        this->Size = System::Drawing::Size(760, 560);
        this->StartPosition = FormStartPosition::CenterScreen;
        this->BackColor = Color::FromArgb(245, 247, 250);
        this->Font = gcnew Drawing::Font(L"Segoe UI", 9.5f);

        // Tieu de
        lblTitle = gcnew Label();
        lblTitle->Text = L"QUAN LY SINH VIEN";
        lblTitle->Font = gcnew Drawing::Font(L"Segoe UI", 16.0f, FontStyle::Bold);
        lblTitle->ForeColor = Color::FromArgb(33, 37, 41);
        lblTitle->Location = Point(20, 15);
        lblTitle->Size = Drawing::Size(400, 35);
        this->Controls->Add(lblTitle);

        // Nhan & O nhap MSSV
        lblMSSV = gcnew Label();
        lblMSSV->Text = L"MSSV (8 so):";
        lblMSSV->Location = Point(20, 65);
        lblMSSV->Size = Drawing::Size(90, 25);
        this->Controls->Add(lblMSSV);

        txtMSSV = gcnew TextBox();
        txtMSSV->Location = Point(115, 62);
        txtMSSV->Size = Drawing::Size(180, 25);
        this->Controls->Add(txtMSSV);

        // Ho ten
        lblName = gcnew Label();
        lblName->Text = L"Ho va ten:";
        lblName->Location = Point(20, 105);
        lblName->Size = Drawing::Size(90, 25);
        this->Controls->Add(lblName);

        txtName = gcnew TextBox();
        txtName->Location = Point(115, 102);
        txtName->Size = Drawing::Size(180, 25);
        this->Controls->Add(txtName);

        // Nam hoc
        lblYear = gcnew Label();
        lblYear->Text = L"Nam hoc:";
        lblYear->Location = Point(20, 145);
        lblYear->Size = Drawing::Size(90, 25);
        this->Controls->Add(lblYear);

        cboYear = gcnew ComboBox();
        cboYear->DropDownStyle = ComboBoxStyle::DropDownList;
        cboYear->Items->AddRange(gcnew cli::array<Object^> { L"1", L"2", L"3", L"4", L"5", L"6" });
        cboYear->SelectedIndex = 0;
        cboYear->Location = Point(115, 142);
        cboYear->Size = Drawing::Size(180, 25);
        this->Controls->Add(cboYear);

        // Cac nut CRUD
        btnAdd = gcnew Button();
        btnAdd->Text = L"Them";
        btnAdd->BackColor = Color::FromArgb(40, 167, 69);
        btnAdd->ForeColor = Color::White;
        btnAdd->FlatStyle = FlatStyle::Flat;
        btnAdd->Location = Point(20, 190);
        btnAdd->Size = Drawing::Size(85, 32);
        btnAdd->Click += gcnew EventHandler(this, &StudentForm::btnAdd_Click);
        this->Controls->Add(btnAdd);

        btnUpdate = gcnew Button();
        btnUpdate->Text = L"Sua";
        btnUpdate->BackColor = Color::FromArgb(0, 123, 255);
        btnUpdate->ForeColor = Color::White;
        btnUpdate->FlatStyle = FlatStyle::Flat;
        btnUpdate->Location = Point(115, 190);
        btnUpdate->Size = Drawing::Size(85, 32);
        btnUpdate->Click += gcnew EventHandler(this, &StudentForm::btnUpdate_Click);
        this->Controls->Add(btnUpdate);

        btnDelete = gcnew Button();
        btnDelete->Text = L"Xoa";
        btnDelete->BackColor = Color::FromArgb(220, 53, 69);
        btnDelete->ForeColor = Color::White;
        btnDelete->FlatStyle = FlatStyle::Flat;
        btnDelete->Location = Point(210, 190);
        btnDelete->Size = Drawing::Size(85, 32);
        btnDelete->Click += gcnew EventHandler(this, &StudentForm::btnDelete_Click);
        this->Controls->Add(btnDelete);

        btnClear = gcnew Button();
        btnClear->Text = L"Lam moi";
        btnClear->BackColor = Color::FromArgb(108, 117, 125);
        btnClear->ForeColor = Color::White;
        btnClear->FlatStyle = FlatStyle::Flat;
        btnClear->Location = Point(20, 235);
        btnClear->Size = Drawing::Size(85, 32);
        btnClear->Click += gcnew EventHandler(this, &StudentForm::btnClear_Click);
        this->Controls->Add(btnClear);

        btnSave = gcnew Button();
        btnSave->Text = L"Luu File";
        btnSave->BackColor = Color::FromArgb(23, 162, 184);
        btnSave->ForeColor = Color::White;
        btnSave->FlatStyle = FlatStyle::Flat;
        btnSave->Location = Point(115, 235);
        btnSave->Size = Drawing::Size(85, 32);
        btnSave->Click += gcnew EventHandler(this, &StudentForm::btnSave_Click);
        this->Controls->Add(btnSave);

        btnReload = gcnew Button();
        btnReload->Text = L"Tai lai";
        btnReload->BackColor = Color::FromArgb(108, 117, 125);
        btnReload->ForeColor = Color::White;
        btnReload->FlatStyle = FlatStyle::Flat;
        btnReload->Location = Point(210, 235);
        btnReload->Size = Drawing::Size(85, 32);
        btnReload->Click += gcnew EventHandler(this, &StudentForm::btnReload_Click);
        this->Controls->Add(btnReload);

        // Khung tim kiem
        lblSearch = gcnew Label();
        lblSearch->Text = L"Tim MSSV:";
        lblSearch->Location = Point(320, 65);
        lblSearch->Size = Drawing::Size(75, 25);
        this->Controls->Add(lblSearch);

        txtSearch = gcnew TextBox();
        txtSearch->Location = Point(400, 62);
        txtSearch->Size = Drawing::Size(210, 25);
        this->Controls->Add(txtSearch);

        btnSearch = gcnew Button();
        btnSearch->Text = L"Tim";
        btnSearch->BackColor = Color::FromArgb(52, 58, 64);
        btnSearch->ForeColor = Color::White;
        btnSearch->FlatStyle = FlatStyle::Flat;
        btnSearch->Location = Point(620, 60);
        btnSearch->Size = Drawing::Size(95, 29);
        btnSearch->Click += gcnew EventHandler(this, &StudentForm::btnSearch_Click);
        this->Controls->Add(btnSearch);

        // Bang du lieu DataGridView
        dgvStudents = gcnew DataGridView();
        dgvStudents->Location = Point(320, 102);
        dgvStudents->Size = Drawing::Size(395, 395);
        dgvStudents->ReadOnly = true;
        dgvStudents->AllowUserToAddRows = false;
        dgvStudents->SelectionMode = DataGridViewSelectionMode::FullRowSelect;
        dgvStudents->MultiSelect = false;
        dgvStudents->BackgroundColor = Color::White;
        dgvStudents->RowHeadersVisible = false;
        dgvStudents->AutoSizeColumnsMode = DataGridViewAutoSizeColumnsMode::Fill;

        dgvStudents->Columns->Add(L"STT", L"STT");
        dgvStudents->Columns->Add(L"MSSV", L"MSSV");
        dgvStudents->Columns->Add(L"FullName", L"Ho va ten");
        dgvStudents->Columns->Add(L"Year", L"Nam hoc");

        dgvStudents->Columns[0]->Width = 45;
        dgvStudents->Columns[1]->Width = 95;
        dgvStudents->Columns[2]->Width = 175;
        dgvStudents->Columns[3]->Width = 70;

        dgvStudents->CellClick += gcnew DataGridViewCellEventHandler(this, &StudentForm::dgvStudents_CellClick);
        this->Controls->Add(dgvStudents);
    }

    // Nap toan bo danh sach sinh vien vao DataGridView
    void LoadStudentList()
    {
        dgvStudents->Rows->Clear();
        if (students == nullptr || students->buckets == nullptr)
            return;

        int stt = 1;
        for (int i = 0; i < students->capacity; i++)
        {
            StudentNode *p = students->buckets[i];
            while (p != nullptr)
            {
                dgvStudents->Rows->Add(
                    stt++,
                    FormUtils::ToClrString(p->data.MSSV),
                    FormUtils::ToClrString(p->data.FullName),
                    p->data.SchoolYears.ToString()
                );
                p = p->next;
            }
        }
    }

    // Click vao hang trong bang -> tu dien vao Form
    void dgvStudents_CellClick(Object ^sender, DataGridViewCellEventArgs ^e)
    {
        if (e->RowIndex >= 0 && e->RowIndex < dgvStudents->Rows->Count)
        {
            DataGridViewRow ^row = dgvStudents->Rows[e->RowIndex];
            txtMSSV->Text = row->Cells[L"MSSV"]->Value->ToString();
            txtName->Text = row->Cells[L"FullName"]->Value->ToString();

            String ^yearStr = row->Cells[L"Year"]->Value->ToString();
            int idx = cboYear->FindStringExact(yearStr);
            if (idx >= 0)
                cboYear->SelectedIndex = idx;
        }
    }

    // Nut Them
    void btnAdd_Click(Object ^sender, EventArgs ^e)
    {
        std::string mssv = FormUtils::ToStdString(txtMSSV->Text);
        std::string name = FormUtils::ToStdString(txtName->Text);
        int year = cboYear->SelectedIndex + 1;

        StudentResult res = addStudent(*students, mssv, name, year);
        if (res == STUDENT_SUCCESS)
        {
            MessageBox::Show(L"Them sinh vien thanh cong!", L"Thong bao", MessageBoxButtons::OK, MessageBoxIcon::Information);
            LoadStudentList();
            btnClear_Click(sender, e);
        }
        else
        {
            MessageBox::Show(FormUtils::ToClrString(getStudentResultString(res)), L"Loi", MessageBoxButtons::OK, MessageBoxIcon::Warning);
        }
    }

    // Nut Sua
    void btnUpdate_Click(Object ^sender, EventArgs ^e)
    {
        std::string mssv = FormUtils::ToStdString(txtMSSV->Text);
        std::string name = FormUtils::ToStdString(txtName->Text);
        int year = cboYear->SelectedIndex + 1;

        StudentResult res = updateStudent(*students, mssv, name, year);
        if (res == STUDENT_SUCCESS)
        {
            MessageBox::Show(L"Cap nhat sinh vien thanh cong!", L"Thong bao", MessageBoxButtons::OK, MessageBoxIcon::Information);
            LoadStudentList();
        }
        else
        {
            MessageBox::Show(FormUtils::ToClrString(getStudentResultString(res)), L"Loi", MessageBoxButtons::OK, MessageBoxIcon::Warning);
        }
    }

    // Nut Xoa
    void btnDelete_Click(Object ^sender, EventArgs ^e)
    {
        std::string mssv = FormUtils::ToStdString(txtMSSV->Text);
        if (mssv.empty())
        {
            MessageBox::Show(L"Vui long chon hoac nhap MSSV can xoa!", L"Loi", MessageBoxButtons::OK, MessageBoxIcon::Warning);
            return;
        }

        if (MessageBox::Show(L"Ban co chac muon xoa sinh vien MSSV: " + txtMSSV->Text + L"?",
                             L"Xac nhan xoa", MessageBoxButtons::YesNo, MessageBoxIcon::Question) == System::Windows::Forms::DialogResult::Yes)
        {
            StudentResult res = removeStudent(*students, mssv);
            if (res == STUDENT_SUCCESS)
            {
                MessageBox::Show(L"Xoa sinh vien thanh cong!", L"Thong bao", MessageBoxButtons::OK, MessageBoxIcon::Information);
                LoadStudentList();
                btnClear_Click(sender, e);
            }
            else
            {
                MessageBox::Show(FormUtils::ToClrString(getStudentResultString(res)), L"Loi", MessageBoxButtons::OK, MessageBoxIcon::Warning);
            }
        }
    }

    // Nut Lam moi
    void btnClear_Click(Object ^sender, EventArgs ^e)
    {
        txtMSSV->Clear();
        txtName->Clear();
        cboYear->SelectedIndex = 0;
        txtMSSV->Focus();
    }

    // Nut Tim kiem
    void btnSearch_Click(Object ^sender, EventArgs ^e)
    {
        std::string searchMssv = FormUtils::ToStdString(txtSearch->Text);
        if (searchMssv.empty())
        {
            LoadStudentList();
            return;
        }

        StudentNode *node = searchStudent(*students, searchMssv);
        dgvStudents->Rows->Clear();
        if (node != nullptr)
        {
            dgvStudents->Rows->Add(
                1,
                FormUtils::ToClrString(node->data.MSSV),
                FormUtils::ToClrString(node->data.FullName),
                node->data.SchoolYears.ToString()
            );
        }
        else
        {
            MessageBox::Show(L"Khong tim thay sinh vien co MSSV: " + txtSearch->Text, L"Ket qua tim kiem", MessageBoxButtons::OK, MessageBoxIcon::Information);
        }
    }

    // Nut Tai lai
    void btnReload_Click(Object ^sender, EventArgs ^e)
    {
        txtSearch->Clear();
        LoadStudentList();
    }

    // Nut Luu File
    void btnSave_Click(Object ^sender, EventArgs ^e)
    {
        if (saveStudentsToFile(*students, "Data/students.txt"))
        {
            MessageBox::Show(L"Da luu danh sach sinh vien vao Data/students.txt thanh cong!", L"Luu File", MessageBoxButtons::OK, MessageBoxIcon::Information);
        }
        else
        {
            MessageBox::Show(L"Luu file that bai!", L"Loi", MessageBoxButtons::OK, MessageBoxIcon::Error);
        }
    }
};
