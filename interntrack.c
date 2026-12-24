#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_STUDENTS 100
#define MAX_INTERNSHIPS 5

// STRUCTURE: Store student details
struct Student {
    char name[50];
    char usn[20];
    char branch[20];
    int semester;
    float cgpa;
    char skills[100];
}; 

// STRUCTURE: Store internship details
struct Internship {
    char title[50];
    char company[50];
    float minCGPA;
    char requiredSkill[30];
    int minSemester;
    int maxSemester;
    char branch[20];
};

// GLOBAL ARRAYS
struct Student students[MAX_STUDENTS];
struct Internship internships[MAX_INTERNSHIPS];

int studentCount = 0;

// Function declarations
void initializeInternships();
int linearSearch(char usn[]);
void registerStudent();
void checkStudentEligibility();
void bubbleSortInternships();
void displayInternships();
void saveStudents();
int checkEligibility(struct Student s, struct Internship in);
int hasRequiredSkill(char skills[], char required[]);
int sameText(char a[], char b[]);

// Compare two strings without case sensitivity
int sameText(char a[], char b[]) {
    int i = 0;

    while (a[i] != '\0' && b[i] != '\0') {
        if (tolower((unsigned char)a[i]) !=
            tolower((unsigned char)b[i])) {
            return 0;
        }
        i++;
    }

    return a[i] == '\0' && b[i] == '\0';
}

// INITIALIZE INTERNSHIP DATA
void initializeInternships() {

    strcpy(internships[0].title, "Python Developer");
    strcpy(internships[0].company, "Tech Solutions");
    internships[0].minCGPA = 7.0;
    strcpy(internships[0].requiredSkill, "Python");
    internships[0].minSemester = 3;
    internships[0].maxSemester = 8;
    strcpy(internships[0].branch, "CSE");

    strcpy(internships[1].title, "Java Developer");
    strcpy(internships[1].company, "CodeWorks");
    internships[1].minCGPA = 7.5;
    strcpy(internships[1].requiredSkill, "Java");
    internships[1].minSemester = 3;
    internships[1].maxSemester = 8;
    strcpy(internships[1].branch, "CSE");

    strcpy(internships[2].title, "Data Analyst");
    strcpy(internships[2].company, "DataHub");
    internships[2].minCGPA = 6.5;
    strcpy(internships[2].requiredSkill, "SQL");
    internships[2].minSemester = 3;
    internships[2].maxSemester = 8;
    strcpy(internships[2].branch, "ANY");

    strcpy(internships[3].title, "Web Developer");
    strcpy(internships[3].company, "WebTech");
    internships[3].minCGPA = 6.0;
    strcpy(internships[3].requiredSkill, "HTML");
    internships[3].minSemester = 2;
    internships[3].maxSemester = 8;
    strcpy(internships[3].branch, "ANY");

    strcpy(internships[4].title, "Communication Intern");
    strcpy(internships[4].company, "Bright Future");
    internships[4].minCGPA = 5.5;
    strcpy(internships[4].requiredSkill, "Communication");
    internships[4].minSemester = 1;
    internships[4].maxSemester = 8;
    strcpy(internships[4].branch, "ANY");
}

// LINEAR SEARCH: Find student using USN
int linearSearch(char usn[]) {

    for (int i = 0; i < studentCount; i++) {

        if (sameText(students[i].usn, usn)) {
            return i;
        }
    }

    return -1;
}

// CHECK REQUIRED SKILL
int hasRequiredSkill(char skills[], char required[]) {

    char copy[100];
    strcpy(copy, skills);

    char *token = strtok(copy, ",");

    while (token != NULL) {

        while (*token == ' ') {
            token++;
        }

        int length = strlen(token);

        while (length > 0 && token[length - 1] == ' ') {
            token[length - 1] = '\0';
            length--;
        }

        if (sameText(token, required)) {
            return 1;
        }

        token = strtok(NULL, ",");
    }

    return 0;
}

// CHECK INTERNSHIP ELIGIBILITY
int checkEligibility(struct Student s, struct Internship in) {

    if (!sameText(in.branch, "ANY") &&
        !sameText(in.branch, s.branch)) {
        return 0;
    }

    if (s.semester < in.minSemester ||
        s.semester > in.maxSemester) {
        return 0;
    }

    if (s.cgpa < in.minCGPA) {
        return 0;
    }

    if (!hasRequiredSkill(s.skills, in.requiredSkill)) {
        return 0;
    }

    return 1;
}

// REGISTER STUDENT
void registerStudent() {

    if (studentCount >= MAX_STUDENTS) {
        printf("\nStudent storage is full!\n");
        return;
    }

    struct Student s;

    printf("\nEnter Student Name: ");
    scanf(" %49[^\n]", s.name);

    printf("Enter USN: ");
    scanf(" %19s", s.usn);

    // Linear Search for duplicate USN
    if (linearSearch(s.usn) != -1) {
        printf("\nStudent already registered!\n");
        return;
    }

    printf("Enter Branch (CSE, AIML, ISE, ECE, EEE): ");
    scanf(" %19s", s.branch);

    printf("Enter Semester: ");
    if (scanf("%d", &s.semester) != 1) {
        printf("Invalid semester!\n");
        return;
    }

    printf("Enter CGPA (0 to 10): ");
    if (scanf("%f", &s.cgpa) != 1) {
        printf("Invalid CGPA!\n");
        return;
    }

    if (s.semester < 1 || s.semester > 8 ||
        s.cgpa < 0 || s.cgpa > 10) {
        printf("\nInvalid academic details!\n");
        return;
    }

    printf("Enter Skills (comma separated): ");
    scanf(" %99[^\n]", s.skills);

    students[studentCount] = s;
    studentCount++;

    printf("\nStudent registered successfully!\n");

    saveStudents();
}

