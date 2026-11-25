#pragma once

#include "FormHelper.h"
#include "../DataStructures/HashTable.h"
#include "../DataStructures/CourseSectionList.h"

using namespace System;
using namespace System::Windows::Forms;
using namespace System::Drawing;

public ref class StatisticsForm : public Form
{
private:
    HashTable *students;
    CourseSectionList *sections;

    Label ^lblTitle;
    Label ^lblSectionsTitle;
    Label ^lblDetailTitle;

    DataGridView ^dgvSectionStats;
    DataGridView ^dgvEnrolledStudents;
    ListBox ^lstSeniorQueue;
    ListBox ^lstNormalQueue;

    Label ^lblEnrolled;
    Label ^lblSeniorQueue;
    Label ^lblNormalQueue;

public:
    StatisticsForm(HashTable *st, CourseSectionList *sec)
    {
        students = st;
        sections = sec;
        InitializeComponent();
        LoadStatistics();
    }

private:
    void InitializeComponent()
    {
        this->Text = L"Thong Ke Lop & Hang Doi Cho (Queue)";
        this->Size = System::Drawing::Size(960, 620);
        this->StartPosition = FormStartPosition::CenterScreen;
        this->BackColor = Color::FromArgb(245, 247, 250);
        this->Font = gcnew Drawing::Font(L"Segoe UI", 9.5f);

        lblTitle = gcnew Label();
        lblTitle->Text = L"THONG KE LOP HOC PHAN & HANG DOI UU TIEN";
        lblTitle->Font = gcnew Drawing::Font(L"Segoe UI", 16.0f, FontStyle::Bold);
        lblTitle->ForeColor = Color::FromArgb(33, 37, 41);
        lblTitle->Location = Point(20, 15);
        lblTitle->Size = Drawing::Size(600, 35);
        this->Controls->Add(lblTitle);

        lblSectionsTitle = gcnew Label();
        lblSectionsTitle->Text = L"DANH SACH LOP HOC PHAN (Chon lop de xem chi tiet hang doi):";
        lblSectionsTitle->Font = gcnew Drawing::Font(L"Segoe UI", 10.0f, FontStyle::Bold);
        lblSectionsTitle->Location = Point(20, 55);
        lblSectionsTitle->Size = Drawing::Size(450, 25);
        this->Controls->Add(lblSectionsTitle);

        // Bang thong ke cac lop
        dgvSectionStats = gcnew DataGridView();
        dgvSectionStats->Location = Point(20, 85);
        dgvSectionStats->Size = Drawing::Size(460, 470);
        dgvSectionStats->ReadOnly = true;
        dgvSectionStats->AllowUserToAddRows = false;
        dgvSectionStats->SelectionMode = DataGridViewSelectionMode::FullRowSelect;
        dgvSectionStats->MultiSelect = false;
        dgvSectionStats->BackgroundColor = Color::White;
        dgvSectionStats->RowHeadersVisible = false;
        dgvSectionStats->AutoSizeColumnsMode = DataGridViewAutoSizeColumnsMode::Fill;

        dgvSectionStats->Columns->Add(L"SectionId", L"Ma lop");
        dgvSectionStats->Columns->Add(L"SectionName", L"Ten lop");
        dgvSectionStats->Columns->Add(L"Enrolled", L"Da DK");
        dgvSectionStats->Columns->Add(L"SeniorWait", L"Cho N.Cuoi");
        dgvSectionStats->Columns->Add(L"NormalWait", L"Cho thuong");

        dgvSectionStats->Columns[0]->Width = 65;
        dgvSectionStats->Columns[1]->Width = 175;
        dgvSectionStats->Columns[2]->Width = 70;
        dgvSectionStats->Columns[3]->Width = 75;
        dgvSectionStats->Columns[4]->Width = 75;

        dgvSectionStats->CellClick += gcnew DataGridViewCellEventHandler(this, &StatisticsForm::dgvSectionStats_CellClick);
        this->Controls->Add(dgvSectionStats);

        // Bang chi tiet ben phai
        lblEnrolled = gcnew Label();
        lblEnrolled->Text = L"Sinh vien da dang ky chinh thuc:";
        lblEnrolled->Font = gcnew Drawing::Font(L"Segoe UI", 9.5f, FontStyle::Bold);
        lblEnrolled->Location = Point(500, 55);
        lblEnrolled->Size = Drawing::Size(300, 25);
        this->Controls->Add(lblEnrolled);

        dgvEnrolledStudents = gcnew DataGridView();
        dgvEnrolledStudents->Location = Point(500, 85);
        dgvEnrolledStudents->Size = Drawing::Size(425, 230);
        dgvEnrolledStudents->ReadOnly = true;
        dgvEnrolledStudents->AllowUserToAddRows = false;
        dgvEnrolledStudents->SelectionMode = DataGridViewSelectionMode::FullRowSelect;
        dgvEnrolledStudents->BackgroundColor = Color::White;
        dgvEnrolledStudents->RowHeadersVisible = false;
        dgvEnrolledStudents->AutoSizeColumnsMode = DataGridViewAutoSizeColumnsMode::Fill;

        dgvEnrolledStudents->Columns->Add(L"STT", L"STT");
        dgvEnrolledStudents->Columns->Add(L"MSSV", L"MSSV");
        dgvEnrolledStudents->Columns->Add(L"FullName", L"Ho va ten");
        dgvEnrolledStudents->Columns->Add(L"Time", L"Thoi gian DK");

        dgvEnrolledStudents->Columns[0]->Width = 40;
        dgvEnrolledStudents->Columns[1]->Width = 85;
        dgvEnrolledStudents->Columns[2]->Width = 150;
        dgvEnrolledStudents->Columns[3]->Width = 150;
        this->Controls->Add(dgvEnrolledStudents);

        // Hang doi nam cuoi
        lblSeniorQueue = gcnew Label();
        lblSeniorQueue->Text = L"Hang doi uu tien (Nam 4 - Senior Queue):";
        lblSeniorQueue->Font = gcnew Drawing::Font(L"Segoe UI", 9.5f, FontStyle::Bold);
        lblSeniorQueue->ForeColor = Color::FromArgb(220, 53, 69);
        lblSeniorQueue->Location = Point(500, 325);
        lblSeniorQueue->Size = Drawing::Size(425, 25);
        this->Controls->Add(lblSeniorQueue);

        lstSeniorQueue = gcnew ListBox();
        lstSeniorQueue->Location = Point(500, 350);
        lstSeniorQueue->Size = Drawing::Size(425, 90);
        this->Controls->Add(lstSeniorQueue);

        // Hang doi thuong
        lblNormalQueue = gcnew Label();
        lblNormalQueue->Text = L"Hang doi thuong (Normal Queue):";
        lblNormalQueue->Font = gcnew Drawing::Font(L"Segoe UI", 9.5f, FontStyle::Bold);
        lblNormalQueue->ForeColor = Color::FromArgb(0, 102, 204);
        lblNormalQueue->Location = Point(500, 445);
        lblNormalQueue->Size = Drawing::Size(425, 25);
        this->Controls->Add(lblNormalQueue);

        lstNormalQueue = gcnew ListBox();
        lstNormalQueue->Location = Point(500, 470);
        lstNormalQueue->Size = Drawing::Size(425, 85);
        this->Controls->Add(lstNormalQueue);
    }

    int CountQueue(Queue &q)
    {
        int cnt = 0;
        WaitNode *p = q.front;
        while (p != nullptr)
        {
            cnt++;
            p = p->next;
        }
        return cnt;
    }

    void LoadStatistics()
    {
        dgvSectionStats->Rows->Clear();
        if (sections == nullptr) return;

        SectionNode *curr = sections->head;
        while (curr != nullptr)
        {
            int seniorCnt = CountQueue(curr->seniorQueue);
            int normalCnt = CountQueue(curr->normalQueue);

            dgvSectionStats->Rows->Add(
                FormUtils::ToClrString(curr->data.sectionId),
                FormUtils::ToClrString(curr->data.sectionName),
                String::Format(L"{0}/{1}", curr->data.currentEnrolled, curr->data.maxCapacity),
                seniorCnt.ToString(),
                normalCnt.ToString()
            );
            curr = curr->next;
        }

        if (dgvSectionStats->Rows->Count > 0)
        {
            LoadSectionDetail(FormUtils::ToStdString(dgvSectionStats->Rows[0]->Cells[L"SectionId"]->Value->ToString()));
        }
    }

    void LoadSectionDetail(const std::string &sectionId)
    {
        dgvEnrolledStudents->Rows->Clear();
        lstSeniorQueue->Items->Clear();
        lstNormalQueue->Items->Clear();

        SectionNode *sec = findSectionById(*sections, sectionId);
        if (sec == nullptr) return;

        // Sinh vien da dang ky
        int stt = 1;
        RegistrationNode *r = sec->registrations.head;
        while (r != nullptr)
        {
            StudentNode *st = searchStudent(*students, r->data.MSSV);
            String ^name = (st != nullptr) ? FormUtils::ToClrString(st->data.FullName) : L"(Chua ro)";

            dgvEnrolledStudents->Rows->Add(
                stt++,
                FormUtils::ToClrString(r->data.MSSV),
                name,
                FormUtils::ToClrString(r->data.registrationTime)
            );
            r = r->next;
        }

        // Hang doi nam cuoi
        int pos = 1;
        WaitNode *sNode = sec->seniorQueue.front;
        while (sNode != nullptr)
        {
            StudentNode *st = searchStudent(*students, sNode->MSSV);
            String ^name = (st != nullptr) ? FormUtils::ToClrString(st->data.FullName) : L"";
            lstSeniorQueue->Items->Add(String::Format(L"#{0}: {1} - {2}", pos++, FormUtils::ToClrString(sNode->MSSV), name));
            sNode = sNode->next;
        }
        if (pos == 1) lstSeniorQueue->Items->Add(L"(Hang doi trong)");

        // Hang doi thuong
        pos = 1;
        WaitNode *nNode = sec->normalQueue.front;
        while (nNode != nullptr)
        {
            StudentNode *st = searchStudent(*students, nNode->MSSV);
            String ^name = (st != nullptr) ? FormUtils::ToClrString(st->data.FullName) : L"";
            lstNormalQueue->Items->Add(String::Format(L"#{0}: {1} - {2}", pos++, FormUtils::ToClrString(nNode->MSSV), name));
            nNode = nNode->next;
        }
        if (pos == 1) lstNormalQueue->Items->Add(L"(Hang doi trong)");
    }

    void dgvSectionStats_CellClick(Object ^sender, DataGridViewCellEventArgs ^e)
    {
        if (e->RowIndex >= 0 && e->RowIndex < dgvSectionStats->Rows->Count)
        {
            std::string secId = FormUtils::ToStdString(dgvSectionStats->Rows[e->RowIndex]->Cells[L"SectionId"]->Value->ToString());
            LoadSectionDetail(secId);
        }
    }
};
