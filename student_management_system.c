#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
/*
    Student details -
        1. Name
        2. Branch
        3. Contact number
        4. Email ID
        5. Roll number
        6. Year & Semester

    Functionalities -
        1. Add record
        2. Delete record
        3. Update record
        4. Search by roll number, name or branch
        5. Display all records in the specified branch
*/

const char *STUDENT_DATA = "student_data.dat";

void add_record(void);
void update_record(void);
void delete_record(void);
void search_record(void);
void display_all_records_in_the_branch(void);
int strcmp_custom(char *s1, char *s2);

typedef struct
{
    int roll_no, year, semester;
    char name[100];
    char branch[100];
    char contact_no[20];
    char email_id[100];
} Student;

int main()
{
    int choice;
    while (1)
    {
        printf("\n*** Student Management System ***");
        printf("\n1. Add student record");
        printf("\n2. Update student record");
        printf("\n3. Delete student record");
        printf("\n4. Search student record");
        printf("\n5. Display all records of a specific branch");
        printf("\n6. Exit");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);
        switch (choice)
        {
        case 1:
            add_record();
            break;

        case 2:
            update_record();
            break;

        case 3:
            delete_record();
            break;

        case 4:
            search_record();
            break;

        case 5:
            display_all_records_in_the_branch();
            break;
        
        case 6:
            printf("Closing records...");
            return 0;

        default:
            printf("Invalid choice !");
        }
    }
}

int strcmp_custom(char *s1, char *s2){
    while(*s1 && *s2){
        char c1 = tolower((unsigned char) *s1);
        char c2 = tolower((unsigned char) *s2);

        if(c1!=c2){
            return (c1-c2);
        }
        s1++;
        s2++;
    }
    return (tolower((unsigned char) *s1) - tolower((unsigned char) *s2));
}

void add_record(void)
{
    FILE *file = fopen(STUDENT_DATA, "ab+");
    if (file == NULL)
    {
        printf("\nUnable to insert new record.");
        fclose(file);
        return;
    }

    Student student;
    char c;
    do
    {
        c = getchar();
    } while (c != '\n' && c != EOF);

add_record_operation:
    printf("Enter name of student: ");
    fgets(student.name, sizeof(student.name), stdin);
    int index = strcspn(student.name, "\n");
    student.name[index] = '\0';

    printf("Enter branch of student: ");
    fgets(student.branch, sizeof(student.branch), stdin);
    student.branch[strcspn(student.branch, "\n")] = '\0';

    printf("Enter year of study of the student: ");
    scanf("%d", &(student.year));
    printf("Enter semester: ");
    scanf("%d", &(student.semester));

    printf("Enter roll number of student: ");
    scanf("%d", &(student.roll_no));

    char temp;
    do
    {
        temp = getchar();
    } while (temp != '\n' && temp != EOF);

    printf("Enter email ID of student: ");
    fgets(student.email_id, sizeof(student.email_id), stdin);
    student.email_id[strcspn(student.email_id, "\n")] = '\0';

contact_label:
    printf("Enter contact number of student: ");
    fgets(student.contact_no, sizeof(student.contact_no), stdin);
    student.contact_no[strcspn(student.contact_no, "\n")] = '\0';
    if (strlen(student.contact_no) > 10 || strlen(student.contact_no) < 10)
    {
        printf("\nInvalid contact number ! Re-enter the number");
        goto contact_label;
    }

    fwrite(&student, sizeof(Student), 1, file);
    fclose(file);
    file = NULL;

    printf("\n%s : Record added successfully", student.name);

    fclose(file);
    file = NULL;
    printf("\n");
    return;
}

