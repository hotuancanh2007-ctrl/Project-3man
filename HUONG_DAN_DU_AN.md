# HƯỚNG DẪN HỆ THỐNG ĐĂNG KÝ HỌC PHẦN (C++/CLI WINDOWS FORMS)
**Dự án 3 thành viên (TV1, TV2, TV3) - Đồ Án Cấu Trúc Dữ Liệu & Giải Thuật**

---

## 1. CÁC LỖI ĐÃ ĐƯỢC PHÁT HIỆN VÀ SỬA TRIỆT ĐỂ

1. **`DataStructures/Queue.cpp`**:
   - Hàm `bool getFront(Queue &q, string &result)` có câu lệnh `return;` rỗng gây lỗi biên dịch nghiêm trọng (`error: return-statement with no value, in function returning 'bool'`).
   - *Đã sửa*: Đổi thành `return false;`.

2. **`DataStructures/CompletedCourseList.h`**:
   - Dòng `#include "CompletedCourse.h"` sai đường dẫn tương đối (không tìm thấy file).
   - *Đã sửa*: Đổi thành `#include "../Models/CompletedCourse.h"`.

3. **`Services/CompletedCourseService.h`**:
   - Dòng `#include "CompletedCourseList.h"` sai đường dẫn tương đối.
   - *Đã sửa*: Đổi thành `#include "../DataStructures/CompletedCourseList.h"`.

4. **`DataStructures/RegistrationList.cpp`**:
   - Sử dụng `time(nullptr)` và `ctime(&now)` nhưng thiếu thư viện `#include <ctime>`.
   - *Đã sửa*: Bổ sung `#include <ctime>` và xử lý cắt bỏ ký tự xuống dòng `\n` của `ctime`.

5. **`Services/RegistrationService.cpp`**:
   - Hàm `checkPrerequisite(...)` bị comment out dù có khai báo trong `.h`, dẫn đến lỗi unresolved symbol / linker error khi gọi.
   - *Đã sửa*: Viết cài đặt hoàn chỉnh cho `checkPrerequisite`.
   - Biến `waitingMSSV` bị khai báo lặp (shadowing) trong các vòng lặp hàng đợi gây warning. Đã chuẩn hóa lại.

6. **Xung đột tên Enum giữa các module**:
   - `StudentResult` và `RegistrationResult` cùng định nghĩa tên giá trị `STUDENT_NOT_FOUND` trong global namespace gây xung đột.
   - *Đã sửa*: Đổi trong `StudentResult` thành `STUDENT_NOT_FOUND_ERR` để tránh trùng lặp.

7. **Cảnh báo ép kiểu / Signedness**:
   - Đã xử lý toàn bộ các warning so sánh kiểu signed/unsigned trong `HashTable.cpp`, `StudentManager.cpp`, `CourseService.cpp`.

---

## 2. ĐỒNG BỘ HÓA CODE VÀ KIẾN TRÚC PHẦN MỀM

- **Tách bạch 3 tầng rõ ràng**:
  1. `Models/`: Định nghĩa các cấu trúc dữ liệu cơ sở (`Student`, `Course`, `CourseSection`, `Registration`, `CompletedCourse`).
  2. `DataStructures/` & `Services/`: Chứa các giải thuật cấu trúc dữ liệu (Bảng băm, Danh sách liên kết đơn, Hàng đợi FIFO/Ưu tiên, Selection Sort, File I/O).
  3. `Forms/`: Tầng giao diện Windows Forms C++/CLI trực quan.

- **Đồng bộ mã kết quả trả về (Enum Status Code)**:
  - Trước đây `StudentManager` dùng hàm `void` và `cout` ra màn hình, khiến Windows Forms không thể biết thành công hay thất bại.
  - Đã chuẩn hóa:
    + `StudentResult`: `STUDENT_SUCCESS`, `STUDENT_INVALID_MSSV`, `STUDENT_INVALID_NAME`, `STUDENT_INVALID_YEAR`, `STUDENT_DUPLICATE`, `STUDENT_NOT_FOUND_ERR`.
    + `RegistrationResult`: `SUCCESS`, `WAITING`, `STUDENT_NOT_FOUND`, `SECTION_NOT_FOUND`, `SECTION_CLOSED`, `ALREADY_REGISTERED`, `PREREQUISITE_NOT_MET`, `SCHEDULE_CONFLICT`, `CREDIT_LIMIT_EXCEEDED`, `FAILED`.
    + `CourseService`: Trả về trạng thái boolean rõ ràng, kiểm tra ràng buộc trước khi xóa/thêm môn và lớp.

- **Dữ liệu mẫu (`Data/`)**:
  - `Data/students.txt`: 30 sinh viên mẫu các năm 1 đến 4.
  - `Data/courses.txt`: 10 môn học với cấu trúc tiên quyết logic.
  - `Data/classes.txt`: 10 lớp học phần với lịch học (Thứ, Tiết) và sĩ số.
  - `Data/completed_courses.txt`: Dữ liệu môn đã hoàn thành để test điều kiện tiên quyết.

---

## 3. HỆ THỐNG CÁC GIAO DIỆN WINDOWS FORMS (C++/CLI)

