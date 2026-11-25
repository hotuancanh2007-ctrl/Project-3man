#pragma once

#include "FormHelper.h"
#include "../Services/CourseService.h"
#include "../Algorithms/Sort.h"

using namespace System;
using namespace System::Windows::Forms;
using namespace System::Drawing;

public ref class CourseSectionForm : public Form
{
private:
    CourseList *courses;
    CourseSectionList *sections;

    // Controls
    Label ^lblTitle;
    Label ^lblSectionId;
    Label ^lblCourseId;
    Label ^lblSectionName;
    Label ^lblCapacity;
    Label ^lblDayOfWeek;
    Label ^lblStartPeriod;
    Label ^lblNumPeriods;

    TextBox ^txtSectionId;
    ComboBox ^cboCourseId;
    TextBox ^txtSectionName;
    NumericUpDown ^numCapacity;
    ComboBox ^cboDayOfWeek;
    NumericUpDown ^numStartPeriod;
    NumericUpDown ^numPeriods;
    CheckBox ^chkIsOpen;

    Button ^btnAdd;
    Button ^btnUpdate;
    Button ^btnDelete;
    Button ^btnToggleOpen;
    Button ^btnSort;
    Button ^btnClear;
    Button ^btnSave;

    DataGridView ^dgvSections;

public:
    CourseSectionForm(CourseList *c, CourseSectionList *sec)
    {
        courses = c;
        sections = sec;
        InitializeComponent();
        LoadCourseComboBox();
        LoadSectionList();
    }

private:
    void InitializeComponent()
    {
        this->Text = L"Quan Ly Lop Hoc Phan (TV2 - CourseSectionList)";
        this->Size = System::Drawing::Size(860, 600);
        this->StartPosition = FormStartPosition::CenterScreen;
        this->BackColor = Color::FromArgb(245, 247, 250);
        this->Font = gcnew Drawing::Font(L"Segoe UI", 9.5f);

        // Tieu de
        lblTitle = gcnew Label();
        lblTitle->Text = L"QUAN LY LOP HOC PHAN";
        lblTitle->Font = gcnew Drawing::Font(L"Segoe UI", 16.0f, FontStyle::Bold);
        lblTitle->ForeColor = Color::FromArgb(33, 37, 41);
        lblTitle->Location = Point(20, 15);
        lblTitle->Size = Drawing::Size(400, 35);
        this->Controls->Add(lblTitle);

        // Ma lop
        lblSectionId = gcnew Label();
        lblSectionId->Text = L"Ma lop:";
        lblSectionId->Location = Point(20, 60);
        lblSectionId->Size = Drawing::Size(80, 25);
        this->Controls->Add(lblSectionId);

        txtSectionId = gcnew TextBox();
        txtSectionId->Location = Point(105, 57);
        txtSectionId->Size = Drawing::Size(175, 25);
        this->Controls->Add(txtSectionId);

        // Ma mon hoc
        lblCourseId = gcnew Label();
        lblCourseId->Text = L"Mon hoc:";
        lblCourseId->Location = Point(20, 95);
        lblCourseId->Size = Drawing::Size(80, 25);
        this->Controls->Add(lblCourseId);

        cboCourseId = gcnew ComboBox();
        cboCourseId->DropDownStyle = ComboBoxStyle::DropDownList;
        cboCourseId->Location = Point(105, 92);
        cboCourseId->Size = Drawing::Size(175, 25);
        this->Controls->Add(cboCourseId);

        // Ten lop hoc phan
        lblSectionName = gcnew Label();
        lblSectionName->Text = L"Ten lop:";
        lblSectionName->Location = Point(20, 130);
        lblSectionName->Size = Drawing::Size(80, 25);
        this->Controls->Add(lblSectionName);

        txtSectionName = gcnew TextBox();
        txtSectionName->Location = Point(105, 127);
        txtSectionName->Size = Drawing::Size(175, 25);
        this->Controls->Add(txtSectionName);

        // Si so toi da
        lblCapacity = gcnew Label();
        lblCapacity->Text = L"Si so toi da:";
        lblCapacity->Location = Point(20, 165);
        lblCapacity->Size = Drawing::Size(80, 25);
        this->Controls->Add(lblCapacity);

        numCapacity = gcnew NumericUpDown();
        numCapacity->Minimum = 1;
        numCapacity->Maximum = 200;
        numCapacity->Value = 40;
        numCapacity->Location = Point(105, 162);
        numCapacity->Size = Drawing::Size(175, 25);
        this->Controls->Add(numCapacity);

        // Thu
        lblDayOfWeek = gcnew Label();
        lblDayOfWeek->Text = L"Thu hoc:";
        lblDayOfWeek->Location = Point(20, 200);
        lblDayOfWeek->Size = Drawing::Size(80, 25);
        this->Controls->Add(lblDayOfWeek);

        cboDayOfWeek = gcnew ComboBox();
        cboDayOfWeek->DropDownStyle = ComboBoxStyle::DropDownList;
        cboDayOfWeek->Items->AddRange(gcnew cli::array<Object^> {
            L"Thu 2", L"Thu 3", L"Thu 4", L"Thu 5", L"Thu 6", L"Thu 7", L"Chu nhat"
        });
        cboDayOfWeek->SelectedIndex = 0;
        cboDayOfWeek->Location = Point(105, 197);
        cboDayOfWeek->Size = Drawing::Size(175, 25);
        this->Controls->Add(cboDayOfWeek);

        // Tiet bat dau & So tiet
        lblStartPeriod = gcnew Label();
        lblStartPeriod->Text = L"Tiet bat dau:";
        lblStartPeriod->Location = Point(20, 235);
        lblStartPeriod->Size = Drawing::Size(80, 25);
        this->Controls->Add(lblStartPeriod);

        numStartPeriod = gcnew NumericUpDown();
        numStartPeriod->Minimum = 1;
        numStartPeriod->Maximum = 12;
        numStartPeriod->Value = 1;
        numStartPeriod->Location = Point(105, 232);
        numStartPeriod->Size = Drawing::Size(175, 25);
        this->Controls->Add(numStartPeriod);

        lblNumPeriods = gcnew Label();
        lblNumPeriods->Text = L"So tiet:";
        lblNumPeriods->Location = Point(20, 270);
        lblNumPeriods->Size = Drawing::Size(80, 25);
        this->Controls->Add(lblNumPeriods);

        numPeriods = gcnew NumericUpDown();
        numPeriods->Minimum = 1;
        numPeriods->Maximum = 6;
        numPeriods->Value = 3;
        numPeriods->Location = Point(105, 267);
        numPeriods->Size = Drawing::Size(175, 25);
        this->Controls->Add(numPeriods);

        // Trang thai mo lop
        chkIsOpen = gcnew CheckBox();
        chkIsOpen->Text = L"Dang mo dang ky";
        chkIsOpen->Checked = true;
        chkIsOpen->Location = Point(105, 302);
        chkIsOpen->Size = Drawing::Size(175, 25);
        this->Controls->Add(chkIsOpen);

        // Nut Them
        btnAdd = gcnew Button();
        btnAdd->Text = L"Them";
        btnAdd->BackColor = Color::FromArgb(40, 167, 69);
        btnAdd->ForeColor = Color::White;
        btnAdd->FlatStyle = FlatStyle::Flat;
        btnAdd->Location = Point(20, 340);
        btnAdd->Size = Drawing::Size(80, 32);
        btnAdd->Click += gcnew EventHandler(this, &CourseSectionForm::btnAdd_Click);
        this->Controls->Add(btnAdd);

        // Nut Sua
        btnUpdate = gcnew Button();
        btnUpdate->Text = L"Sua";
        btnUpdate->BackColor = Color::FromArgb(0, 123, 255);
        btnUpdate->ForeColor = Color::White;
        btnUpdate->FlatStyle = FlatStyle::Flat;
        btnUpdate->Location = Point(110, 340);
        btnUpdate->Size = Drawing::Size(80, 32);
        btnUpdate->Click += gcnew EventHandler(this, &CourseSectionForm::btnUpdate_Click);
        this->Controls->Add(btnUpdate);

        // Nut Xoa
        btnDelete = gcnew Button();
        btnDelete->Text = L"Xoa";
        btnDelete->BackColor = Color::FromArgb(220, 53, 69);
        btnDelete->ForeColor = Color::White;
        btnDelete->FlatStyle = FlatStyle::Flat;
        btnDelete->Location = Point(200, 340);
        btnDelete->Size = Drawing::Size(80, 32);
        btnDelete->Click += gcnew EventHandler(this, &CourseSectionForm::btnDelete_Click);
        this->Controls->Add(btnDelete);

        // Nut Dong / Mo
        btnToggleOpen = gcnew Button();
        btnToggleOpen->Text = L"Dong/Mo lop";
        btnToggleOpen->BackColor = Color::FromArgb(255, 193, 7);
        btnToggleOpen->ForeColor = Color::Black;
        btnToggleOpen->FlatStyle = FlatStyle::Flat;
        btnToggleOpen->Location = Point(20, 385);
        btnToggleOpen->Size = Drawing::Size(125, 32);
        btnToggleOpen->Click += gcnew EventHandler(this, &CourseSectionForm::btnToggleOpen_Click);
        this->Controls->Add(btnToggleOpen);

        // Nut Sap xep
        btnSort = gcnew Button();
        btnSort->Text = L"Sap xep ten";
        btnSort->BackColor = Color::FromArgb(111, 66, 193);
        btnSort->ForeColor = Color::White;
        btnSort->FlatStyle = FlatStyle::Flat;
        btnSort->Location = Point(155, 385);
        btnSort->Size = Drawing::Size(125, 32);
        btnSort->Click += gcnew EventHandler(this, &CourseSectionForm::btnSort_Click);
        this->Controls->Add(btnSort);

        // Nut Lam moi
        btnClear = gcnew Button();
        btnClear->Text = L"Lam moi";
        btnClear->BackColor = Color::FromArgb(108, 117, 125);
        btnClear->ForeColor = Color::White;
        btnClear->FlatStyle = FlatStyle::Flat;
        btnClear->Location = Point(20, 430);
        btnClear->Size = Drawing::Size(125, 32);
        btnClear->Click += gcnew EventHandler(this, &CourseSectionForm::btnClear_Click);
        this->Controls->Add(btnClear);

        // Nut Luu File
        btnSave = gcnew Button();
        btnSave->Text = L"Luu File";
        btnSave->BackColor = Color::FromArgb(23, 162, 184);
        btnSave->ForeColor = Color::White;
        btnSave->FlatStyle = FlatStyle::Flat;
        btnSave->Location = Point(155, 430);
        btnSave->Size = Drawing::Size(125, 32);
        btnSave->Click += gcnew EventHandler(this, &CourseSectionForm::btnSave_Click);
        this->Controls->Add(btnSave);

        // DataGridView
        dgvSections = gcnew DataGridView();
        dgvSections->Location = Point(300, 57);
        dgvSections->Size = Drawing::Size(530, 480);
        dgvSections->ReadOnly = true;
        dgvSections->AllowUserToAddRows = false;
        dgvSections->SelectionMode = DataGridViewSelectionMode::FullRowSelect;
        dgvSections->MultiSelect = false;
        dgvSections->BackgroundColor = Color::White;
        dgvSections->RowHeadersVisible = false;
        dgvSections->AutoSizeColumnsMode = DataGridViewAutoSizeColumnsMode::Fill;

        dgvSections->Columns->Add(L"SectionId", L"Ma lop");
        dgvSections->Columns->Add(L"CourseId", L"Ma mon");
        dgvSections->Columns->Add(L"SectionName", L"Ten lop");
        dgvSections->Columns->Add(L"Enrolled", L"Si so");
        dgvSections->Columns->Add(L"Schedule", L"Lich hoc");
        dgvSections->Columns->Add(L"Status", L"Trang thai");

        dgvSections->Columns[0]->Width = 65;
        dgvSections->Columns[1]->Width = 70;
        dgvSections->Columns[2]->Width = 140;
        dgvSections->Columns[3]->Width = 65;
        dgvSections->Columns[4]->Width = 100;
        dgvSections->Columns[5]->Width = 75;

        dgvSections->CellClick += gcnew DataGridViewCellEventHandler(this, &CourseSectionForm::dgvSections_CellClick);
        this->Controls->Add(dgvSections);
    }

    void LoadCourseComboBox()
    {
        cboCourseId->Items->Clear();
        if (courses != nullptr)
        {
            CourseNode *c = courses->head;
            while (c != nullptr)
            {
                cboCourseId->Items->Add(FormUtils::ToClrString(c->data.courseId));
                c = c->next;
            }
        }
        if (cboCourseId->Items->Count > 0)
            cboCourseId->SelectedIndex = 0;
    }

    void LoadSectionList()
    {
        dgvSections->Rows->Clear();
        if (sections == nullptr) return;

        SectionNode *curr = sections->head;
        while (curr != nullptr)
        {
            String ^sched = String::Format(L"T{0}, t{1}-{2}",
                curr->data.dayOfWeek,
                curr->data.startPeriod,
                curr->data.startPeriod + curr->data.numPeriods - 1
            );
            String ^enrolledStr = String::Format(L"{0}/{1}", curr->data.currentEnrolled, curr->data.maxCapacity);
            String ^statusStr = curr->data.isOpen ? L"Mo" : L"Dong";

            dgvSections->Rows->Add(
                FormUtils::ToClrString(curr->data.sectionId),
                FormUtils::ToClrString(curr->data.courseId),
                FormUtils::ToClrString(curr->data.sectionName),
                enrolledStr,
                sched,
                statusStr
            );
            curr = curr->next;
        }
    }

    void dgvSections_CellClick(Object ^sender, DataGridViewCellEventArgs ^e)
    {
        if (e->RowIndex >= 0 && e->RowIndex < dgvSections->Rows->Count)
        {
            DataGridViewRow ^row = dgvSections->Rows[e->RowIndex];
            txtSectionId->Text = row->Cells[L"SectionId"]->Value->ToString();
            txtSectionName->Text = row->Cells[L"SectionName"]->Value->ToString();

            String ^cId = row->Cells[L"CourseId"]->Value->ToString();
            int idx = cboCourseId->FindStringExact(cId);
            if (idx >= 0) cboCourseId->SelectedIndex = idx;

            // Tim node that de nap dung so lieu
            std::string secId = FormUtils::ToStdString(txtSectionId->Text);
            SectionNode *node = findSectionById(*sections, secId);
            if (node != nullptr)
            {
                numCapacity->Value = node->data.maxCapacity;
                int dayIdx = node->data.dayOfWeek - 2;
                if (dayIdx >= 0 && dayIdx < cboDayOfWeek->Items->Count)
                    cboDayOfWeek->SelectedIndex = dayIdx;

                numStartPeriod->Value = node->data.startPeriod;
                numPeriods->Value = node->data.numPeriods;
                chkIsOpen->Checked = node->data.isOpen;
            }
        }
    }

    void btnAdd_Click(Object ^sender, EventArgs ^e)
    {
        if (cboCourseId->SelectedIndex < 0)
        {
            MessageBox::Show(L"Vui long chon mon hoc truoc!", L"Loi", MessageBoxButtons::OK, MessageBoxIcon::Warning);
            return;
        }

        CourseSection sec;
        sec.sectionId = FormUtils::ToStdString(txtSectionId->Text);
        sec.courseId = FormUtils::ToStdString(cboCourseId->Text);
        sec.sectionName = FormUtils::ToStdString(txtSectionName->Text);
        sec.maxCapacity = (int)numCapacity->Value;
        sec.currentEnrolled = 0;
        sec.dayOfWeek = cboDayOfWeek->SelectedIndex + 2;
        sec.startPeriod = (int)numStartPeriod->Value;
        sec.numPeriods = (int)numPeriods->Value;
        sec.isOpen = chkIsOpen->Checked;

        if (addSectionWithCheck(*courses, *sections, sec))
        {
            MessageBox::Show(L"Them lop hoc phan thanh cong!", L"Thong bao", MessageBoxButtons::OK, MessageBoxIcon::Information);
            LoadSectionList();
            btnClear_Click(sender, e);
        }
        else
        {
            MessageBox::Show(L"Ma lop da ton tai hoac mon hoc khong hop le!", L"Loi", MessageBoxButtons::OK, MessageBoxIcon::Warning);
        }
    }

    void btnUpdate_Click(Object ^sender, EventArgs ^e)
    {
        std::string secId = FormUtils::ToStdString(txtSectionId->Text);
        SectionNode *node = findSectionById(*sections, secId);
        if (node == nullptr)
        {
            MessageBox::Show(L"Khong tim thay lop hoc phan de sua!", L"Loi", MessageBoxButtons::OK, MessageBoxIcon::Warning);
            return;
        }

        CourseSection sec = node->data;
        sec.sectionName = FormUtils::ToStdString(txtSectionName->Text);
        sec.maxCapacity = (int)numCapacity->Value;
        sec.dayOfWeek = cboDayOfWeek->SelectedIndex + 2;
        sec.startPeriod = (int)numStartPeriod->Value;
        sec.numPeriods = (int)numPeriods->Value;
        sec.isOpen = chkIsOpen->Checked;

        if (updateSectionInfo(*sections, sec))
        {
            MessageBox::Show(L"Cap nhat lop hoc phan thanh cong!", L"Thong bao", MessageBoxButtons::OK, MessageBoxIcon::Information);
            LoadSectionList();
        }
        else
        {
            MessageBox::Show(L"Cap nhat that bai!", L"Loi", MessageBoxButtons::OK, MessageBoxIcon::Warning);
        }
    }

    void btnDelete_Click(Object ^sender, EventArgs ^e)
    {
        std::string secId = FormUtils::ToStdString(txtSectionId->Text);
        if (secId.empty())
        {
            MessageBox::Show(L"Vui long chon lop hoc phan can xoa!", L"Loi", MessageBoxButtons::OK, MessageBoxIcon::Warning);
            return;
        }

        if (MessageBox::Show(L"Ban co chac muon xoa lop: " + txtSectionId->Text + L"?",
                             L"Xac nhan xoa", MessageBoxButtons::YesNo, MessageBoxIcon::Question) == System::Windows::Forms::DialogResult::Yes)
        {
            if (removeSection(*sections, secId))
            {
                MessageBox::Show(L"Xoa lop hoc phan thanh cong!", L"Thong bao", MessageBoxButtons::OK, MessageBoxIcon::Information);
                LoadSectionList();
                btnClear_Click(sender, e);
            }
            else
            {
                MessageBox::Show(L"Khong the xoa lop hoc phan vi da co sinh vien dang ky hoac khong tim thay!", L"Loi", MessageBoxButtons::OK, MessageBoxIcon::Warning);
            }
        }
    }

    void btnToggleOpen_Click(Object ^sender, EventArgs ^e)
    {
        std::string secId = FormUtils::ToStdString(txtSectionId->Text);
        SectionNode *node = findSectionById(*sections, secId);
        if (node == nullptr)
        {
            MessageBox::Show(L"Vui long chon lop hoc phan!", L"Loi", MessageBoxButtons::OK, MessageBoxIcon::Warning);
            return;
        }

        bool newStatus = !node->data.isOpen;
        setSectionStatus(*sections, secId, newStatus);
        chkIsOpen->Checked = newStatus;
        LoadSectionList();
        MessageBox::Show(String::Format(L"Da chuyen trang thai lop sang: {0}", newStatus ? L"MO DANG KY" : L"DONG"),
                         L"Thong bao", MessageBoxButtons::OK, MessageBoxIcon::Information);
    }

    void btnSort_Click(Object ^sender, EventArgs ^e)
    {
        selectionSortSectionsByName(*sections);
        LoadSectionList();
        MessageBox::Show(L"Da sap xep danh sach lop theo ten (Selection Sort)!", L"Thong bao", MessageBoxButtons::OK, MessageBoxIcon::Information);
    }

    void btnClear_Click(Object ^sender, EventArgs ^e)
    {
        txtSectionId->Clear();
        txtSectionName->Clear();
        numCapacity->Value = 40;
        cboDayOfWeek->SelectedIndex = 0;
        numStartPeriod->Value = 1;
        numPeriods->Value = 3;
        chkIsOpen->Checked = true;
        txtSectionId->Focus();
    }

    void btnSave_Click(Object ^sender, EventArgs ^e)
    {
        if (saveSectionsToFile(*sections, "Data/classes.txt"))
        {
            MessageBox::Show(L"Da luu danh sach lop hoc phan vao Data/classes.txt!", L"Luu File", MessageBoxButtons::OK, MessageBoxIcon::Information);
        }
        else
        {
            MessageBox::Show(L"Luu file that bai!", L"Loi", MessageBoxButtons::OK, MessageBoxIcon::Error);
        }
    }
};
