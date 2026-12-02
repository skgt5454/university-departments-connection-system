CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic
SOURCES = main.c common.c student.c faculty.c department.c admin.c
TARGET = university.exe

all:
	$(CC) $(CFLAGS) $(SOURCES) -o $(TARGET)

clean:
	rm -f $(TARGET)