void delete_record(void)
{
    FILE *file = fopen(STUDENT_DATA, "rb+");
    if (file == NULL)
    {
        fclose(file);
        printf("There was some error opening the file. Please try again.");
        return;
    }

    Student student;
    char stu_name[100];

    char c;
    do
    {
        c = getchar();
    } while (c != '\n' && c != EOF);

    printf("Enter the name of the student: ");
    fgets(stu_name, sizeof(stu_name), stdin);
    stu_name[strcspn(stu_name, "\n")] = '\0';

    int found = 0;
    while (fread(&student, sizeof(student), 1, file))
    {
        if (strcmp_custom(student.name, stu_name) == 0)
        {
            found = 1;
            printf("\nStudent details: \n");
            printf("Name: %s\n", student.name);
            printf("Contant number: %s\n", student.contact_no);
            printf("Email ID: %s\n", student.email_id);
            printf("Branch: %s\n", student.branch);
            printf("Year/Semester: %d/%d\n\n", student.year, student.semester);
        }
    }

    if (!found)
    {
        printf("No record(s) found !");
        fclose(file);
        file = NULL;
        return;
    }

    char choice[4];

choice_selection:
    printf("\nDo you want to delete this record ? (YES/NO): ");
    scanf("%s", &choice);

    if (strcmp_custom(choice, "NO") == 0)
    {
        fclose(file);
        file = NULL;
        return;
    }
    else if (strcmp_custom(choice, "YES") == 0)
    {
        rewind(file);
        FILE *temp = fopen("temp.dat", "wb");
        if (temp == NULL)
        {
            printf("File not found");
            fclose(temp);
            return;
        }
        while (fread(&student, sizeof(student), 1, file))
        {
            if (strcmp(student.name, stu_name) != 0)
            {
                fwrite(&student, sizeof(student), 1, temp);
            }
        }

        fclose(file);
        fclose(temp);

        remove(STUDENT_DATA);
        rename("temp.dat", STUDENT_DATA);

        printf("\n%s: Record deleted successfully !", stu_name);
        return;
    }
    else
    {
        printf("Invalid choice ! Please re-enter\n");
        goto choice_selection;
    }

    fclose(file);
    file = NULL;
    printf("\n");
    return;
}

void update_record(void)
{
    FILE *file = fopen(STUDENT_DATA, "rb+");
    if (file == NULL)
    {
        printf("Unable to open the records. Sorry for the inconvenience..\n");
        return;
    }

    Student student;

    int roll_no, found = 0;
    char branch[20];

    printf("Enter the branch: ");
    scanf("%s", &branch);
    branch[strcspn(branch, "\n")] = '\0';

    printf("Branch: %s\n", branch);
    printf("Enter roll number: ");
    scanf("%d", &roll_no);

    char c;
    do
    {
        c = getchar();
    } while (c != '\n' && c != EOF);

    while (fread(&student, sizeof(student), 1, file))
    {
        if (student.roll_no == roll_no && strcmp_custom(student.branch, branch) == 0)
        {
            found = 1;
            printf("\n*** Current Record ***\n");
            printf("Name: %s\n", student.name);
            printf("Contant number: %s\n", student.contact_no);
            printf("Email ID: %s\n", student.email_id);
            printf("Branch: %s\n", student.branch);
            printf("Year/Semester: %d/%d\n\n", student.year, student.semester);

            printf("\nWhat do you want to update?\n");
            printf("1. Name\n2. Branch\n3. Email\n4. Contact\n5. Year/Semester\n");
            printf("Enter choice: ");

            int choice;
            scanf("%d", &choice);

            char temp;
            do
            {
                temp = getchar();
            } while (temp != '\n' && temp != EOF);

            switch (choice)
            {
            case 1:
                printf("Enter new name: ");
                fgets(student.name, sizeof(student.name), stdin);
                student.name[strcspn(student.name, "\n")] = '\0';
                break;

            case 2:
                printf("Enter new branch: ");
                fgets(student.branch, sizeof(student.branch), stdin);
                student.branch[strcspn(student.branch, "\n")] = '\0';
                break;

            case 3:
                printf("Enter new email: ");
                fgets(student.email_id, sizeof(student.email_id), stdin);
                student.email_id[strcspn(student.email_id, "\n")] = '\0';
                break;

            case 4:
                printf("Enter new contact number: ");
                fgets(student.contact_no, sizeof(student.contact_no), stdin);
                student.contact_no[strcspn(student.contact_no, "\n")] = '\0';
                break;

            case 5:
                printf("Enter new year: ");
                scanf("%d", &student.year);
                printf("Enter new semester: ");
                scanf("%d", &student.semester);
                break;

            default:
                printf("Invalid choice!\n");
                fclose(file);
                return;
            }

            fseek(file, -sizeof(student), SEEK_CUR);

            fwrite(&student, sizeof(student), 1, file);
            printf("\nRecord updated successfully !\n");
            fclose(file);
        }
    }

    if (!found)
    {
        printf("Record not found !");
    }

    char return_dashboard[5] = "";

    fclose(file);
    file = NULL;
    printf("\n");
    return;
}

