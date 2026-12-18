#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STUDENTS 100
#define MAX_COURSES 20
#define MAX_ENROLLED 6
#define MAX_COMPLETED 20

typedef struct
{
    char code[15];
    char title[50];
    float credit;
    char prereq[15];
    int maxSeats;
    int enrolledCount;
} Course;

typedef struct
{
    char fatherName[50];
    char motherName[50];
    char contactNumber[20];
} ParentsInfo;

typedef struct
{
    char id[20];
    char name[50];
    ParentsInfo parents;
    char extracurricular[150];
    char completedCourses[MAX_COMPLETED][15];
    int completedCount;
    char enrolledCourses[MAX_ENROLLED][15];
    int enrolledCount;
    float totalAttendance;
    float cumulativeCGPA;
    char registrationStatus[20];
} Student;

Student students[MAX_STUDENTS];
int studentCount = 0;
Course courses[MAX_COURSES];
int courseCount = 0;

void saveData()
{
    FILE *fs = fopen("students.dat", "wb");
    if (fs != NULL)
    {
        fwrite(&studentCount, sizeof(int), 1, fs);
        fwrite(students, sizeof(Student), studentCount, fs);
        fclose(fs);
    }
    FILE *fc = fopen("courses.dat", "wb");
    if (fc != NULL)
    {
        fwrite(&courseCount, sizeof(int), 1, fc);
        fwrite(courses, sizeof(Course), courseCount, fc);
        fclose(fc);
    }
}

void initDefaultCourses()
{
    courseCount = 4;
    strcpy(courses[0].code, "CSE112");
    strcpy(courses[0].title, "Computer Fundamentals");
    courses[0].credit = 3.0;
    strcpy(courses[0].prereq, "NONE");
    courses[0].maxSeats = 40;
    courses[0].enrolledCount = 0;

    strcpy(courses[1].code, "CSE115");
    strcpy(courses[1].title, "Programming Language I");
    courses[1].credit = 3.0;
    strcpy(courses[1].prereq, "CSE112");
    courses[1].maxSeats = 40;
    courses[1].enrolledCount = 0;

    strcpy(courses[2].code, "CSE122");
    strcpy(courses[2].title, "Electrical Circuits");
    courses[2].credit = 3.0;
    strcpy(courses[2].prereq, "NONE");
    courses[2].maxSeats = 35;
    courses[2].enrolledCount = 0;

    strcpy(courses[3].code, "CSE213");
    strcpy(courses[3].title, "Data Structures");
    courses[3].credit = 3.0;
    strcpy(courses[3].prereq, "CSE115");
    courses[3].maxSeats = 30;
    courses[3].enrolledCount = 0;
}

void loadData()
{
    FILE *fs = fopen("students.dat", "rb");
    if (fs != NULL)
    {
        fread(&studentCount, sizeof(int), 1, fs);
        fread(students, sizeof(Student), studentCount, fs);
        fclose(fs);
    }
    FILE *fc = fopen("courses.dat", "rb");
    if (fc != NULL)
    {
        fread(&courseCount, sizeof(int), 1, fc);
        fread(courses, sizeof(Course), courseCount, fc);
        fclose(fc);
    }
    else
    {
        initDefaultCourses();
        saveData();
    }
}

int findStudentIndex(const char *id)
{
    for (int i = 0; i < studentCount; i++)
    {
        if (strcmp(students[i].id, id) == 0)
            return i;
    }
    return -1;
}

int findCourseIndex(const char *code)
{
    for (int i = 0; i < courseCount; i++)
    {
        if (strcmp(courses[i].code, code) == 0)
            return i;
    }
    return -1;
}

void registerStudent()
{
    if (studentCount >= MAX_STUDENTS)
    {
        printf("Student database is full.\n");
        return;
    }
    Student s;
    printf("Enter Student ID: ");
    scanf(" %19[^\n]", s.id);
    if (findStudentIndex(s.id) != -1)
    {
        printf("Error: Student ID already exists.\n");
        return;
    }
    printf("Enter Full Name: ");
    scanf(" %49[^\n]", s.name);
    printf("Enter Father's Name: ");
    scanf(" %49[^\n]", s.parents.fatherName);
    printf("Enter Mother's Name: ");
    scanf(" %49[^\n]", s.parents.motherName);
    printf("Enter Parent Contact Number: ");
    scanf(" %19[^\n]", s.parents.contactNumber);
    printf("Enter Extracurricular Activities: ");
    scanf(" %149[^\n]", s.extracurricular);

    printf("Enter Number of Previously Completed Courses: ");
    scanf("%d", &s.completedCount);
    if (s.completedCount > MAX_COMPLETED)
        s.completedCount = MAX_COMPLETED;
    for (int i = 0; i < s.completedCount; i++)
    {
        printf("  Completed Course %d Code: ", i + 1);
        scanf(" %14[^\n]", s.completedCourses[i]);
    }

    s.enrolledCount = 0;
    printf("Enter Total Attendance (%%): ");
    scanf("%f", &s.totalAttendance);
    printf("Enter Cumulative CGPA: ");
    scanf("%f", &s.cumulativeCGPA);
    strcpy(s.registrationStatus, "Registered");

    students[studentCount++] = s;
    saveData();
    printf("Student registered successfully!\n");
}

