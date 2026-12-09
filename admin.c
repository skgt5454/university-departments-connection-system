#include <stdio.h>
#include <string.h>
#include "functions.h"

#define ADMIN_USERNAME "admin"
#define ADMIN_PASSWORD "admin123"

void adminMenu(void)
{
    char username[40], password[40];
    int choice;

    printf("\n--- Admin Login ---\n");
    readLine("Username: ", username, sizeof(username));
    readLine("Password: ", password, sizeof(password));

    if (strcmp(username, ADMIN_USERNAME) != 0 ||
        strcmp(password, ADMIN_PASSWORD) != 0) {
        printf("Invalid admin credentials.\n");
        return;
    }

    printf("Admin login successful.\n");
    do {
        printf("\n--- Admin Dashboard ---\n");
        printf("1. Add Department\n");
        printf("2. Register Faculty\n");
        printf("3. List Departments\n");
        printf("4. List Faculty\n");
        printf("5. List Students\n");
        printf("0. Logout\n");
        choice = readInt("Enter choice: ");

        switch (choice) {
            case 1: addDepartment(); break;
            case 2: registerFaculty(); break;
            case 3: viewDepartments(); break;
            case 4: listFaculty(); break;
            case 5: listStudents(); break;
            case 6: addDepartmentConnection(); break;
            case 7: displayAdjacencyMatrix(); break;
            case 0: printf("Admin logged out.\n"); break;
            default: printf("Invalid choice.\n");
        }
    } while (choice != 0);
}

void registerFaculty(void)
{
    Faculty f;
    FILE *fp;

    printf("\n--- Register Faculty ---\n");
    f.id = nextFacultyId();
    readLine("Full name: ", f.name, (int)sizeof(f.name));
    if (f.name[0] == '\0') { printf("Name cannot be empty.\n"); return; }
    readLine("Email: ", f.email, (int)sizeof(f.email));
    if (f.email[0] == '\0') { printf("Email cannot be empty.\n"); return; }

    if (emailExists(f.email, 1, 1)) {
        printf("This email is already registered.\n");
        return;
    }

    readLine("Temporary password: ", f.password, (int)sizeof(f.password));
    if (f.password[0] == '\0') { printf("Password cannot be empty.\n"); return; }
    f.departmentId = readInt("Department ID: ");
    if (!departmentExists(f.departmentId)) {
        printf("Department does not exist. Registration cancelled.\n");
        return;
    }
    readLine("Designation: ", f.designation, (int)sizeof(f.designation));
    if (f.designation[0] == '\0') { printf("Designation cannot be empty.\n"); return; }

    fp = fopen("faculty.dat", "ab");
    if (!fp) {
        printf("Could not open faculty database.\n");
        return;
    }
    if (fwrite(&f, sizeof(Faculty), 1, fp) == 1) {
        printf("Faculty registered. Faculty ID: %d\n", f.id);
        updateDepartmentFacultyCount(f.departmentId, 1);
    } else {
        printf("Could not save faculty record.\n");
    }
    fclose(fp);
}

void listStudents(void)
{
    Student s;
    FILE *fp = fopen("students.dat", "rb");

    printf("\n--- All Students ---\n");
    if (!fp) {
        printf("No student records found.\n");
        return;
    }
    while (fread(&s, sizeof(Student), 1, fp) == 1) {
        printf("ID: %d | Name: %s | Email: %s | Dept: %d | Semester: %d\n",
               s.id, s.name, s.email, s.departmentId, s.semester);
    }
    fclose(fp);
}

void listFaculty(void)
{
    Faculty f;
    FILE *fp = fopen("faculty.dat", "rb");

    printf("\n--- All Faculty ---\n");
    if (!fp) {
        printf("No faculty records found.\n");
        return;
    }
    while (fread(&f, sizeof(Faculty), 1, fp) == 1) {
        printf("ID: %d | Name: %s | Email: %s | Dept: %d | Designation: %s\n",
               f.id, f.name, f.email, f.departmentId, f.designation);
    }
    fclose(fp);
}
