#include <stdio.h>
#include <string.h>
#include "functions.h"

void studentRegistration(void)
{
    Student s;
    FILE *fp;

    printf("\n--- Student Registration ---\n");
    s.id = nextStudentId();
    readLine("Full name: ", s.name, (int)sizeof(s.name));
    if (s.name[0] == '\0') { printf("Name cannot be empty.\n"); return; }
    readLine("Email: ", s.email, (int)sizeof(s.email));
    if (s.email[0] == '\0') { printf("Email cannot be empty.\n"); return; }

    if (emailExists(s.email, 1, 1)) {
        printf("This email is already registered.\n");
        return;
    }

    readLine("Password: ", s.password, (int)sizeof(s.password));
    if (s.password[0] == '\0') { printf("Password cannot be empty.\n"); return; }
    s.departmentId = readInt("Department ID: ");
    if (!departmentExists(s.departmentId)) {
        printf("That department ID does not exist. Registration cancelled.\n");
        return;
    }
    s.semester = readInt("Current semester (1-12): ");
    if (s.semester < 1 || s.semester > 12) {
        printf("Semester must be between 1 and 12. Registration cancelled.\n");
        return;
    }

    fp = fopen("students.dat", "ab");
    if (!fp) {
        printf("Could not open student database.\n");
        return;
    }
    if (fwrite(&s, sizeof(Student), 1, fp) != 1) {
        printf("Could not save student record.\n");
        fclose(fp);
        return;
    }
    fclose(fp);
    printf("Registration successful! Your Student ID is %d.\n", s.id);
}

void studentLogin(void)
{
    char email[MAX_EMAIL], password[MAX_PASSWORD];
    Student s;
    FILE *fp = fopen("students.dat", "rb");

    printf("\n--- Student Login ---\n");
    if (!fp) {
        printf("No student records found. Register first.\n");
        return;
    }
    readLine("Email: ", email, (int)sizeof(email));
    readLine("Password: ", password, (int)sizeof(password));

    while (fread(&s, sizeof(Student), 1, fp) == 1) {
        if (strcmp(s.email, email) == 0 && strcmp(s.password, password) == 0) {
            fclose(fp);
            studentDashboard(&s);
            return;
        }
    }
    fclose(fp);
    printf("Invalid email or password.\n");
}

void studentDashboard(const Student *student)
{
    int choice;
    do {
        printf("\n--- Student Dashboard (%s) ---\n", student->name);
        printf("1. View Departments\n");
        printf("2. View Department Announcements\n");
        printf("0. Logout\n");
        choice = readInt("Enter choice: ");

        switch (choice) {
            case 1: viewDepartments(); break;
            case 2: viewAnnouncements(student->departmentId, 0); break;
            case 0: printf("Logged out.\n"); break;
            default: printf("Invalid choice.\n");
        }
    } while (choice != 0);
}