void displayCourseAllocation(int sIdx)
{
    printf("\n--- Course List Allocation for %s (%s) ---\n", students[sIdx].name, students[sIdx].id);
    printf("%-10s | %-25s | %-12s | %-12s | %-10s | %-10s\n",
           "Code", "Title", "Availability", "Eligibility", "Completion", "Enrolled");
    printf("-------------------------------------------------------------------------------------------\n");

    for (int i = 0; i < courseCount; i++)
    {
        int seatsLeft = courses[i].maxSeats - courses[i].enrolledCount;
        char availStr[15];
        sprintf(availStr, "%d/%d", seatsLeft, courses[i].maxSeats);

        int isCompleted = 0;
        for (int c = 0; c < students[sIdx].completedCount; c++)
        {
            if (strcmp(students[sIdx].completedCourses[c], courses[i].code) == 0)
            {
                isCompleted = 1;
                break;
            }
        }

        int isEnrolled = 0;
        for (int e = 0; e < students[sIdx].enrolledCount; e++)
        {
            if (strcmp(students[sIdx].enrolledCourses[e], courses[i].code) == 0)
            {
                isEnrolled = 1;
                break;
            }
        }

        int isEligible = 0;
        if (strcmp(courses[i].prereq, "NONE") == 0)
        {
            isEligible = 1;
        }
        else
        {
            for (int c = 0; c < students[sIdx].completedCount; c++)
            {
                if (strcmp(students[sIdx].completedCourses[c], courses[i].prereq) == 0)
                {
                    isEligible = 1;
                    break;
                }
            }
        }

        printf("%-10s | %-25s | %-12s | %-12s | %-10s | %-10s\n",
               courses[i].code,
               courses[i].title,
               seatsLeft > 0 ? availStr : "Full",
               isEligible ? "Eligible" : "Prereq Req",
               isCompleted ? "Completed" : "No",
               isEnrolled ? "Yes" : "No");
    }
}

void addCourseToStudent()
{
    char id[20], code[15];
    printf("Enter Student ID: ");
    scanf(" %19[^\n]", id);
    int sIdx = findStudentIndex(id);
    if (sIdx == -1)
    {
        printf("Student not found.\n");
        return;
    }

    displayCourseAllocation(sIdx);
    printf("\nEnter Course Code to Add: ");
    scanf(" %14[^\n]", code);
    int cIdx = findCourseIndex(code);
    if (cIdx == -1)
    {
        printf("Invalid Course Code.\n");
        return;
    }

    if (courses[cIdx].enrolledCount >= courses[cIdx].maxSeats)
    {
        printf("Allocation Failed: No seats available.\n");
        return;
    }
    for (int i = 0; i < students[sIdx].completedCount; i++)
    {
        if (strcmp(students[sIdx].completedCourses[i], code) == 0)
        {
            printf("Allocation Failed: Course already completed.\n");
            return;
        }
    }
    for (int i = 0; i < students[sIdx].enrolledCount; i++)
    {
        if (strcmp(students[sIdx].enrolledCourses[i], code) == 0)
        {
            printf("Allocation Failed: Already enrolled in this course.\n");
            return;
        }
    }
    if (strcmp(courses[cIdx].prereq, "NONE") != 0)
    {
        int met = 0;
        for (int i = 0; i < students[sIdx].completedCount; i++)
        {
            if (strcmp(students[sIdx].completedCourses[i], courses[cIdx].prereq) == 0)
            {
                met = 1;
                break;
            }
        }
        if (!met)
        {
            printf("Allocation Failed: Prerequisite (%s) not completed.\n", courses[cIdx].prereq);
            return;
        }
    }
    if (students[sIdx].enrolledCount >= MAX_ENROLLED)
    {
        printf("Allocation Failed: Maximum semester course limit reached.\n");
        return;
    }

    strcpy(students[sIdx].enrolledCourses[students[sIdx].enrolledCount++], code);
    courses[cIdx].enrolledCount++;
    saveData();
    printf("Course %s added successfully!\n", code);
}

