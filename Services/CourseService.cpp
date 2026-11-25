#include "CourseService.h"
#include <fstream>
#include <sstream>

static string cleanString(string s) {
    if (s.size() >= 3 && (unsigned char)s[0] == 0xEF && (unsigned char)s[1] == 0xBB && (unsigned char)s[2] == 0xBF) {
        s = s.substr(3);
    }
    while (!s.empty() && (s.back() == '\r' || s.back() == '\n' || s.back() == ' ' || s.back() == '\t')) {
        s.pop_back();
    }
    size_t start = s.find_first_not_of(" \t");
    if (start != string::npos && start > 0) {
        s = s.substr(start);
    }
    return s;
}

static int stringToInt(string s) {
    s = cleanString(s);
    if (s.empty()) return -1;

    int result = 0;
    for (size_t i = 0; i < s.length(); i++) {
        if (s[i] < '0' || s[i] > '9') return -1;
        result = result * 10 + (s[i] - '0');
    }
    return result;
}

bool removeCourse(CourseList &cList, const CourseSectionList &sList, string courseId) {
    if (cList.head == nullptr) return false;

    SectionNode* secCurr = sList.head;
    while (secCurr != nullptr) {
        if (secCurr->data.courseId == courseId) {
            return false; // Còn lớp học phần thuộc môn này
        }
        secCurr = secCurr->next;
    }

    return deleteCourseById(cList, courseId);
}

bool addSectionWithCheck(const CourseList &cList, CourseSectionList &sList, CourseSection data) {
    if (findCourseById(cList, data.courseId) == nullptr) {
        return false;
    }
    return addSection(sList, data);
}

CourseSectionList getAvailableSectionsByCourse(const CourseSectionList &sList, string courseId) {
    CourseSectionList result;
    initSectionList(result);

    SectionNode* curr = sList.head;
    while (curr != nullptr) {
        if (curr->data.courseId == courseId &&
            curr->data.isOpen &&
            curr->data.currentEnrolled < curr->data.maxCapacity) {
            addSection(result, curr->data);
        }
        curr = curr->next;
    }
    return result;
}

string getPrerequisiteCourseId(const CourseList &cList, string courseId) {
    CourseNode* node = findCourseById(cList, courseId);
    if (node == nullptr) return "NONE";
    return node->data.prerequisiteId;
}

bool isScheduleConflict(CourseSection secA, CourseSection secB) {
    if (secA.dayOfWeek != secB.dayOfWeek) return false;

    int endA = secA.startPeriod + secA.numPeriods - 1;
    int endB = secB.startPeriod + secB.numPeriods - 1;

    if (secA.startPeriod <= endB && secB.startPeriod <= endA) {
        return true;
    }
    return false;
}

int getSectionCredits(const CourseList &cList, const CourseSectionList &sList, string sectionId) {
    SectionNode* secNode = findSectionById(sList, sectionId);
    if (secNode == nullptr) return 0;

    CourseNode* courseNode = findCourseById(cList, secNode->data.courseId);
    if (courseNode == nullptr) return 0;

    return courseNode->data.credits;
}

bool loadCoursesFromFile(CourseList &cList, const string &filename) {
    ifstream file(filename);
    if (!file.is_open()) return false;

    clearCourseList(cList);

    string line;
    while (getline(file, line)) {
        line = cleanString(line);
        if (line.empty()) continue;

        stringstream ss(line);
        Course c;
        string creditsStr;

        getline(ss, c.courseId, '|');
        getline(ss, c.courseName, '|');
        getline(ss, creditsStr, '|');
        getline(ss, c.prerequisiteId, '|');

        c.courseId = cleanString(c.courseId);
        c.courseName = cleanString(c.courseName);
        c.prerequisiteId = cleanString(c.prerequisiteId);
        if (c.prerequisiteId.empty()) {
            c.prerequisiteId = "NONE";
        }
        c.credits = stringToInt(creditsStr);

        if (c.credits > 0 && !c.courseId.empty()) {
            addCourse(cList, c);
        }
    }
    file.close();
    return true;
}

bool saveCoursesToFile(const CourseList &cList, const string &filename) {
    ofstream file(filename);
    if (!file.is_open()) return false;

    CourseNode* curr = cList.head;
    while (curr != nullptr) {
        file << curr->data.courseId << "|"
             << curr->data.courseName << "|"
             << curr->data.credits << "|"
             << curr->data.prerequisiteId << "\n";
        curr = curr->next;
    }
    file.close();
    return true;
}

bool loadSectionsFromFile(const CourseList &cList, CourseSectionList &sList, const string &filename) {
    ifstream file(filename);
    if (!file.is_open()) return false;

    clearSectionList(sList);

    string line;
    while (getline(file, line)) {
        line = cleanString(line);
        if (line.empty()) continue;

        stringstream ss(line);
        CourseSection sec;
        string maxCapStr, curEnrStr, dayStr, startStr, numPerStr, openStr;

        getline(ss, sec.sectionId, '|');
        getline(ss, sec.courseId, '|');
        getline(ss, sec.sectionName, '|');
        getline(ss, maxCapStr, '|');
        getline(ss, curEnrStr, '|');
        getline(ss, dayStr, '|');
        getline(ss, startStr, '|');
        getline(ss, numPerStr, '|');
        getline(ss, openStr, '|');

        sec.sectionId = cleanString(sec.sectionId);
        sec.courseId = cleanString(sec.courseId);
        sec.sectionName = cleanString(sec.sectionName);
        openStr = cleanString(openStr);

        sec.maxCapacity = stringToInt(maxCapStr);
        sec.currentEnrolled = 0; // Khoi tao 0, sau do loadRegistrationsFromFile se cong dung so luong sinh vien thuc te
        sec.dayOfWeek = stringToInt(dayStr);
        sec.startPeriod = stringToInt(startStr);
        sec.numPeriods = stringToInt(numPerStr);
        sec.isOpen = (openStr == "1");

        if (cList.head != nullptr) {
            addSectionWithCheck(cList, sList, sec);
        } else {
            addSection(sList, sec);
        }
    }
    file.close();
    return true;
}

bool saveSectionsToFile(const CourseSectionList &sList, const string &filename) {
    ofstream file(filename);
    if (!file.is_open()) return false;

    SectionNode* curr = sList.head;
    while (curr != nullptr) {
        int actualEnrolled = countRegistrations(curr->registrations);
        file << curr->data.sectionId << "|"
             << curr->data.courseId << "|"
             << curr->data.sectionName << "|"
             << curr->data.maxCapacity << "|"
             << actualEnrolled << "|"
             << curr->data.dayOfWeek << "|"
             << curr->data.startPeriod << "|"
             << curr->data.numPeriods << "|"
             << (curr->data.isOpen ? 1 : 0) << "\n";
        curr = curr->next;
    }
    file.close();
    return true;
}