Tất cả các Form được xây dựng theo chuẩn C++/CLI dạng code-behind (tự khởi tạo controls programmatic), độc lập hoàn toàn với designer resource `.resx`, mở trong Visual Studio là biên dịch được ngay:

1. **`Form.h` (`MainForm`)**:
   - Bảng điều khiển trung tâm (Dashboard).
   - Nạp dữ liệu tự động từ `Data/` khi mở và giải phóng bộ nhớ khi đóng.
   - Các nút truy cập nhanh vào 6 phân hệ chức năng.

2. **`Forms/StudentForm.h` (TV1 - Hash Table)**:
   - DataGridView danh sách sinh viên.
   - Thêm, sửa, xóa, tìm kiếm sinh viên theo MSSV. Click vào dòng tự đổ dữ liệu lên form.
   - Lưu ra file `Data/students.txt`.

3. **`Forms/CourseForm.h` (TV2 - Course List)**:
   - Quản lý danh mục môn học: Mã môn, tên môn, số tín chỉ, môn tiên quyết.
   - Ngăn chặn xóa môn học nếu đang có lớp học phần mở.
   - Lưu ra file `Data/courses.txt`.

4. **`Forms/CourseSectionForm.h` (TV2 - Section List & Sorting)**:
   - Quản lý lớp học phần: Mã lớp, chọn môn học, tên lớp, sĩ số tối đa, thứ học (2-CN), tiết bắt đầu, số tiết, trạng thái Mở/Đóng.
   - Nút bật/tắt Đóng/Mở đăng ký lớp.
   - Nút sắp xếp lớp học phần theo tên môn (Selection Sort).
   - Lưu ra file `Data/classes.txt`.

5. **`Forms/RegistrationForm.h` (TV3 - Registration & Priority Queue)**:
   - Chọn nhanh lớp học phần từ DataGridView.
   - Kiểm tra sinh viên và hiển thị các môn đã đăng ký của sinh viên kèm tổng tín chỉ.
   - Đăng ký: Kiểm tra môn tiên quyết, trùng lịch học, giới hạn 25 tín chỉ. Nếu lớp đầy -> Tự động đưa vào hàng đợi ưu tiên (sinh viên năm 4 ưu tiên trước).
   - Hủy đăng ký: Rút khỏi lớp, tự động đẩy sinh viên đầu hàng đợi ưu tiên vào lớp nếu thỏa điều kiện.

6. **`Forms/ScheduleForm.h`**:
   - Nhập MSSV, xem toàn bộ thời khóa biểu tuần của sinh viên.
   - Hiển thị thứ, tiết học, tên môn, số tín chỉ và tổng tín chỉ đã đăng ký.

7. **`Forms/StatisticsForm.h`**:
   - Bảng tổng hợp sĩ số các lớp học phần.
   - Xem chi tiết danh sách sinh viên đăng ký chính thức của từng lớp.
   - Xem danh sách sinh viên đang chờ trong hàng đợi ưu tiên năm cuối (`seniorQueue`) và hàng đợi thường (`normalQueue`).

8. **`Forms/FormHelper.h`**:
   - Cung cấp 2 hàm tiện ích chuyển đổi chuỗi siêu nhanh và an toàn:
     + `FormUtils::ToClrString(std::string)` -> `System::String^`
     + `FormUtils::ToStdString(System::String^)` -> `std::string`

---

## 4. HƯỚNG DẪN CẤU HÌNH & CHẠY TRONG VISUAL STUDIO

### Bước 1: Tạo hoặc Mở Project trong Visual Studio
1. Mở Visual Studio -> Chọn **Create a new project**.
2. Tìm kiếm: **CLR Empty Project (.NET Framework)** (C++ Windows Forms).
   - *Lưu ý: Nếu chưa cài C++/CLI, vào Visual Studio Installer -> Modify -> tích chọn "C++/CLI support for v143 build tools"*.
3. Đặt tên project và chọn thư mục chứa mã nguồn này.

### Bước 2: Thêm các file mã nguồn vào Project
- Thêm tất cả file `.h` và `.cpp` trong các thư mục `Models/`, `DataStructures/`, `Services/`, `Algorithms/`, `Forms/`, `Form.h`, `Form.cpp`, `main.cpp` vào Solution Explorer.

### Bước 3: Cấu hình Project Properties
Chuột phải vào Project trong Solution Explorer -> Chọn **Properties**:
1. **Configuration Properties -> Linker -> System**:
   - **SubSystem**: Chọn `Windows (/SUBSYSTEM:WINDOWS)`
2. **Configuration Properties -> Linker -> Advanced**:
   - **Entry Point**: Điền `main`
3. Nhấn **OK** và nhấn **F5** để chạy ứng dụng!

---

## 5. KIỂM THỬ TỰ ĐỘNG BẰNG G++ (KHÔNG CẦN VISUAL STUDIO)
Đã cung cấp file kiểm thử toàn diện `test_system.cpp`. Để chạy thử nghiệm logic backend bất cứ lúc nào trong terminal:
```powershell
g++ -std=c++17 -Wall -Wextra test_system.cpp Algorithms/*.cpp DataStructures/*.cpp Services/*.cpp -o test_system.exe
.\test_system.exe
```
Kết quả kiểm thử tự động đạt **100% PASS** trên tất cả các thuật toán và nghiệp vụ!
