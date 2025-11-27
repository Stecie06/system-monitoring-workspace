#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STUDENTS 100
#define MAX_NAME_LENGTH 50
#define MAX_COURSE_LENGTH 30
#define FILENAME "students.dat"

typedef struct {
    int id;
    char name[MAX_NAME_LENGTH];
    int age;
    char course[MAX_COURSE_LENGTH];
    float grades[3];
    float gpa;
} Student;

Student students[MAX_STUDENTS];
int studentCount = 0;

void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void calculateGPA(Student *student) {
    float total = 0;
    for(int i = 0; i < 3; i++) {
        total += student->grades[i];
    }
    student->gpa = total / 3.0;
}

void saveToFile() {
    FILE *file = fopen(FILENAME, "wb");
    if(file == NULL) {
        printf(" Error: Cannot create data file!\n");
        return;
    }
    
    fwrite(&studentCount, sizeof(int), 1, file);
    if(studentCount > 0) {
        fwrite(students, sizeof(Student), studentCount, file);
    }
    fclose(file);
    printf(" Data saved successfully!\n");
}

void loadFromFile() {
    FILE *file = fopen(FILENAME, "rb");
    if(file == NULL) {
        printf(" No previous data found. Starting fresh.\n");
        return;
    }
    
    fread(&studentCount, sizeof(int), 1, file);
    if(studentCount > 0 && studentCount <= MAX_STUDENTS) {
        fread(students, sizeof(Student), studentCount, file);
        printf(" Loaded %d student records.\n", studentCount);
    } else {
        studentCount = 0;
        printf(" Invalid data file. Starting fresh.\n");
    }
    fclose(file);
}

void addStudent() {
    if(studentCount >= MAX_STUDENTS) {
        printf(" Database full! Cannot add more students.\n");
        return;
    }
    
    Student newStudent;
    
    printf("\n=== ADD NEW STUDENT ===\n");
    
    printf("Enter Student ID: ");
    if(scanf("%d", &newStudent.id) != 1) {
        printf(" Invalid ID! Please enter a number.\n");
        clearInputBuffer();
        return;
    }
    
    // Check for duplicate ID
    for(int i = 0; i < studentCount; i++) {
        if(students[i].id == newStudent.id) {
            printf(" Student ID %d already exists!\n", newStudent.id);
            return;
        }
    }
    
    printf("Enter Name: ");
    clearInputBuffer();
    fgets(newStudent.name, MAX_NAME_LENGTH, stdin);
    newStudent.name[strcspn(newStudent.name, "\n")] = 0;
    
    printf("Enter Age: ");
    if(scanf("%d", &newStudent.age) != 1 || newStudent.age < 0 || newStudent.age > 150) {
        printf(" Invalid age! Must be between 0-150.\n");
        clearInputBuffer();
        return;
    }
    
    printf("Enter Course: ");
    clearInputBuffer();
    fgets(newStudent.course, MAX_COURSE_LENGTH, stdin);
    newStudent.course[strcspn(newStudent.course, "\n")] = 0;
    
    printf("Enter 3 grades (0-100) separated by spaces: ");
    int validGrades = 1;
    for(int i = 0; i < 3; i++) {
        if(scanf("%f", &newStudent.grades[i]) != 1 || newStudent.grades[i] < 0 || newStudent.grades[i] > 100) {
            printf(" Invalid grade! Must be between 0-100.\n");
            validGrades = 0;
            break;
        }
    }
    
    if(!validGrades) {
        clearInputBuffer();
        return;
    }
    
    calculateGPA(&newStudent);
    students[studentCount] = newStudent;
    studentCount++;
    
    printf(" Student added successfully!\n");
    printf(" Calculated GPA: %.2f\n", newStudent.gpa);
}

void displayStudents() {
    printf("\n=== ALL STUDENTS (%d) ===\n", studentCount);
    if(studentCount == 0) {
        printf("No students in database.\n");
        return;
    }
    
    for(int i = 0; i < studentCount; i++) {
        printf("\n Student #%d:\n", i+1);
        printf("    ID: %d\n", students[i].id);
        printf("    Name: %s\n", students[i].name);
        printf("    Age: %d\n", students[i].age);
        printf("    Course: %s\n", students[i].course);
        printf("    Grades: %.1f, %.1f, %.1f\n", 
               students[i].grades[0], students[i].grades[1], students[i].grades[2]);
        printf("    GPA: %.2f\n", students[i].gpa);
        printf("   ──────────────────────────");
    }
}

