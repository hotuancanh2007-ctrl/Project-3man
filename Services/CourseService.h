#ifndef COURSE_SERVICE_H
#define COURSE_SERVICE_H

#include "../DataStructures/CourseList.h"
#include "../DataStructures/CourseSectionList.h"

bool removeCourse(CourseList &cList, const CourseSectionList &sList, string courseId);

bool addSectionWithCheck(const CourseList &cList, CourseSectionList &sList, CourseSection data);
CourseSectionList getAvailableSectionsByCourse(const CourseSectionList &sList, string courseId);

string getPrerequisiteCourseId(const CourseList &cList, string courseId);
bool isScheduleConflict(CourseSection secA, CourseSection secB);
int getSectionCredits(const CourseList &cList, const CourseSectionList &sList, string sectionId);

bool loadCoursesFromFile(CourseList &cList, const string &filename);
bool saveCoursesToFile(const CourseList &cList, const string &filename);
bool loadSectionsFromFile(const CourseList &cList, CourseSectionList &sList, const string &filename);
bool saveSectionsToFile(const CourseSectionList &sList, const string &filename);

#endif
