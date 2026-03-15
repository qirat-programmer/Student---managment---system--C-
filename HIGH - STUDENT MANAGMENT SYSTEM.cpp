#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Student {
    int id;
    char name[50];
    int age;
    char course[30];
};

// Function prototypes
void addStudent();
void displayStudents();
void searchStudent();
void updateStudent();
void deleteStudent();

int main() {
    int choice;

    while(1) {
        printf("\n=== Student Management System ===\n");
        printf("1. Add Student\n");
        printf("2. Display All Students\n");
        printf("3. Search Student\n");
        printf("4. Update Student\n");
        printf("5. Delete Student\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1: addStudent(); break;
            case 2: displayStudents(); break;
            case 3: searchStudent(); break;
            case 4: updateStudent(); break;
            case 5: deleteStudent(); break;
            case 6: exit(0);
            default: printf("Invalid choice! Try again.\n");
        }
    }

    return 0;
}

// Add a new student
void addStudent() {
    struct Student s;
    FILE *fp = fopen("students.dat", "ab");
    if(fp == NULL) {
        printf("Error opening file!\n");
        return;
    }

    printf("Enter Student ID: ");
    scanf("%d", &s.id);
    printf("Enter Name: ");
    scanf(" %[^\n]s", s.name);
    printf("Enter Age: ");
    scanf("%d", &s.age);
    printf("Enter Course: ");
    scanf(" %[^\n]s", s.course);

    fwrite(&s, sizeof(s), 1, fp);
    fclose(fp);
    printf("Student added successfully!\n");
}

// Display all students
void displayStudents() {
    struct Student s;
    FILE *fp = fopen("students.dat", "rb");
    if(fp == NULL) {
        printf("No records found!\n");
        return;
    }

    printf("\n--- Student Records ---\n");
    while(fread(&s, sizeof(s), 1, fp)) {
        printf("ID: %d\nName: %s\nAge: %d\nCourse: %s\n\n", s.id, s.name, s.age, s.course);
    }
    fclose(fp);
}

// Search student by ID
void searchStudent() {
    int id;
    int found = 0;
    struct Student s;
    FILE *fp = fopen("students.dat", "rb");
    if(fp == NULL) {
        printf("No records found!\n");
        return;
    }

    printf("Enter Student ID to search: ");
    scanf("%d", &id);

    while(fread(&s, sizeof(s), 1, fp)) {
        if(s.id == id) {
            printf("\nStudent Found:\n");
            printf("ID: %d\nName: %s\nAge: %d\nCourse: %s\n", s.id, s.name, s.age, s.course);
            found = 1;
            break;
        }
    }
    if(!found) {
        printf("Student not found!\n");
    }

    fclose(fp);
}

// Update student record
void updateStudent() {
    int id;
    int found = 0;
    struct Student s;
    FILE *fp = fopen("students.dat", "rb+");
    if(fp == NULL) {
        printf("No records found!\n");
        return;
    }

    printf("Enter Student ID to update: ");
    scanf("%d", &id);

    while(fread(&s, sizeof(s), 1, fp)) {
        if(s.id == id) {
            printf("Enter new Name: ");
            scanf(" %[^\n]s", s.name);
            printf("Enter new Age: ");
            scanf("%d", &s.age);
            printf("Enter new Course: ");
            scanf(" %[^\n]s", s.course);

            fseek(fp, -sizeof(s), SEEK_CUR);
            fwrite(&s, sizeof(s), 1, fp);
            printf("Student updated successfully!\n");
            found = 1;
            break;
        }
    }
    if(!found) {
        printf("Student not found!\n");
    }

    fclose(fp);
}

// Delete student record
void deleteStudent() {
    int id;
    int found = 0;
    struct Student s;
    FILE *fp = fopen("students.dat", "rb");
    FILE *temp = fopen("temp.dat", "wb");
    if(fp == NULL) {
        printf("No records found!\n");
        return;
    }

    printf("Enter Student ID to delete: ");
    scanf("%d", &id);

    while(fread(&s, sizeof(s), 1, fp)) {
        if(s.id != id) {
            fwrite(&s, sizeof(s), 1, temp);
        } else {
            found = 1;
        }
    }

    fclose(fp);
    fclose(temp);

    remove("students.dat");
    rename("temp.dat", "students.dat");

    if(found) {
        printf("Student deleted successfully!\n");
    } else {
        printf("Student not found!\n");
    }
}
