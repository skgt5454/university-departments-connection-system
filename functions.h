#ifndef FUNCTIONS_H
#define FUNCTIONS_H

#include "structures.h"

/* Common input and file helpers */
void readLine(const char *prompt, char *buffer, int size);
int readInt(const char *prompt);
int emailExists(const char *email, int checkStudents, int checkFaculty);
int departmentExists(int departmentId);
int nextStudentId(void);
int nextFacultyId(void);
int nextDepartmentId(void);
int nextAnnouncementId(void);

/* Graph operations: adjacency matrix, BFS and DFS */
void addDepartmentConnection(void);
void displayAdjacencyMatrix(void);
void breadthFirstTraversal(void);
void depthFirstTraversal(void);

/* Main modules */
void adminMenu(void);
void studentRegistration(void);
void studentLogin(void);
void facultyLogin(void);
void viewDepartments(void);
void viewAnnouncements(int departmentId, int showAll);

/* Admin operations */
void addDepartment(void);
void listStudents(void);
void listFaculty(void);
void registerFaculty(void);

/* Authenticated dashboards */
void studentDashboard(const Student *student);
void facultyDashboard(const Faculty *faculty);
void publishAnnouncement(const Faculty *faculty);
void viewStudentsByDepartment(int departmentId);
void updateDepartmentFacultyCount(int departmentId, int change);

#endif
