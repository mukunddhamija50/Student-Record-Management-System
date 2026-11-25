#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILE_NAME "students.dat"

typedef struct {
    int rollNo;
    char name[50];
    char department[30];
    float gpa;
} Student;

// Helper to clear leftover newline characters from input buffer
void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void addStudent() {
    FILE *fp = fopen(FILE_NAME, "ab");
    if (!fp) {
        printf("Error opening file!\n");
        return;
    }

    Student s;
    printf("\nEnter Roll Number: ");
    scanf("%d", &s.rollNo);
    clearInputBuffer();

    printf("Enter Full Name: ");
    fgets(s.name, sizeof(s.name), stdin);
    s.name[strcspn(s.name, "\n")] = '\0'; // Remove trailing newline

    printf("Enter Department: ");
    fgets(s.department, sizeof(s.department), stdin);
    s.department[strcspn(s.department, "\n")] = '\0';

    printf("Enter GPA: ");
    scanf("%f", &s.gpa);

    fwrite(&s, sizeof(Student), 1, fp);
    fclose(fp);
    printf("Student record added successfully!\n");
}

void displayAll() {
    FILE *fp = fopen(FILE_NAME, "rb");
    if (!fp) {
        printf("\nNo records found. Add a student first.\n");
        return;
    }

    Student s;
    printf("\n%-10s %-25s %-15s %-6s\n", "Roll No", "Name", "Department", "GPA");
    printf("------------------------------------------------------------\n");

    while (fread(&s, sizeof(Student), 1, fp)) {
        printf("%-10d %-25s %-15s %-6.2f\n", s.rollNo, s.name, s.department, s.gpa);
    }
    fclose(fp);
}

void searchStudent() {
    FILE *fp = fopen(FILE_NAME, "rb");
    if (!fp) {
        printf("\nNo records found.\n");
        return;
    }

    int roll, found = 0;
    printf("\nEnter Roll Number to search: ");
    scanf("%d", &roll);

    Student s;
    while (fread(&s, sizeof(Student), 1, fp)) {
        if (s.rollNo == roll) {
            printf("\nRecord Found:\n");
            printf("Roll No   : %d\n", s.rollNo);
            printf("Name      : %s\n", s.name);
            printf("Department: %s\n", s.department);
            printf("GPA       : %.2f\n", s.gpa);
            found = 1;
            break;
        }
    }

    if (!found) printf("Student with Roll No %d not found.\n", roll);
    fclose(fp);
}

void updateStudent() {
    FILE *fp = fopen(FILE_NAME, "rb+");
    if (!fp) {
        printf("\nNo records found.\n");
        return;
    }

    int roll, found = 0;
    printf("\nEnter Roll Number to update: ");
    scanf("%d", &roll);
    clearInputBuffer();

    Student s;
    while (fread(&s, sizeof(Student), 1, fp)) {
        if (s.rollNo == roll) {
            printf("Enter New Name: ");
            fgets(s.name, sizeof(s.name), stdin);
            s.name[strcspn(s.name, "\n")] = '\0';

            printf("Enter New Department: ");
            fgets(s.department, sizeof(s.department), stdin);
            s.department[strcspn(s.department, "\n")] = '\0';

            printf("Enter New GPA: ");
            scanf("%f", &s.gpa);

            // Move file pointer back one record to overwrite
            fseek(fp, -sizeof(Student), SEEK_CUR);
            fwrite(&s, sizeof(Student), 1, fp);
            found = 1;
            printf("Record updated successfully!\n");
            break;
        }
    }

    if (!found) printf("Student with Roll No %d not found.\n", roll);
    fclose(fp);
}

void deleteStudent() {
    FILE *fp = fopen(FILE_NAME, "rb");
    FILE *temp = fopen("temp.dat", "wb");
    if (!fp || !temp) {
        printf("\nError opening file.\n");
        if (fp) fclose(fp);
        if (temp) fclose(temp);
        return;
    }

    int roll, found = 0;
    printf("\nEnter Roll Number to delete: ");
    scanf("%d", &roll);

    Student s;
    while (fread(&s, sizeof(Student), 1, fp)) {
        if (s.rollNo == roll) {
            found = 1;
        } else {
            fwrite(&s, sizeof(Student), 1, temp);
        }
    }

    fclose(fp);
    fclose(temp);

    remove(FILE_NAME);
    rename("temp.dat", FILE_NAME);

    if (found) printf("Record deleted successfully!\n");
    else printf("Student with Roll No %d not found.\n", roll);
}

int main() {
    int choice;
    do {
        printf("\n=== Student Record Management ===\n");
        printf("1. Add Student\n");
        printf("2. Display All Students\n");
        printf("3. Search Student\n");
        printf("4. Update Student\n");
        printf("5. Delete Student\n");
        printf("0. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addStudent(); break;
            case 2: displayAll(); break;
            case 3: searchStudent(); break;
            case 4: updateStudent(); break;
            case 5: deleteStudent(); break;
            case 0: printf("Exiting...\n"); break;
            default: printf("Invalid choice! Try again.\n");
        }
    } while (choice != 0);

    return 0;
}