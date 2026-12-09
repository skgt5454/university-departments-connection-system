#ifndef FUNCTIONS_H
#define FUNCTIONS_H

#include "structures.h"

void readLine(const char *prompt, char *buffer, int size);
int readInt(const char *prompt);
int emailExists(const char *email, int checkStudents, int checkFaculty);
int departmentExists(int departmentId);
int nextStudentId(void);
int nextFacultyId(void);
int nextDepartmentId(void);
int nextAnnouncementId(void);

void adminMenu(void);
void studentRegistration(void);
void studentLogin(void);
void facultyLogin(void);
void viewDepartments(void);
void viewAnnouncements(int departmentId, int showAll);

void addDepartment(void);
void listStudents(void);
void listFaculty(void);
void registerFaculty(void);

void studentDashboard(const Student *student);
void facultyDashboard(const Faculty *faculty);
void publishAnnouncement(const Faculty *faculty);
void viewStudentsByDepartment(int departmentId);
void updateDepartmentFacultyCount(int departmentId, int change);

#endif