void search_record(void)
{
    FILE *file = fopen(STUDENT_DATA, "rb");
    if (file == NULL)
    {
        printf("\nUnable to open records");
        fclose(file);
    }

    Student student;
    int choice, found = 0;

    int roll_no = -1;
    char branch[12] = "";
    char name[100] = "";

search_again:
    printf("\nSearch by:\n1. Roll No\n2. Name\n3. Branch\n");
    printf("Enter your choice code: ");
    scanf("%d", &choice);

    char c;
    do
    {
        c = getchar();
    } while (c != '\n' && c != EOF);

    if (choice == 1)
    {
        printf("Enter roll number: ");
        scanf("%d", &roll_no);
    }
    else if (choice == 2)
    {
        printf("Enter name: ");
        fgets(name, sizeof(name), stdin);
        name[strcspn(name, "\n")] = '\0';
    }
    else if (choice == 3)
    {
        printf("Enter branch: ");
        fgets(branch, sizeof(branch), stdin);
        branch[strcspn(branch, "\n")] = '\0';
    }
    else
    {
        printf("Invalid choice\n");
        fclose(file);
        return;
    }

    while (fread(&student, sizeof(student), 1, file))
    {
        int match = 0;
        if (choice == 1 && student.roll_no == roll_no)
            match = 1;

        if (choice == 2 && strcmp_custom(student.name, name) == 0)
            match = 1;

        if (choice == 3 && strcmp_custom(student.branch, branch) == 0)
            match = 1;

        if (match)
        {
            found = 1;
            printf("\n**** Student details **** \n");
            printf("Name: %s\n", student.name);
            printf("Contant number: %s\n", student.contact_no);
            printf("Email ID: %s\n", student.email_id);
            printf("Branch: %s\n", student.branch);
            printf("Year/Semester: %d/%d\n\n", student.year, student.semester);
        }
    }

    if (!found)
    {
        printf("\nRecord not found!");
    }

    char return_dashboard[5] = "";
label:
    printf("\nReturn to main dashboard ? (YES/NO): ");
    scanf("%s", &return_dashboard);
    if (strcmp_custom(return_dashboard, "YES")==0)
    {
        return;
    }
    else if (strcmp_custom(return_dashboard, "NO") == 0)
    {
        rewind(file);
        goto search_again;
    }
    else
    {
        printf("Invalid choice !\nEnter again");
        goto label;
    }

    fclose(file);
    file = NULL;
    printf("\n");
    return;
}

void display_all_records_in_the_branch(void)
{
    FILE *file = fopen(STUDENT_DATA, "rb");
    if (file == NULL)
    {
        printf("Unable to open the records. Sorry for the inconvenience..");
        fclose(file);
    }

    Student student;
    int found = 0, serial_no = 1;

    char branch[100] = "";

    printf("\nEnter the branch: ");
    scanf("%s", &branch);

    printf("\n**** Student details **** \n");
    while (fread(&student, sizeof(student), 1, file))
    {
        if (strcmp_custom(branch, student.branch) == 0)
        {
            found = 1;
            printf("%d.\n", serial_no++);
            printf("Name: %s\n", student.name);
            printf("Contant number: %s\n", student.contact_no);
            printf("Email ID: %s\n", student.email_id);
            printf("Branch: %s\n", student.branch);
            printf("Year/Semester: %d/%d\n\n", student.year, student.semester);
        }
    }

    if (!found)
    {
        printf("No records found !");
    }
    fclose(file);
    file = NULL;
    printf("\n");
    return;
}