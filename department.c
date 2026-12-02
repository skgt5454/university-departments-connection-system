#include <stdio.h>
#include "functions.h"

void addDepartment(void)
{
    Department d;
    FILE *fp;
    printf("\n--- Add Department ---\n");
    readLine("Department name: ", d.name, (int)sizeof(d.name));
    if (d.name[0] == '\0') { printf("Department name cannot be empty.\n"); return; }
    d.id = nextDepartmentId();
    d.hodId = readInt("HOD Faculty ID (enter 0 if not assigned): ");
    d.nfaculty = 0;
    fp = fopen("departments.dat", "ab");
    if (fp == NULL) { printf("Could not open department database.\n"); return; }
    if (fwrite(&d, sizeof(Department), 1, fp) == 1)
        printf("Department added. Department ID: %d\n", d.id);
    else printf("Could not save department.\n");
    fclose(fp);
}

void viewDepartments(void)
{
    Department d;
    FILE *fp = fopen("departments.dat", "rb");
    printf("\n--- University Departments ---\n");
    if (fp == NULL) { printf("No departments have been added yet.\n"); return; }
    while (fread(&d, sizeof(Department), 1, fp) == 1) {
        printf("\nID: %d\nName: %s\nHOD Faculty ID: %d\nFaculty count: %d\n",
               d.id, d.name, d.hodId, d.nfaculty);
        printf("----------------------------------\n");
    }
    fclose(fp);
}

void updateDepartmentFacultyCount(int departmentId, int change)
{
    Department d;
    FILE *fp = fopen("departments.dat", "rb+");
    if (fp == NULL) return;
    while (fread(&d, sizeof(Department), 1, fp) == 1) {
        if (d.id == departmentId) {
            long position = ftell(fp) - (long)sizeof(Department);
            d.nfaculty += change;
            if (d.nfaculty < 0) d.nfaculty = 0;
            if (fseek(fp, position, SEEK_SET) == 0)
                (void)fwrite(&d, sizeof(Department), 1, fp);
            break;
        }
    }
    fclose(fp);
}

void viewAnnouncements(int departmentId, int showAll)
{
    Announcement a;
    int found = 0;
    FILE *fp = fopen("announcements.dat", "rb");
    printf("\n--- Announcements ---\n");
    if (fp == NULL) { printf("No announcements available.\n"); return; }
    while (fread(&a, sizeof(Announcement), 1, fp) == 1) {
        if (showAll || a.departmentId == departmentId) {
            printf("\n[%s] %s\n", a.date, a.title);
            printf("%s\nDepartment ID: %d | Faculty ID: %d\n",
                   a.message, a.departmentId, a.facultyId);
            printf("----------------------------------\n");
            found = 1;
        }
    }
    fclose(fp);
    if (!found) printf("No announcements for this department.\n");
}

void viewStudentsByDepartment(int departmentId)
{
    Student s;
    int found = 0;
    FILE *fp = fopen("students.dat", "rb");
    printf("\n--- Students in Department %d ---\n", departmentId);
    if (fp == NULL) { printf("No student records found.\n"); return; }
    while (fread(&s, sizeof(Student), 1, fp) == 1) {
        if (s.departmentId == departmentId) {
            printf("ID: %d | Name: %s | Email: %s | Semester: %d\n",
                   s.id, s.name, s.email, s.semester);
            found = 1;
        }
    }
    fclose(fp);
    if (!found) printf("No students found in this department.\n");
}
