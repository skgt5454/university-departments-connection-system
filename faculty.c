#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stddef.h>
#include "functions.h"

void readLine(const char *prompt, char *buffer, int size)
{
    int ch;
    printf("%s", prompt);
    if (fgets(buffer, size, stdin) == NULL) {
        buffer[0] = '\0';
        return;
    }
    buffer[strcspn(buffer, "\n")] = '\0';

    /* If input was longer than the buffer, discard the rest of that line. */
    if (strchr(buffer, '\0') != NULL && strlen(buffer) == (size_t)(size - 1)) {
        while ((ch = getchar()) != '\n' && ch != EOF) { }
    }
}

int readInt(const char *prompt)
{
    char line[64];
    char *end;
    long value;

    for (;;) {
        readLine(prompt, line, sizeof(line));
        value = strtol(line, &end, 10);
        if (line[0] != '\0' && *end == '\0') {
            return (int)value;
        }
        printf("Please enter a valid number.\n");
    }
}

int emailExists(const char *email, int checkStudents, int checkFaculty)
{
    Student s;
    Faculty f;
    FILE *fp;

    if (checkStudents && (fp = fopen("students.dat", "rb")) != NULL) {
        while (fread(&s, sizeof(Student), 1, fp) == 1) {
            if (strcmp(s.email, email) == 0) {
                fclose(fp);
                return 1;
            }
        }
        fclose(fp);
    }

    if (checkFaculty && (fp = fopen("faculty.dat", "rb")) != NULL) {
        while (fread(&f, sizeof(Faculty), 1, fp) == 1) {
            if (strcmp(f.email, email) == 0) {
                fclose(fp);
                return 1;
            }
        }
        fclose(fp);
    }
    return 0;
}

int departmentExists(int departmentId)
{
    Department d;
    FILE *fp = fopen("departments.dat", "rb");
    if (!fp) return 0;

    while (fread(&d, sizeof(Department), 1, fp) == 1) {
        if (d.id == departmentId) {
            fclose(fp);
            return 1;
        }
    }
    fclose(fp);
    return 0;
}

static int nextIdFromFile(const char *filename, size_t recordSize, size_t idOffset)
{
    FILE *fp = fopen(filename, "rb");
    int maxId = 0;
    unsigned char record[sizeof(Announcement)];
    if (!fp) return 1;

    while (fread(record, recordSize, 1, fp) == 1) {
        int id;
        memcpy(&id, record + idOffset, sizeof(int));
        if (id > maxId) maxId = id;
    }
    fclose(fp);
    return maxId + 1;
}

int nextStudentId(void) {
    return nextIdFromFile("students.dat", sizeof(Student), offsetof(Student, id));
}
int nextFacultyId(void) {
    return nextIdFromFile("faculty.dat", sizeof(Faculty), offsetof(Faculty, id));
}
int nextDepartmentId(void) {
    return nextIdFromFile("departments.dat", sizeof(Department), offsetof(Department, id));
}
int nextAnnouncementId(void) {
    return nextIdFromFile("announcements.dat", sizeof(Announcement), offsetof(Announcement, id));
}