// DISPLAY ELIGIBILITY RESULTS
void checkStudentEligibility() {

    char usn[20];

    printf("\nEnter student USN: ");
    scanf(" %19s", usn);

    // Linear Search
    int index = linearSearch(usn);

    if (index == -1) {
        printf("\nStudent not found!\n");
        return;
    }

    struct Student s = students[index];
    int eligibleCount = 0;

    printf("\n========== ELIGIBILITY REPORT ==========\n");
    printf("Student Name: %s\n", s.name);
    printf("USN: %s\n", s.usn);
    printf("Branch: %s\n", s.branch);
    printf("Semester: %d\n", s.semester);
    printf("CGPA: %.2f\n", s.cgpa);

    for (int i = 0; i < MAX_INTERNSHIPS; i++) {

        printf("\nInternship: %s\n", internships[i].title);
        printf("Company: %s\n", internships[i].company);

        if (checkEligibility(s, internships[i])) {

            printf("Status: ELIGIBLE\n");
            eligibleCount++;

        } else {

            printf("Status: NOT ELIGIBLE\n");
            printf("Check branch, semester, CGPA and required skill.\n");
        }
    }

    printf("\n========== SUMMARY ==========\n");
    printf("Total Internships: %d\n", MAX_INTERNSHIPS);
    printf("Eligible: %d\n", eligibleCount);
    printf("Not Eligible: %d\n",
           MAX_INTERNSHIPS - eligibleCount);
}

// BUBBLE SORT: Sort by minimum CGPA
void bubbleSortInternships() {

    struct Internship temp;

    for (int i = 0; i < MAX_INTERNSHIPS - 1; i++) {

        for (int j = 0; j < MAX_INTERNSHIPS - i - 1; j++) {

            if (internships[j].minCGPA >
                internships[j + 1].minCGPA) {

                temp = internships[j];
                internships[j] = internships[j + 1];
                internships[j + 1] = temp;
            }
        }
    }

    printf("\nInternships sorted by minimum CGPA:\n");

    displayInternships();
}

// DISPLAY INTERNSHIPS
void displayInternships() {

    for (int i = 0; i < MAX_INTERNSHIPS; i++) {

        printf("\n%d. %s\n", i + 1, internships[i].title);
        printf("Company: %s\n", internships[i].company);
        printf("Minimum CGPA: %.2f\n", internships[i].minCGPA);
        printf("Required Skill: %s\n",
               internships[i].requiredSkill);
    }
}

// FILE HANDLING: SAVE STUDENT RECORDS
void saveStudents() {

    FILE *fp = fopen("students.txt", "w");

    if (fp == NULL) {
        printf("\nUnable to save student records!\n");
        return;
    }

    for (int i = 0; i < studentCount; i++) {

        fprintf(fp, "%s,%s,%s,%d,%.2f,%s\n",
                students[i].name,
                students[i].usn,
                students[i].branch,
                students[i].semester,
                students[i].cgpa,
                students[i].skills);
    }

    fclose(fp);

    printf("Student records saved to file.\n");
}

// MAIN FUNCTION
int main() {

    int choice;

    initializeInternships();

    printf("====================================\n");
    printf("       INTERNTRACK SYSTEM\n");
    printf("  Internship Eligibility Finder\n");
    printf("====================================\n");

    do {

        printf("\n========== MAIN MENU ==========\n");
        printf("1. Register Student\n");
        printf("2. Check Internship Eligibility\n");
        printf("3. Display All Internships\n");
        printf("4. Sort Internships by CGPA\n");
        printf("5. Search Student by USN\n");
        printf("6. Save Student Records\n");
        printf("0. Exit\n");

        printf("\nEnter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input!\n");
            return 0;
        }

        switch (choice) {

            case 1:
                registerStudent();
                break;

            case 2:
                checkStudentEligibility();
                break;

            case 3:
                displayInternships();
                break;

            case 4:
                bubbleSortInternships();
                break;

            case 5: {
                char usn[20];

                printf("\nEnter USN to search: ");
                scanf(" %19s", usn);

                int result = linearSearch(usn);

                if (result != -1) {
                    printf("\nStudent Found!\n");
                    printf("Name: %s\n", students[result].name);
                    printf("USN: %s\n", students[result].usn);
                } else {
                    printf("\nStudent not found!\n");
                }

                break;
            }

            case 6:
                saveStudents();
                break;

            case 0:
                saveStudents();
                printf("\nThank you for using InternTrack!\n");
                break;

            default:
                printf("\nInvalid choice! Try again.\n");
        }

    } while (choice != 0);

    return 0;
}