#include "RegistrationService.h"
#include <fstream>
#include <sstream>

bool isStudentExists(HashTable &students, string MSSV)
{
    return searchStudent(students, MSSV) != nullptr;
}

bool isAlreadyRegistered(CourseSectionList &sections, string MSSV, string sectionID)
{
    SectionNode *section = findSectionById(sections, sectionID);
    if (section == nullptr)
        return false;

    return searchRegistration(section->registrations, MSSV, sectionID) != nullptr;
}

bool isAlreadyWaiting(
    CourseSectionList &sections,
    string MSSV,
    string sectionID)
{
    SectionNode *section = findSectionById(sections, sectionID);

    if (section == nullptr)
        return false;

    if (isInQueue(section->seniorQueue, MSSV))
        return true;

    if (isInQueue(section->normalQueue, MSSV))
        return true;

    return false;
}

bool isInQueue(Queue &q, string MSSV)
{
    WaitNode *p = q.front;
    while (p != nullptr && p->MSSV != MSSV)
    {
        p = p->next;
    }
    return p != nullptr;
}

bool checkPrerequisite(
    CourseList &courses,
    CompletedCourseList &completedCourses,
    string MSSV,
    string courseID)
{
    CourseNode *course = findCourseById(courses, courseID);
    if (course == nullptr)
        return false;
    return checkPrerequisiteCompleted(completedCourses, MSSV, course->data.prerequisiteId);
}

bool isSectionAvailable(
    CourseSectionList &sections,
    string sectionID)
{
    SectionNode *section = findSectionById(sections, sectionID);

    if (section == nullptr)
        return false;
    return section->data.isOpen;
}

bool isSectionFull(
    CourseSectionList &sections,
    string sectionID)
{
    SectionNode *section = findSectionById(sections, sectionID);

    if (section == nullptr)
        return false;
    return section->data.currentEnrolled >= section->data.maxCapacity;
}

bool isSeniorStudent(
    HashTable &students,
    string MSSV)
{
    StudentNode *p = searchStudent(students, MSSV);
    if (p == nullptr)
        return false;
    return p->data.SchoolYears == 4;
}

bool checkCreditLimit(
    int currentCredits,
    int newCredits)
{
    return (currentCredits + newCredits) <= 25;
}

int calculateStudentCredits(
    CourseList &courses,
    CourseSectionList &sections,
    string MSSV)
{
    SectionNode *p = sections.head;
    int total = 0;
    while (p != nullptr)
    {
        RegistrationNode *r = searchRegistration(p->registrations, MSSV, p->data.sectionId);
        if (r != nullptr)
        {
            CourseNode *course = findCourseById(
                courses,
                p->data.courseId);
            if (course != nullptr)
            {
                total += course->data.credits;
            }
        }
        p = p->next;
    }
    return total;
}

bool isScheduleConflict(
    CourseSectionList &sections,
    string MSSV,
    string newSectionID)
{
    // Tìm lớp học phần mới
    SectionNode *newSection = findSectionById(sections, newSectionID);

    if (newSection == nullptr)
        return false;

    // Duyệt tất cả lớp học phần
    SectionNode *p = sections.head;

    while (p != nullptr)
    {
        // Bỏ qua chính lớp đang muốn đăng ký
        if (p->data.sectionId != newSectionID)
        {
            // Kiểm tra sinh viên đã đăng ký lớp này chưa
            if (searchRegistration(p->registrations, MSSV, p->data.sectionId) != nullptr)
            {
                if (p->data.dayOfWeek == newSection->data.dayOfWeek)
                {
                    int oldStart = p->data.startPeriod;
                    int oldEnd = oldStart + p->data.numPeriods - 1;

                    int newStart = newSection->data.startPeriod;
                    int newEnd = newStart + newSection->data.numPeriods - 1;

                    if (oldStart <= newEnd && newStart <= oldEnd)
                        return true;
                }
            }
        }

        p = p->next;
    }

    return false;
}

