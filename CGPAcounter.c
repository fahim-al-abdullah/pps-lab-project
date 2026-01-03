#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>

#define MAX_COURSES 6
#define MAX_SEMESTERS 12
#define MAX_STUDENTS 100

struct Course
{
    char name[100];
    double credit;
    double marks;
};

struct Semester
{
    struct Course courses[MAX_COURSES];
    int numCourses;
    double sgpa;
};

struct Student
{
    char name[100];
    char ID[20];
    char department[50];
    struct Semester semesters[MAX_SEMESTERS];
    int totalSemesters;
    int maxSemestersAllowed;
    double cgpa;
};

struct Student students[MAX_STUDENTS];
int studentCount = 0;

void loadingScreen()
{
    system("cls");
    printf("System is Loading");
    for(int i=0; i<6; i++)
    {
        printf(".");
        Sleep(400);
    }
    system("cls");
}

double getGradePoint(double marks)
{
    if (marks >= 80) return 4.0;
    else if (marks >= 75) return 3.75;
    else if (marks >= 70) return 3.5;
    else if (marks >= 65) return 3.25;
    else if (marks >= 60) return 3.0;
    else if (marks >= 55) return 2.75;
    else if (marks >= 50) return 2.5;
    else if (marks >= 45) return 2.25;
    else if (marks >= 40) return 2.0;
    else return 0.0;
}


//calculate SGPA function
void calculateSGPA(struct Student *student, int semesterIndex)
{
    double totalGradePoints = 0, totalCredits = 0;
    for (int i = 0; i < student->semesters[semesterIndex].numCourses; i++)
    {
        double gp = getGradePoint(student->semesters[semesterIndex].courses[i].marks);
        double credit = student->semesters[semesterIndex].courses[i].credit;
        totalGradePoints += gp * credit;
        totalCredits += credit;
    }
    student->semesters[semesterIndex].sgpa = (totalCredits == 0) ? 0 : totalGradePoints / totalCredits;
}


//Calculate CGPA
void calculateCGPA(struct Student *student)
{
    double totalGradePoints = 0, totalCredits = 0;
    for (int i = 0; i < student->totalSemesters; i++)
    {
        for (int j = 0; j < student->semesters[i].numCourses; j++)
        {
            double gp = getGradePoint(student->semesters[i].courses[j].marks);
            double credit = student->semesters[i].courses[j].credit;
            totalGradePoints += gp * credit;
            totalCredits += credit;
        }
    }
    student->cgpa = (totalCredits == 0) ? 0 : totalGradePoints / totalCredits;
}


//Semester Data input
void inputSemesterData(struct Student *student, int semesterIndex)
{
    system("cls");
    printf("========== Semester %d ==========\n", semesterIndex + 1);
    printf("Enter number of courses (max %d): ", MAX_COURSES);
    scanf("%d", &student->semesters[semesterIndex].numCourses);
    getchar();

    if(student->semesters[semesterIndex].numCourses < 1 || student->semesters[semesterIndex].numCourses > MAX_COURSES)
    {
        printf("Invalid number of courses! Max allowed is %d.\n", MAX_COURSES);
        system("pause");
        semesterIndex--; // redo this semester input
        return;
    }

    for (int i = 0; i < student->semesters[semesterIndex].numCourses; i++)
    {
        printf("\nCourse %d name: ", i + 1);
        fgets(student->semesters[semesterIndex].courses[i].name, sizeof(student->semesters[semesterIndex].courses[i].name), stdin);
        strtok(student->semesters[semesterIndex].courses[i].name, "\n");

        printf("Credit hours: ");
        scanf("%lf", &student->semesters[semesterIndex].courses[i].credit);

        printf("Obtained marks: ");
        scanf("%lf", &student->semesters[semesterIndex].courses[i].marks);
        getchar();
    }
    calculateSGPA(student, semesterIndex);
}