void searchStudent() {
    if(studentCount == 0) {
        printf(" No students in database.\n");
        return;
    }
    
    int searchId;
    printf("Enter Student ID to search: ");
    if(scanf("%d", &searchId) != 1) {
        printf(" Invalid ID format!\n");
        clearInputBuffer();
        return;
    }
    
    for(int i = 0; i < studentCount; i++) {
        if(students[i].id == searchId) {
            printf("\n Student Found:\n");
            printf("    ID: %d\n", students[i].id);
            printf("    Name: %s\n", students[i].name);
            printf("    Age: %d\n", students[i].age);
            printf("    Course: %s\n", students[i].course);
            printf("    GPA: %.2f\n", students[i].gpa);
            return;
        }
    }
    printf(" Student with ID %d not found.\n", searchId);
}

void deleteStudent() {
    if(studentCount == 0) {
        printf(" No students in database.\n");
        return;
    }
    
    int deleteId;
    printf("Enter Student ID to delete: ");
    if(scanf("%d", &deleteId) != 1) {
        printf(" Invalid ID format!\n");
        clearInputBuffer();
        return;
    }
    
    for(int i = 0; i < studentCount; i++) {
        if(students[i].id == deleteId) {
            // Shift all elements after the deleted one
            for(int j = i; j < studentCount - 1; j++) {
                students[j] = students[j + 1];
            }
            studentCount--;
            printf(" Student with ID %d deleted successfully.\n", deleteId);
            saveToFile(); // Auto-save after deletion
            return;
        }
    }
    printf(" Student with ID %d not found.\n", deleteId);
}

void showStatistics() {
    if(studentCount == 0) {
        printf(" No students in database.\n");
        return;
    }
    
    float totalGPA = 0;
    float maxGPA = students[0].gpa;
    float minGPA = students[0].gpa;
    
    for(int i = 0; i < studentCount; i++) {
        totalGPA += students[i].gpa;
        if(students[i].gpa > maxGPA) maxGPA = students[i].gpa;
        if(students[i].gpa < minGPA) minGPA = students[i].gpa;
    }
    
    printf("\n=== CLASS STATISTICS ===\n");
    printf(" Total Students: %d\n", studentCount);
    printf(" Average GPA: %.2f\n", totalGPA / studentCount);
    printf(" Highest GPA: %.2f\n", maxGPA);
    printf(" Lowest GPA: %.2f\n", minGPA);
}

void showMenu() {
    printf("\n STUDENT MANAGEMENT SYSTEM\n");
    printf("1.  Add Student\n");
    printf("2.  View All Students\n");
    printf("3.  Search Student\n");
    printf("4.  Delete Student\n");
    printf("5.  Show Statistics\n");
    printf("6.  Save Data\n");
    printf("7.  Exit\n");
    printf("Choose an option (1-7): ");
}

int main() {
    printf("=========================================\n");
    printf("    STUDENT MANAGEMENT SYSTEM (C)\n");
    printf("=========================================\n");
    printf("   Demonstrating: Structures, File I/O,\n");
    printf("   Dynamic Memory, and CRUD Operations\n");
    printf("=========================================\n");
    
    loadFromFile();
    
    int choice;
    do {
        showMenu();
        if(scanf("%d", &choice) != 1) {
            printf(" Invalid input! Please enter a number.\n");
            clearInputBuffer();
            continue;
        }
        
        switch(choice) {
            case 1:
                addStudent();
                break;
            case 2:
                displayStudents();
                break;
            case 3:
                searchStudent();
                break;
            case 4:
                deleteStudent();
                break;
            case 5:
                showStatistics();
                break;
            case 6:
                saveToFile();
                break;
            case 7:
                printf("💾 Saving data...\n");
                saveToFile();
                printf(" Goodbye!\n");
                break;
            default:
                printf(" Invalid choice! Please try again.\n");
        }
        
        clearInputBuffer(); // Clear any leftover input
    } while(choice != 7);
    
    return 0;
}