RegistrationResult registerForSection(
    HashTable &students,
    CourseList &courses,
    CourseSectionList &sections,
    CompletedCourseList &completedCourses,
    string MSSV,
    string sectionID)
{
    if (!isStudentExists(students, MSSV))
        return STUDENT_NOT_FOUND;

    SectionNode *s = findSectionById(sections, sectionID);
    if (s == nullptr)
        return SECTION_NOT_FOUND;

    CourseNode *c = findCourseById(courses, s->data.courseId);
    if (c == nullptr)
        return FAILED;

    if (!isSectionAvailable(sections, sectionID))
        return SECTION_CLOSED;

    if (isAlreadyRegistered(sections, MSSV, sectionID) || isAlreadyWaiting(sections, MSSV, sectionID))
        return ALREADY_REGISTERED;

    // Kiểm tra trùng môn học (đã đăng ký hoặc đang chờ lớp khác cùng môn học này)
    if (isDuplicateCourse(sections, MSSV, sectionID))
        return DUPLICATE_COURSE;

    // Kiểm tra môn học đã hoàn thành trước đó (đã tích lũy môn này)
    if (hasCompletedCourse(completedCourses, MSSV, s->data.courseId))
        return COURSE_ALREADY_COMPLETED;

    if (c->data.prerequisiteId != "" &&
        c->data.prerequisiteId != "NONE")
    {
        if (!checkPrerequisiteCompleted(
                completedCourses,
                MSSV,
                c->data.prerequisiteId))
        {
            return PREREQUISITE_NOT_MET;
        }
    }

    if (isScheduleConflict(sections, MSSV, sectionID))
        return SCHEDULE_CONFLICT;

    if (!checkCreditLimit(calculateStudentCredits(courses, sections, MSSV), c->data.credits))
        return CREDIT_LIMIT_EXCEEDED;

    if (isSectionFull(sections, sectionID))
    {
        if (isSeniorStudent(students, MSSV))
        {
            if (!enqueue(s->seniorQueue, MSSV))
                return FAILED;
        }
        else
        {
            if (!enqueue(s->normalQueue, MSSV))
                return FAILED;
        }

        return WAITING;
    }
    else
    {
        if (!addTail(s->registrations, MSSV, sectionID))
            return FAILED;

        if (!increaseEnrolled(sections, sectionID))
        {
            removeRegistration(s->registrations, MSSV, sectionID);
            return FAILED;
        }
    }
    return SUCCESS;
}

RegistrationResult cancelRegistration(HashTable &students,
                                      CourseList &courses,
                                      CourseSectionList &sections,
                                      CompletedCourseList &completedCourses,
                                      string MSSV,
                                      string sectionID)
{
    // Tìm lớp học phần
    SectionNode *s = findSectionById(sections, sectionID);
    if (s == nullptr)
        return SECTION_NOT_FOUND;

    // Tìm đăng ký
    RegistrationNode *r = searchRegistration(
        s->registrations, MSSV, sectionID);

    if (r == nullptr)
        return FAILED;

    // Hủy đăng ký
    if (!removeRegistration(s->registrations, MSSV, sectionID))
        return FAILED;

    decreaseEnrolled(sections, sectionID);

    string waitingMSSV;

    // Ưu tiên hàng đợi năm cuối
    while (!isEmpty(s->seniorQueue))
    {
        getFront(s->seniorQueue, waitingMSSV);

        if (canPromoteStudent(
                students, courses, sections,
                completedCourses, waitingMSSV, sectionID))
        {
            if (addTail(s->registrations, waitingMSSV, sectionID))
            {
                dequeue(s->seniorQueue);
                increaseEnrolled(sections, sectionID);
                return SUCCESS;
            }
            return SUCCESS;
        }

        // Không đủ điều kiện thì bỏ qua
        dequeue(s->seniorQueue);
    }

    // Nếu hàng đợi năm cuối hết, xét hàng đợi thường
    while (!isEmpty(s->normalQueue))
    {
        getFront(s->normalQueue, waitingMSSV);

        if (canPromoteStudent(
                students, courses, sections,
                completedCourses, waitingMSSV, sectionID))
        {
            if (addTail(s->registrations, waitingMSSV, sectionID))
            {
                dequeue(s->normalQueue);
                increaseEnrolled(sections, sectionID);
                return SUCCESS;
            }
            return SUCCESS;
        }

        dequeue(s->normalQueue);
    }

    return SUCCESS;
}
bool isDuplicateCourse(CourseSectionList &sections,
                       string MSSV,
                       string newSectionID)
{
    SectionNode *newSection = findSectionById(sections, newSectionID);
    if (newSection == nullptr)
        return false;

    string targetCourseId = newSection->data.courseId;

    SectionNode *p = sections.head;
    while (p != nullptr)
    {
        // Chỉ xét các lớp KHÁC lớp đang muốn đăng ký nhưng thuộc CÙNG MÔN HỌC (courseId)
        if (p->data.sectionId != newSectionID && p->data.courseId == targetCourseId)
        {
            // Kiểm tra sinh viên đã có tên trong danh sách đăng ký CHÍNH THỨC của lớp kia chưa
            // (Nếu chỉ đang nằm trong hàng đợi chờ thì vẫn có quyền chờ/đăng ký ở lớp khác cùng môn)
            if (searchRegistration(p->registrations, MSSV, p->data.sectionId) != nullptr)
            {
                return true;
            }
        }
        p = p->next;
    }
    return false;
}

bool isDupNameCourse(CourseSectionList &sections,
                     string MSSV,
                     string newSectionID)
{
    return isDuplicateCourse(sections, MSSV, newSectionID);
}

bool isCourseAlreadyCompleted(CompletedCourseList &completedCourses,
                             string MSSV,
                             string courseID)
{
    return hasCompletedCourse(completedCourses, MSSV, courseID);
}

