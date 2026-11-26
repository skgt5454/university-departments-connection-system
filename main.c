#include <stdio.h>
#include <string.h>
#include "functions.h"

void facultyLogin(void)
{
    char email[MAX_EMAIL], password[MAX_PASSWORD];
    Faculty f;
    FILE *fp = fopen("faculty.dat", "rb");

    printf("\n--- Faculty Login ---\n");
    if (!fp) {
        printf("No faculty records found. Ask the admin to register faculty.\n");
        return;
    }
    readLine("Email: ", email, sizeof(email));
    readLine("Password: ", password, sizeof(password));

    while (fread(&f, sizeof(Faculty), 1, fp) == 1) {
        if (strcmp(f.email, email) == 0 && strcmp(f.password, password) == 0) {
            fclose(fp);
            facultyDashboard(&f);
            return;
        }
    }
    fclose(fp);
    printf("Invalid email or password.\n");
}

void facultyDashboard(const Faculty *faculty)
{
    int choice;
    do {
        printf("\n--- Faculty Dashboard (%s) ---\n", faculty->name);
        printf("1. View Students in My Department\n");
        printf("2. Publish Announcement\n");
        printf("0. Logout\n");
        choice = readInt("Enter choice: ");

        switch (choice) {
            case 1: viewStudentsByDepartment(faculty->departmentId); break;
            case 2: publishAnnouncement(faculty); break;
            case 0: printf("Logged out.\n"); break;
            default: printf("Invalid choice.\n");
        }
    } while (choice != 0);
}

void publishAnnouncement(const Faculty *faculty)
{
    Announcement a;
    FILE *fp;

    printf("\n--- Publish Announcement ---\n");
    a.id = nextAnnouncementId();
    a.facultyId = faculty->id;
    a.departmentId = faculty->departmentId;
    readLine("Title: ", a.title, sizeof(a.title));
    readLine("Message: ", a.message, sizeof(a.message));
    readLine("Date (e.g. 26-11-2026): ", a.date, sizeof(a.date));

    fp = fopen("announcements.dat", "ab");
    if (!fp) {
        printf("Could not open announcements database.\n");
        return;
    }
    if (fwrite(&a, sizeof(Announcement), 1, fp) == 1)
        printf("Announcement published successfully.\n");
    else
        printf("Could not save announcement.\n");
    fclose(fp);
}