void deleteCourseFromStudent()
{
    char id[20], code[15];
    printf("Enter Student ID: ");
    scanf(" %19[^\n]", id);
    int sIdx = findStudentIndex(id);
    if (sIdx == -1)
    {
        printf("Student not found.\n");
        return;
    }

    printf("\nCurrently Enrolled Courses for %s (%s):\n", students[sIdx].name, students[sIdx].id);
    if (students[sIdx].enrolledCount == 0)
    {
        printf("  None\n");
        return;
    }
    for (int i = 0; i < students[sIdx].enrolledCount; i++)
    {
        int cIdx = findCourseIndex(students[sIdx].enrolledCourses[i]);
        if (cIdx != -1)
        {
            printf("  %d. %s - %s\n", i + 1, courses[cIdx].code, courses[cIdx].title);
        }
        else
        {
            printf("  %d. %s\n", i + 1, students[sIdx].enrolledCourses[i]);
        }
    }

    printf("\nEnter Course Code to Delete: ");
    scanf(" %14[^\n]", code);

    int foundPos = -1;
    for (int i = 0; i < students[sIdx].enrolledCount; i++)
    {
        if (strcmp(students[sIdx].enrolledCourses[i], code) == 0)
        {
            foundPos = i;
            break;
        }
    }
    if (foundPos == -1)
    {
        printf("Student is not enrolled in %s.\n", code);
        return;
    }

    for (int i = foundPos; i < students[sIdx].enrolledCount - 1; i++)
    {
        strcpy(students[sIdx].enrolledCourses[i], students[sIdx].enrolledCourses[i + 1]);
    }
    students[sIdx].enrolledCount--;

    int cIdx = findCourseIndex(code);
    if (cIdx != -1 && courses[cIdx].enrolledCount > 0)
    {
        courses[cIdx].enrolledCount--;
    }
    saveData();
    printf("Course %s dropped successfully!\n", code);
}

void updateStudentRecord()
{
    char id[20];
    printf("Enter Student ID to Update: ");
    scanf(" %19[^\n]", id);
    int sIdx = findStudentIndex(id);
    if (sIdx == -1)
    {
        printf("Student not found.\n");
        return;
    }

    int choice;
    printf("\n1. Update Parents Information\n");
    printf("2. Update Extracurricular Activities\n");
    printf("3. Update Student Status (Attendance, CGPA, Registration Status)\n");
    printf("Select option: ");
    scanf("%d", &choice);

    if (choice == 1)
    {
        printf("Enter New Father's Name: ");
        scanf(" %49[^\n]", students[sIdx].parents.fatherName);
        printf("Enter New Mother's Name: ");
        scanf(" %49[^\n]", students[sIdx].parents.motherName);
        printf("Enter New Parent Contact: ");
        scanf(" %19[^\n]", students[sIdx].parents.contactNumber);
    }
    else if (choice == 2)
    {
        printf("Enter Updated Extracurricular Activities: ");
        scanf(" %149[^\n]", students[sIdx].extracurricular);
    }
    else if (choice == 3)
    {
        printf("Enter Updated Total Attendance (%%): ");
        scanf("%f", &students[sIdx].totalAttendance);
        printf("Enter Updated Cumulative CGPA: ");
        scanf("%f", &students[sIdx].cumulativeCGPA);
        printf("Enter Updated Registration Status (Registered/Pending/On Hold): ");
        scanf(" %19[^\n]", students[sIdx].registrationStatus);
    }
    else
    {
        printf("Invalid option.\n");
        return;
    }
    saveData();
    printf("Record updated successfully!\n");
}

