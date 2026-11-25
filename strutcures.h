#ifndef STRUCTURES_H
#define STRUCTURES_H

struct Student
{
    int id;
    char name[50];
    char email[100];
    char password[50];
    int departmentId;
    int semester;
};
struct Faculty
{
    int id;
    char name[50];
    char email[100];
    char password[50];
    int departmentId;
    char designation[50];
};
struct Department
{
    int id;
    char name[50];
    int hodId;
    int nfaculty;
};

struct Student students[100];
struct Faculty faculty[50];
struct Department departments[20];

int main()
{
}
#endif