bool canPromoteStudent(
    HashTable &students,
    CourseList &courses,
    CourseSectionList &sections,
    CompletedCourseList &completedCourses,
    string MSSV,
    string sectionID)
{
    if (!isStudentExists(students, MSSV))
        return false;

    SectionNode *s = findSectionById(sections, sectionID);
    if (s == nullptr)
        return false;

    CourseNode *c = findCourseById(courses, s->data.courseId);
    if (c == nullptr)
        return false;

    // Không được trùng môn học ở lớp khác ngoài lớp này
    if (isDuplicateCourse(sections, MSSV, sectionID))
        return false;

    // Không được là môn đã hoàn thành
    if (hasCompletedCourse(completedCourses, MSSV, s->data.courseId))
        return false;

    if (!checkPrerequisiteCompleted(completedCourses, MSSV, c->data.prerequisiteId))
        return false;

    if (!checkCreditLimit(calculateStudentCredits(courses, sections, MSSV), c->data.credits))
        return false;

    if (isScheduleConflict(sections, MSSV, sectionID))
        return false;

    return true;
}

bool loadRegistrationsFromFile(CourseSectionList &sections, const string &filename)
{
    ifstream file(filename);
    if (!file.is_open())
        return false;

    string line;
    while (getline(file, line))
    {
        while (!line.empty() && (line.back() == '\r' || line.back() == '\n' || line.back() == ' ' || line.back() == '\t'))
            line.pop_back();
        if (line.empty())
            continue;

        stringstream ss(line);
        string mssv, sectionId, regTime;
        getline(ss, mssv, '|');
        getline(ss, sectionId, '|');
        getline(ss, regTime, '|');

        if (mssv.size() >= 3 && (unsigned char)mssv[0] == 0xEF && (unsigned char)mssv[1] == 0xBB && (unsigned char)mssv[2] == 0xBF)
            mssv = mssv.substr(3);

        SectionNode *sec = findSectionById(sections, sectionId);
        if (sec != nullptr && !mssv.empty())
        {
            if (searchRegistration(sec->registrations, mssv, sectionId) == nullptr)
            {
                RegistrationNode *p = new RegistrationNode;
                p->data.MSSV = mssv;
                p->data.sectionID = sectionId;
                p->data.registrationTime = regTime.empty() ? "He thong khoi tao" : regTime;
                p->next = nullptr;

                if (sec->registrations.head == nullptr)
                {
                    sec->registrations.head = sec->registrations.tail = p;
                }
                else
                {
                    sec->registrations.tail->next = p;
                    sec->registrations.tail = p;
                }
                sec->data.currentEnrolled++;
            }
        }
    }
    file.close();
    return true;
}

bool saveRegistrationsToFile(const CourseSectionList &sections, const string &filename)
{
    ofstream file(filename);
    if (!file.is_open())
        return false;

    SectionNode *p = sections.head;
    while (p != nullptr)
    {
        RegistrationNode *r = p->registrations.head;
        while (r != nullptr)
        {
            file << r->data.MSSV << "|"
                 << r->data.sectionID << "|"
                 << r->data.registrationTime << "\n";
            r = r->next;
        }
        p = p->next;
    }
    file.close();
    return true;
}

bool loadWaitingQueuesFromFile(HashTable &students, CourseSectionList &sections, const string &filename)
{
    ifstream file(filename);
    if (!file.is_open())
        return false;

    string line;
    while (getline(file, line))
    {
        while (!line.empty() && (line.back() == '\r' || line.back() == '\n' || line.back() == ' ' || line.back() == '\t'))
            line.pop_back();
        if (line.empty())
            continue;

        stringstream ss(line);
        string mssv, sectionId;
        getline(ss, mssv, '|');
        getline(ss, sectionId, '|');

        if (mssv.size() >= 3 && (unsigned char)mssv[0] == 0xEF && (unsigned char)mssv[1] == 0xBB && (unsigned char)mssv[2] == 0xBF)
            mssv = mssv.substr(3);

        SectionNode *sec = findSectionById(sections, sectionId);
        if (sec != nullptr && !mssv.empty())
        {
            if (isSeniorStudent(students, mssv))
            {
                if (!isInQueue(sec->seniorQueue, mssv))
                    enqueue(sec->seniorQueue, mssv);
            }
            else
            {
                if (!isInQueue(sec->normalQueue, mssv))
                    enqueue(sec->normalQueue, mssv);
            }
        }
    }
    file.close();
    return true;
}

bool saveWaitingQueuesToFile(const CourseSectionList &sections, const string &filename)
{
    ofstream file(filename);
    if (!file.is_open())
        return false;

    SectionNode *p = sections.head;
    while (p != nullptr)
    {
        WaitNode *s = p->seniorQueue.front;
        while (s != nullptr)
        {
            file << s->MSSV << "|" << p->data.sectionId << "\n";
            s = s->next;
        }

        WaitNode *n = p->normalQueue.front;
        while (n != nullptr)
        {
            file << n->MSSV << "|" << p->data.sectionId << "\n";
            n = n->next;
        }

        p = p->next;
    }
    file.close();
    return true;
}
