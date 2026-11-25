#pragma once
#include "../DataStructures/HashTable.h"
#include <string>
#include <fstream>
using namespace std;

// ============================================================
//  TV1 - StudentManager: Quản lý sinh viên
//  Dùng struct + HashTable (Separate Chaining)
// ============================================================

enum StudentResult
{
    STUDENT_SUCCESS,
    STUDENT_INVALID_MSSV,
    STUDENT_INVALID_NAME,
    STUDENT_INVALID_YEAR,
    STUDENT_DUPLICATE,
    STUDENT_NOT_FOUND_ERR,
    STUDENT_FAILED
};

// Lấy thông điệp mô tả kết quả xử lý
string getStudentResultString(StudentResult res);

// ---------- Validation ----------
bool isValidMSSV(const string &mssv);   // MSSV: đúng 8 chữ số
bool isValidName(const string &name);   // Không rỗng, chỉ chữ + khoảng trắng (hỗ trợ UTF-8)
bool isValidYear(int year);             // Năm học hợp lệ: 1..6

// ---------- CRUD ----------
StudentResult addStudent(HashTable &ht, const string &mssv, const string &name, int year);
StudentResult updateStudent(HashTable &ht, const string &mssv, const string &newName, int newYear);
StudentResult removeStudent(HashTable &ht, const string &mssv);
void findStudent(HashTable &ht, const string &mssv);
void listAllStudents(HashTable &ht);

// ---------- File I/O ----------
// Format mỗi dòng: MSSV|HoTen|NamHoc
bool loadStudentsFromFile(HashTable &ht, const string &filename);
bool saveStudentsToFile(HashTable &ht, const string &filename);

// ---------- Sinh dữ liệu lớn ----------
void generateLargeData(HashTable &ht, int count);
