#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Student
{
    int roll;
    char name[50];
    float marks;
};
void addStudent();
void displayStudents();
void searchStudent();
void updateStudent();
void deleteStudent();
int main()
{
    int choice;

    while (1)
    {
        printf("\n====================================");
        printf("\n   STUDENT MANAGEMENT SYSTEM");
        printf("\n====================================");
        printf("\n1. Add Student");
        printf("\n2. Display All Students");
        printf("\n3. Search Student");
        printf("\n4. Update Student");
        printf("\n5. Delete Student");
        printf("\n6. Exit");
        printf("\nEnter your choice: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("\nInvalid Input! Please enter a number.\n");

            while(getchar() != '\n');
            continue;
        }

        switch(choice)
        {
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
                updateStudent();
                break;

            case 5:
                deleteStudent();
                break;

            case 6:
                printf("\nThank You!\n");
                exit(0);

            default:
                printf("\nInvalid Choice! Please enter 1-6.\n");
        }
    }

    return 0;
}
void addStudent()
{
    FILE *fp;
    struct Student s;

    fp = fopen("students.dat", "ab");

    if(fp == NULL)
    {
        printf("Error opening file!\n");
        return;
    }

    printf("\nEnter Roll Number: ");
    scanf("%d", &s.roll);

    printf("Enter Name: ");
    scanf(" %[^\n]", s.name);

    printf("Enter Marks: ");
    scanf("%f", &s.marks);

    fwrite(&s, sizeof(s), 1, fp);

    fclose(fp);

    printf("\nStudent Record Added Successfully!\n");
}
void displayStudents()
{
    FILE *fp;
    struct Student s;

    fp = fopen("students.dat", "rb");

    if(fp == NULL)
    {
        printf("\nNo Records Found!\n");
        return;
    }

    printf("\n=========== STUDENT RECORDS ===========\n");

    while(fread(&s, sizeof(s), 1, fp))
    {
        printf("\nRoll No : %d", s.roll);
        printf("\nName    : %s", s.name);
        printf("\nMarks   : %.2f", s.marks);
        printf("\n-----------------------------------");
    }

    fclose(fp);
}
void searchStudent()
{
    FILE *fp;
    struct Student s;
    int roll, found = 0;

    fp = fopen("students.dat", "rb");

    if(fp == NULL)
    {
        printf("\nNo Records Found!\n");
        return;
    }

    printf("\nEnter Roll Number to Search: ");
    scanf("%d", &roll);

    while(fread(&s, sizeof(s), 1, fp))
    {
        if(s.roll == roll)
        {
            printf("\nStudent Found!\n");
            printf("Roll No : %d\n", s.roll);
            printf("Name    : %s\n", s.name);
            printf("Marks   : %.2f\n", s.marks);

            found = 1;
            break;
        }
    }

    if(!found)
    {
        printf("\nStudent Record Not Found!\n");
    }

    fclose(fp);
}
void updateStudent()
{
    FILE *fp;
    struct Student s;
    int searchRoll, found = 0;
    char choice;

    fp = fopen("students.dat", "rb+");

    if(fp == NULL)
    {
        printf("\nNo Records Found!\n");
        return;
    }

    printf("\n========= AVAILABLE STUDENTS =========\n");

    while(fread(&s, sizeof(s), 1, fp))
    {
        printf("\nRoll No : %d", s.roll);
        printf("\nName    : %s", s.name);
        printf("\nMarks   : %.2f", s.marks);
        printf("\n----------------------------------");
    }

    rewind(fp);

    printf("\n\nEnter Roll Number to Update: ");
    scanf("%d", &searchRoll);

    while(fread(&s, sizeof(s), 1, fp))
    {
        if(s.roll == searchRoll)
        {
            found = 1;

            printf("\nCurrent Details:");
            printf("\nRoll No : %d", s.roll);
            printf("\nName    : %s", s.name);
            printf("\nMarks   : %.2f\n", s.marks);

            printf("\nChange Roll Number? (Y/N): ");
            scanf(" %c", &choice);

            if(choice == 'Y' || choice == 'y')
            {
                printf("Enter New Roll Number: ");
                scanf("%d", &s.roll);
            }

            printf("Change Name? (Y/N): ");
            scanf(" %c", &choice);

            if(choice == 'Y' || choice == 'y')
            {
                printf("Enter New Name: ");
                scanf(" %[^\n]", s.name);
            }

            printf("Change Marks? (Y/N): ");
            scanf(" %c", &choice);

            if(choice == 'Y' || choice == 'y')
            {
                printf("Enter New Marks: ");
                scanf("%f", &s.marks);
            }

            fseek(fp, -sizeof(s), SEEK_CUR);
            fwrite(&s, sizeof(s), 1, fp);

            printf("\nRecord Updated Successfully!\n");
            break;
        }
    }

    if(!found)
    {
        printf("\nStudent Record Not Found!\n");
    }

    fclose(fp);
}
void deleteStudent()
{
    FILE *fp, *temp;
    struct Student s;
    int roll, found = 0;

    fp = fopen("students.dat", "rb");

    if(fp == NULL)
    {
        printf("\nNo Records Found!\n");
        return;
    }

    printf("\n========= AVAILABLE STUDENTS =========\n");

    while(fread(&s, sizeof(s), 1, fp))
    {
        printf("\nRoll No : %d", s.roll);
        printf("\nName    : %s", s.name);
        printf("\nMarks   : %.2f", s.marks);
        printf("\n----------------------------------");
    }

    rewind(fp);

    temp = fopen("temp.dat", "wb");

    printf("\n\nEnter Roll Number to Delete: ");
    scanf("%d", &roll);

    while(fread(&s, sizeof(s), 1, fp))
    {
        if(s.roll == roll)
        {
            found = 1;
            continue;
        }

        fwrite(&s, sizeof(s), 1, temp);
    }

    fclose(fp);
    fclose(temp);

    remove("students.dat");
    rename("temp.dat", "students.dat");

    if(found)
    {
        printf("\nRecord Deleted Successfully!\n");
    }
    else
    {
        printf("\nStudent Record Not Found!\n");
    }
}