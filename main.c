#include <stdio.h>
#include "functions.h"

int main(void)
{
    int choice;

    do {
        printf("\n============================================\n");
        printf("   UNIVERSITY DEPARTMENT CONNECTION SYSTEM\n");
        printf("============================================\n");
        printf("1. Student Registration\n");
        printf("2. Student Login\n");
        printf("3. Faculty Login\n");
        printf("4. Admin Login\n");
        printf("5. View Departments\n");
        printf("6. View All Announcements\n");
        printf("7. Display Adjacency Matrix\n");
        printf("8. Breadth-First Traversal\n");
        printf("9. Depth-First Traversal\n");
        printf("0. Exit\n");

        choice = readInt("Enter your choice: ");

        switch (choice) {
            case 1: studentRegistration(); break;
            case 2: studentLogin(); break;
            case 3: facultyLogin(); break;
            case 4: adminMenu(); break;
            case 5: viewDepartments(); break;
            case 6: viewAnnouncements(0, 1); break;
            case 7: displayAdjacencyMatrix(); break;
            case 8: breadthFirstTraversal(); break;
            case 9: depthFirstTraversal(); break;
            case 0: printf("Thank you for using the system!\n"); break;
            default: printf("Invalid choice. Try again.\n");
        }
    } while (choice != 0);

    return 0;
}
