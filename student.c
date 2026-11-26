#ifndef STRUCTURES_H
#define STRUCTURES_H

#define MAX_NAME 60
#define MAX_EMAIL 100
#define MAX_PASSWORD 50
#define MAX_DEPT_NAME 80
#define MAX_DESIGNATION 60
#define MAX_MESSAGE 300
#define MAX_DATE 20

typedef struct {
    int id;
    char name[MAX_NAME];
    char email[MAX_EMAIL];
    char password[MAX_PASSWORD];
    int departmentId;
    int semester;
} Student;

typedef struct {
    int id;
    char name[MAX_NAME];
    char email[MAX_EMAIL];
    char password[MAX_PASSWORD];
    int departmentId;
    char designation[MAX_DESIGNATION];
} Faculty;

typedef struct {
    int id;
    char name[MAX_DEPT_NAME];
    int hodId;
    int nfaculty;
} Department;

typedef struct {
    int id;
    int facultyId;
    int departmentId;
    char title[100];
    char message[MAX_MESSAGE];
    char date[MAX_DATE];
} Announcement;

#endif
