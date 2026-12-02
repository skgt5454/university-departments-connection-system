#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stddef.h>
#include <errno.h>
#include <limits.h>
#include "functions.h"

void readLine(const char *prompt, char *buffer, int size)
{
    size_t length;
    int ch;

    if (buffer == NULL || size <= 0) return;
    printf("%s", prompt);
    if (fgets(buffer, size, stdin) == NULL) {
        buffer[0] = '\0';
        return;
    }

    length = strlen(buffer);
    if (length > 0 && buffer[length - 1] == '\n') {
        buffer[length - 1] = '\0';
    } else {
        while ((ch = getchar()) != '\n' && ch != EOF) { }
    }
}

int readInt(const char *prompt)
{
    char line[64];
    char *end;
    long value;

    for (;;) {
        readLine(prompt, line, (int)sizeof(line));
        if (feof(stdin)) return 0;
        errno = 0;
        value = strtol(line, &end, 10);
        if (line[0] != '\0' && end != line && *end == '\0' &&
            errno != ERANGE && value >= INT_MIN && value <= INT_MAX) {
            return (int)value;
        }
        printf("Please enter a valid whole number.\n");
    }
}

int emailExists(const char *email, int checkStudents, int checkFaculty)
{
    Student s;
    Faculty f;
    FILE *fp;

    if (checkStudents && (fp = fopen("students.dat", "rb")) != NULL) {
        while (fread(&s, sizeof(Student), 1, fp) == 1) {
            if (strcmp(s.email, email) == 0) { fclose(fp); return 1; }
        }
        fclose(fp);
    }
    if (checkFaculty && (fp = fopen("faculty.dat", "rb")) != NULL) {
        while (fread(&f, sizeof(Faculty), 1, fp) == 1) {
            if (strcmp(f.email, email) == 0) { fclose(fp); return 1; }
        }
        fclose(fp);
    }
    return 0;
}

int departmentExists(int departmentId)
{
    Department d;
    FILE *fp = fopen("departments.dat", "rb");
    if (fp == NULL) return 0;
    while (fread(&d, sizeof(Department), 1, fp) == 1) {
        if (d.id == departmentId) { fclose(fp); return 1; }
    }
    fclose(fp);
    return 0;
}

static int nextIdFromFile(const char *filename, size_t recordSize, size_t idOffset)
{
    FILE *fp = fopen(filename, "rb");
    int maxId = 0;
    unsigned char record[sizeof(Announcement)];
    if (fp == NULL) return 1;

    while (recordSize <= sizeof(record) && fread(record, recordSize, 1, fp) == 1) {
        int id;
        memcpy(&id, record + idOffset, sizeof(id));
        if (id > maxId) maxId = id;
    }
    fclose(fp);
    return maxId + 1;
}

int nextStudentId(void) { return nextIdFromFile("students.dat", sizeof(Student), offsetof(Student, id)); }
int nextFacultyId(void) { return nextIdFromFile("faculty.dat", sizeof(Faculty), offsetof(Faculty, id)); }
int nextDepartmentId(void) { return nextIdFromFile("departments.dat", sizeof(Department), offsetof(Department, id)); }
int nextAnnouncementId(void) { return nextIdFromFile("announcements.dat", sizeof(Announcement), offsetof(Announcement, id)); }
