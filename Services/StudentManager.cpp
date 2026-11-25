#include "StudentManager.h"
#include <iostream>
#include <iomanip>
#include <sstream>
#include <cctype>
using namespace std;

string getStudentResultString(StudentResult res)
{
    switch (res)
    {
    case STUDENT_SUCCESS:
        return "Thao tac thanh cong!";
    case STUDENT_INVALID_MSSV:
        return "MSSV phai co dung 8 chu so!";
    case STUDENT_INVALID_NAME:
        return "Ho ten khong hop le (khong duoc rong, chi chua chu va khoang trang)!";
    case STUDENT_INVALID_YEAR:
        return "Nam hoc phai tu 1 den 6!";
    case STUDENT_DUPLICATE:
        return "MSSV da ton tai trong he thong!";
    case STUDENT_NOT_FOUND_ERR:
        return "Khong tim thay sinh vien!";
    default:
        return "Co loi xay ra!";
    }
}

// ============================================================
//  Validation
// ============================================================

bool isValidMSSV(const string &mssv)
{
    if (mssv.length() != 8)
        return false;
    for (char c : mssv)
        if (!isdigit(static_cast<unsigned char>(c)))
            return false;
    return true;
}

bool isValidName(const string &name)
{
    if (name.empty())
        return false;
    // Hỗ trợ UTF-8: cho phép byte >= 0x80 (multi-byte)
    for (unsigned char c : name)
    {
        if (c >= 128)
            continue; // UTF-8 multi-byte
        if (!isalpha(c) && !isspace(c))
            return false;
    }
    return true;
}

bool isValidYear(int year)
{
    return (year >= 1 && year <= 4);
}

// ============================================================
//  CRUD
// ============================================================

StudentResult addStudent(HashTable &ht, const string &mssv, const string &name, int year)
{
    if (!isValidMSSV(mssv))
        return STUDENT_INVALID_MSSV;
    if (!isValidName(name))
        return STUDENT_INVALID_NAME;
    if (!isValidYear(year))
        return STUDENT_INVALID_YEAR;
    if (IsDuplicate(ht, mssv))
        return STUDENT_DUPLICATE;

    Student s;
    s.MSSV = mssv;
    s.FullName = name;
    s.SchoolYears = year;
    insert(ht, s);
    return STUDENT_SUCCESS;
}

StudentResult updateStudent(HashTable &ht, const string &mssv, const string &newName, int newYear)
{
    StudentNode *node = searchStudent(ht, mssv);
    if (node == nullptr)
        return STUDENT_NOT_FOUND_ERR;
    if (!isValidName(newName))
        return STUDENT_INVALID_NAME;
    if (!isValidYear(newYear))
        return STUDENT_INVALID_YEAR;

    node->data.FullName = newName;
    node->data.SchoolYears = newYear;
    return STUDENT_SUCCESS;
}

StudentResult removeStudent(HashTable &ht, const string &mssv)
{
    if (!isValidMSSV(mssv))
        return STUDENT_INVALID_MSSV;
    if (deleteStudent(ht, mssv))
        return STUDENT_SUCCESS;
    else
        return STUDENT_NOT_FOUND_ERR;
}

void findStudent(HashTable &ht, const string &mssv)
{
    StudentNode *node = searchStudent(ht, mssv);
    if (node == nullptr)
    {
        cout << "\n[Thong bao] Khong tim thay sinh vien co MSSV: " << mssv << "\n";
        return;
    }
    cout << "\n========== THONG TIN SINH VIEN ==========\n";
    cout << left
         << setw(12) << "MSSV"
         << setw(30) << "Ho va ten"
         << setw(10) << "Nam hoc" << "\n";
    cout << string(52, '-') << "\n";
    cout << left
         << setw(12) << node->data.MSSV
         << setw(30) << node->data.FullName
         << setw(10) << node->data.SchoolYears << "\n";
    cout << string(52, '=') << "\n";
}

void listAllStudents(HashTable &ht)
{
    cout << "\n========== DANH SACH SINH VIEN ==========\n";
    cout << left
         << setw(5) << "STT"
         << setw(12) << "MSSV"
         << setw(30) << "Ho va ten"
         << setw(10) << "Nam hoc" << "\n";
    cout << string(57, '-') << "\n";

    int count = 0;
    for (int i = 0; i < ht.capacity; i++)
    {
        StudentNode *p = ht.buckets[i];
        while (p != nullptr)
        {
            count++;
            cout << left
                 << setw(5) << count
                 << setw(12) << p->data.MSSV
                 << setw(30) << p->data.FullName
                 << setw(10) << p->data.SchoolYears << "\n";
            p = p->next;
        }
    }

    if (count == 0)
        cout << "   (Chua co sinh vien nao trong he thong)\n";

    cout << string(57, '=') << "\n";
    cout << "Tong so: " << count << " sinh vien\n";
}

// ============================================================
//  File I/O
// ============================================================

static string trimLine(const string &s)
{
    string result = s;
    while (!result.empty() && (result.back() == '\r' || result.back() == '\n' || result.back() == ' '))
        result.pop_back();
    return result;
}

bool loadStudentsFromFile(HashTable &ht, const string &filename)
{
    ifstream fin(filename);
    if (!fin.is_open())
    {
        return false;
    }

    string line;
    while (getline(fin, line))
    {
        line = trimLine(line);
        if (line.empty())
            continue;

        size_t pos1 = line.find('|');
        if (pos1 == string::npos)
            continue;

        size_t pos2 = line.find('|', pos1 + 1);
        if (pos2 == string::npos)
            continue;

        string mssv = line.substr(0, pos1);
        string fullName = line.substr(pos1 + 1, pos2 - pos1 - 1);
        string yearStr = line.substr(pos2 + 1);

        int year = 0;
        bool validYear = true;
        for (char c : yearStr)
            if (!isdigit(static_cast<unsigned char>(c)))
            {
                validYear = false;
                break;
            }
        if (!validYear || yearStr.empty())
            continue;

        year = stoi(yearStr);
        if (!isValidMSSV(mssv) || fullName.empty() || !isValidYear(year))
            continue;

        if (!IsDuplicate(ht, mssv))
        {
            Student s;
            s.MSSV = mssv;
            s.FullName = fullName;
            s.SchoolYears = year;
            insert(ht, s);
        }
    }
    fin.close();
    return true;
}

bool saveStudentsToFile(HashTable &ht, const string &filename)
{
    ofstream fout(filename);
    if (!fout.is_open())
    {
        return false;
    }

    for (int i = 0; i < ht.capacity; i++)
    {
        StudentNode *p = ht.buckets[i];
        while (p != nullptr)
        {
            fout << p->data.MSSV << "|"
                 << p->data.FullName << "|"
                 << p->data.SchoolYears << "\n";
            p = p->next;
        }
    }
    fout.close();
    return true;
}

// ============================================================
//  Sinh dữ liệu lớn (để kiểm thử Hash Table)
// ============================================================

void generateLargeData(HashTable &ht, int count)
{
    for (int i = 1; i <= count; i++)
    {
        ostringstream mssvStream;
        int mssvNum = 20000000 + i;
        mssvStream << mssvNum;
        string mssv = mssvStream.str();

        ostringstream nameStream;
        nameStream << "Sinh Vien " << i;
        string name = nameStream.str();

        int year = (i % 4) + 1;

        if (!IsDuplicate(ht, mssv))
        {
            Student s;
            s.MSSV = mssv;
            s.FullName = name;
            s.SchoolYears = year;
            insert(ht, s);
        }
    }
}