//Save Data to .txt file
void SaveToFile()
{
    FILE *fp = fopen("student_data.txt", "w");
    if (fp == NULL)
    {
        printf("File could not be opened!\n");
        system("pause");
        return;
    }

    for (int i = 0; i < studentCount; i++)
    {
        struct Student *s = &students[i];
        fprintf(fp, "Name: %s\nID: %s\nDepartment: %s\nTotal Semesters: %d\nMax Semesters Allowed: %d\nCGPA: %.2lf\n",
                s->name, s->ID, s->department, s->totalSemesters, s->maxSemestersAllowed, s->cgpa);
        for (int j = 0; j < s->totalSemesters; j++)
        {
            fprintf(fp, "  Semester %d SGPA: %.2lf\n", j + 1, s->semesters[j].sgpa);
            for (int k = 0; k < s->semesters[j].numCourses; k++)
            {
                struct Course *c = &s->semesters[j].courses[k];
                fprintf(fp, "    Course: %s | Credit: %.2lf | Marks: %.2lf\n", c->name, c->credit, c->marks);
            }
        }
        fprintf(fp, "\n");
    }

    fclose(fp);
    printf("Data saved to student_data.txt successfully!\n");
    system("pause");
}


//Add student
void AddStudent()
{
    struct Student s;
    int choice;

    system("cls");
    printf("========== Student Information ==========\n");
    printf("Enter Student Name: ");
    fgets(s.name, sizeof(s.name), stdin);
    strtok(s.name, "\n");

    printf("Enter Student ID: ");
    fgets(s.ID, sizeof(s.ID), stdin);
    strtok(s.ID, "\n");

    printf("Enter Department: ");
    fgets(s.department, sizeof(s.department), stdin);
    strtok(s.department, "\n");

    printf("\nChoose Your Semester System:\n");
    printf("1. 8 Semesters\n");
    printf("2. 12 Semesters\n");
    printf("Choice: ");

    scanf("%d", &choice);

    if (choice == 1) s.maxSemestersAllowed = 8;
    else if (choice == 2) s.maxSemestersAllowed = 12;
    else
    {
        printf("Invalid input!\n");
        system("pause");
        return;
    }

    printf("Completed Semesters: ");
    scanf("%d", &s.totalSemesters);
    getchar();

    if (s.totalSemesters < 1 || s.totalSemesters > s.maxSemestersAllowed)
    {
        printf("Invalid number of semesters!\n");
        system("pause");
        return;
    }

    for (int i = 0; i < s.totalSemesters; i++)
    {
        inputSemesterData(&s, i);
    }

    calculateCGPA(&s);
    students[studentCount++] = s;
    printf("\nStudent added successfully!\n");
    system("pause");
}

//Search Student
void SearchStudent()
{
    char id[20];
    int found = 0;
    system("cls");
    printf("Enter Student ID to search: ");
    fgets(id, sizeof(id), stdin);
    strtok(id, "\n");

    for (int i = 0; i < studentCount; i++)
    {
        if (strcmp(students[i].ID, id) == 0)
        {
            printf("\nStudent Name: %s\n", students[i].name);
            printf("ID: %s\nDepartment: %s\n", students[i].ID, students[i].department);
            for (int j = 0; j < students[i].totalSemesters; j++)
            {
                printf("\n-- Semester %d SGPA: %.2lf", j + 1, students[i].semesters[j].sgpa);
            }
            printf("\n\nCGPA: %.2lf\n", students[i].cgpa);
            found = 1;
            break;
        }
    }
    if (found==0)
    {
        printf("Student not found!\n");
    }
    system("pause");
}


//Function of main menu
void MainMenu()
{

    system("cls");
    printf(" -------------------------------------------\n");
    printf("|                Main Menu                  |\n");
    printf(" -------------------------------------------\n");
    printf("| 1. Add Student Information                |\n");
    printf("| 2. Search Student by ID and View Results  |\n");
    printf("| 3. Save All Student Data to File          |\n");
    printf("| 4. Exit                                   |\n");
    printf(" -------------------------------------------\n");
    printf("            Enter Your Choice: ");



}

//End screen
void end()
{
    system("cls");
    printf("System is closing");
    for(int i=0 ; i<5 ; i++)
    {
        printf(".");
        Sleep(250);
    }
    system("cls");
}

//Main function start here
int main()
{
    //loadingScreen();
    int choice;
    while (1)
    {
        MainMenu();

        scanf("%d", &choice);
        getchar();

        if (choice == 1) AddStudent();
        else if (choice == 2) SearchStudent();
        else if (choice == 3) SaveToFile();
        else if (choice == 4)
        {
            end();
            break;
        }
        else
        {
            printf("Invalid choice!\n");
            system("pause");
        }
    }
    return 0;
}