void viewStudentProfile()
{
    char id[20];
    printf("Enter Student ID: ");
    scanf(" %19[^\n]", id);
    int sIdx = findStudentIndex(id);
    if (sIdx == -1)
    {
        printf("Student not found.\n");
        return;
    }

    Student *s = &students[sIdx];
    printf("\n====================================================\n");
    printf("STUDENT PROFILE & STATUS REPORT\n");
    printf("====================================================\n");
    printf("Student ID          : %s\n", s->id);
    printf("Name                : %s\n", s->name);
    printf("Father's Name       : %s\n", s->parents.fatherName);
    printf("Mother's Name       : %s\n", s->parents.motherName);
    printf("Parent Contact      : %s\n", s->parents.contactNumber);
    printf("Extracurricular     : %s\n", s->extracurricular);
    printf("----------------------------------------------------\n");
    printf("Total Attendance    : %.2f%%\n", s->totalAttendance);
    printf("Cumulative CGPA     : %.2f\n", s->cumulativeCGPA);
    printf("Registration Status : %s\n", s->registrationStatus);
    printf("Enrolled Courses    : ");
    if (s->enrolledCount == 0)
    {
        printf("None");
    }
    else
    {
        for (int i = 0; i < s->enrolledCount; i++)
        {
            printf("%s ", s->enrolledCourses[i]);
        }
    }
    printf("\n====================================================\n");
    displayCourseAllocation(sIdx);
}

void markCourseCompleted()
{
    char id[20], code[15];
    printf("Enter Student ID: ");
    scanf(" %19[^\n]", id);
    int sIdx = findStudentIndex(id);
    if (sIdx == -1)
    {
        printf("Student not found.\n");
        return;
    }

    printf("\nCurrently Enrolled Courses for %s (%s):\n", students[sIdx].name, students[sIdx].id);
    if (students[sIdx].enrolledCount == 0)
    {
        printf("  None (you can still enter any valid course code below)\n");
    }
    else
    {
        for (int i = 0; i < students[sIdx].enrolledCount; i++)
        {
            int cIdx = findCourseIndex(students[sIdx].enrolledCourses[i]);
            if (cIdx != -1)
            {
                printf("  %d. %s - %s\n", i + 1, courses[cIdx].code, courses[cIdx].title);
            }
            else
            {
                printf("  %d. %s\n", i + 1, students[sIdx].enrolledCourses[i]);
            }
        }
    }

    printf("\nEnter Course Code to Mark as Completed: ");
    scanf(" %14[^\n]", code);
    int cIdx = findCourseIndex(code);
    if (cIdx == -1)
    {
        printf("Invalid Course Code.\n");
        return;
    }

    for (int i = 0; i < students[sIdx].completedCount; i++)
    {
        if (strcmp(students[sIdx].completedCourses[i], code) == 0)
        {
            printf("Course %s is already marked as completed.\n", code);
            return;
        }
    }

    if (students[sIdx].completedCount >= MAX_COMPLETED)
    {
        printf("Completed course limit reached.\n");
        return;
    }

    strcpy(students[sIdx].completedCourses[students[sIdx].completedCount++], code);

    int enrolledPos = -1;
    for (int i = 0; i < students[sIdx].enrolledCount; i++)
    {
        if (strcmp(students[sIdx].enrolledCourses[i], code) == 0)
        {
            enrolledPos = i;
            break;
        }
    }
    if (enrolledPos != -1)
    {
        for (int i = enrolledPos; i < students[sIdx].enrolledCount - 1; i++)
        {
            strcpy(students[sIdx].enrolledCourses[i], students[sIdx].enrolledCourses[i + 1]);
        }
        students[sIdx].enrolledCount--;
        if (courses[cIdx].enrolledCount > 0)
        {
            courses[cIdx].enrolledCount--;
        }
    }

    saveData();
    printf("Course %s marked as completed!\n", code);
}

int main()
{
    loadData();
    int choice;
    while (1)
    {
        printf("\n=== STUDENT MANAGEMENT SYSTEM (3-PERSON EDITION) ===\n");
        printf("1. Student Registration\n");
        printf("2. Course Add\n");
        printf("3. Course Delete\n");
        printf("4. Update Record (Parents / Extracurricular / Status)\n");
        printf("5. View Student Profile, Allocation & Status\n");
        printf("6. Mark Course as Completed\n");
        printf("0. Exit\n");
        printf("Enter choice: ");
        if (scanf("%d", &choice) != 1)
            break;

        switch (choice)
        {
        case 1:
            registerStudent();
            break;
        case 2:
            addCourseToStudent();
            break;
        case 3:
            deleteCourseFromStudent();
            break;
        case 4:
            updateStudentRecord();
            break;
        case 5:
            viewStudentProfile();
            break;
        case 6:
            markCourseCompleted();
            break;
        case 0:
            printf("Exiting system...\n");
            return 0;
        default:
            printf("Invalid choice.\n");
        }
    }
    return 0;
}