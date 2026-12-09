UNIVERSITY DEPARTMENT CONNECTION SYSTEM
========================================
Language: C | Compiler: GCC / MinGW | Type: Console application

PROJECT FILES
-------------
main.c          Main menu and program entry point
structures.h    Structure definitions and shared constants
functions.h     Function declarations and header guard
common.c        Input helpers, ID generation, duplicate-email checks
student.c       Student registration, login, and dashboard
faculty.c       Faculty login, dashboard, and announcements
department.c    Department operations, announcements, student listing\ngraph.c         Adjacency matrix, department connections, BFS and DFS
admin.c         Admin login and admin operations

COMPILE (PowerShell, from this folder)
--------------------------------------
gcc -std=c11 -Wall -Wextra -Wpedantic main.c common.c student.c faculty.c department.c admin.c graph.c -o university.exe

RUN
---
.\university.exe

DEFAULT ADMIN LOGIN
-------------------
Username: admin
Password: admin123

FIRST-RUN WORKFLOW
------------------
1. Start the program and choose 4 (Admin Login).
2. Login using the default admin credentials.
3. Add at least one department.
4. Register faculty in that department.
5. Return to the main menu and register a student.
6. Students and faculty can now log in.

FEATURES
--------
- Student registration, login, and dashboard
- Faculty login and dashboard
- Faculty can view students in their department
- Faculty can publish department announcements
- Admin can add departments and register faculty
- Admin can list departments, faculty, and students
- Public department and announcement viewing\n- Department relationship graph using an undirected adjacency matrix\n- BFS and DFS traversal starting from a selected department
- Binary-file persistence using .dat files
- Integer and required-field input validation

DATA FILES
----------
students.dat, faculty.dat, departments.dat, announcements.dat, graph.dat
These files are created in the current working directory.

IMPORTANT NOTES
---------------
- This is an educational project, not production-ready authentication.
- Passwords are stored as plain text in local binary files. Do not use real passwords.
- The default admin password is hard-coded in admin.c.
- If you change a structure in structures.h, delete old .dat files before testing
  because binary records depend on structure layout.
- Direct user-to-user messaging and password reset are not implemented.

GRAPH MODULE - HOW TO TEST
--------------------------
1. Admin Login -> add at least 3 departments.
2. Admin Dashboard -> Connect Two Departments.
   Example: connect 1 to 2, then 2 to 3.
3. Return to main menu:
   7 = display adjacency matrix
   8 = BFS from a department ID
   9 = DFS from a department ID

The graph is undirected: connecting A to B automatically connects B to A.
BFS uses a queue. DFS uses recursion. Both visit only departments reachable
from the selected starting department. Department IDs are limited to 1..50.
The adjacency matrix is stored in graph.dat.