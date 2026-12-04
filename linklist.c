// Linked List Implementation
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ATTEMPTS 5

struct studentinfo
{
    unsigned int rollno;
    char name[50];
    struct studentinfo *next;
};
struct studentinfo *overhead = NULL;
int isNumber(char str[])
{
    int i;
    if (str[0] == '\0')
        return 0;
    for (i = 0; str[i] != '\0'; i++)
    {
        if (!isdigit(str[i]))
            return 0;
    }
    return 1;
}
int isValidName(char str[])
{
    int i;
    if (str[0] == '\0')
        return 0;
    for (i = 0; str[i] != '\0'; i++)
    {
        if (!isalpha(str[i]) && str[i] != ' ')
            return 0;
    }
    return 1;
}
int rollExists(unsigned int roll)
{
    struct studentinfo *temp = overhead;
    while (temp != NULL)
    {
        if (temp->rollno == roll)
            return 1;
        temp = temp->next;
    }
    return 0;
}
void clearInput()
{
    char ch;

    while ((ch = getchar()) != '\n' && ch != EOF)
        ;
}
void create()
{
    struct studentinfo *newstd, *temp;
    char input[100];
    char choice;
    int attempts;
    int valid;
    while (1)
    {
        newstd = (struct studentinfo *)malloc(sizeof(struct studentinfo));
        if (newstd == NULL)
        {
            printf("Memory allocation failed.\n");
            return;
        }
        valid = 0;
        for (attempts = 0; attempts < MAX_ATTEMPTS; attempts++)
        {
            printf("Enter Roll Number (Attempt %d of %d): ", attempts + 1, MAX_ATTEMPTS);
            if (!fgets(input, sizeof(input), stdin))
            {
                printf("Input error.\n");
                continue;
            }
            input[strcspn(input, "\n")] = '\0';
            if (!isNumber(input))
            {
                printf("Invalid roll number! Enter numbers only.\n");
                continue;
            }
            newstd->rollno = atoi(input);
            if (newstd->rollno == 0)
            {
                printf("Invalid roll number! Roll number must be positive.\n");
                continue;
            }
            if (rollExists(newstd->rollno))
            {
                printf("Roll number already exists! Enter a different roll number.\n");
                continue;
            }
            valid = 1;
            break;
        }
        if (!valid)
        {
            printf("Maximum attempts reached. Returning to menu.\n");
            free(newstd);
            return;
        }
        valid = 0;
        for (attempts = 0; attempts < MAX_ATTEMPTS; attempts++)
        {
            printf("Enter Name (Attempt %d of %d): ", attempts + 1, MAX_ATTEMPTS);
            if (!fgets(newstd->name, sizeof(newstd->name), stdin))
            {
                printf("Input error.\n");
                continue;
            }
            newstd->name[strcspn(newstd->name, "\n")] = '\0';
            if (strlen(newstd->name) == 0)
            {
                printf("Name cannot be empty.\n");
                continue;
            }
            if (!isValidName(newstd->name))
            {
                printf("Invalid name! Use alphabets and spaces only.\n");
                continue;
            }
            valid = 1;
            break;
        }
        if (!valid)
        {
            printf("Maximum attempts reached. Returning to menu.\n");
            free(newstd);
            return;
        }
        newstd->next = NULL;
        if (overhead == NULL)
        {
            overhead = newstd;
        }
        else
        {
            temp = overhead;
            while (temp->next != NULL)
            {
                temp = temp->next;
            }
            temp->next = newstd;
        }
        printf("Student record added successfully.\n");
        valid = 0;
        for (attempts = 0; attempts < MAX_ATTEMPTS; attempts++)
        {
            printf("Do you want to add another student? (y/n) (Attempt %d of %d): ", attempts + 1, MAX_ATTEMPTS);
            if (scanf(" %c", &choice) != 1)
            {
                printf("Input error.\n");
                continue;
            }
            clearInput();
            if (choice == 'y' || choice == 'Y' ||
                choice == 'n' || choice == 'N')
            {
                valid = 1;
                break;
            }
            printf("Invalid choice! Please enter y or n.\n");
        }
        if (!valid)
        {
            printf("Maximum attempts reached. Not adding more students.\n");
            choice = 'n';
        }
        if (choice == 'n' || choice == 'N')
            break;
    }
    printf("Student records created successfully.\n");
}
void read()
{
    struct studentinfo *temp;
    if (overhead == NULL)
    {
        printf("No student records found.\n");
        return;
    }
    temp = overhead;
    printf("\n===== STUDENT RECORDS =====\n");
    while (temp != NULL)
    {
        printf("Roll Number: %u\n", temp->rollno);
        printf("Name       : %s\n", temp->name);
        printf("---------------------------\n");
        temp = temp->next;
    }
}
void update()
{
    struct studentinfo *temp;
    char input[100];
    char newName[50];
    unsigned int roll = 0;
    int attempts;
    int valid;
    if (overhead == NULL)
    {
        printf("No student records found.\n");
        return;
    }
    valid = 0;
    for (attempts = 0; attempts < MAX_ATTEMPTS; attempts++)
    {
        printf("Enter Roll Number to update (Attempt %d of %d): ", attempts + 1, MAX_ATTEMPTS);
        if (!fgets(input, sizeof(input), stdin))
        {
            printf("Input error.\n");
            continue;
        }
        input[strcspn(input, "\n")] = '\0';
        if (!isNumber(input))
        {
            printf("Invalid roll number! Enter numbers only.\n");
            continue;
        }
        roll = atoi(input);
        if (roll == 0)
        {
            printf("Invalid roll number! Enter a positive number.\n");
            continue;
        }
        valid = 1;
        break;
    }
    if (!valid)
    {
        printf("Maximum attempts reached. Returning to menu.\n");
        return;
    }
    temp = overhead;
    while (temp != NULL)
    {
        if (temp->rollno == roll)
        {
            valid = 0;
            for (attempts = 0; attempts < MAX_ATTEMPTS; attempts++)
            {
                printf("Enter new Name (Attempt %d of %d): ", attempts + 1, MAX_ATTEMPTS);
                if (!fgets(newName, sizeof(newName), stdin))
                {
                    printf("Input error.\n");
                    continue;
                }
                newName[strcspn(newName, "\n")] = '\0';
                if (strlen(newName) == 0)
                {
                    printf("Name cannot be empty.\n");
                    continue;
                }
                if (!isValidName(newName))
                {
                    printf("Invalid name! Use alphabets and spaces only.\n");
                    continue;
                }
                valid = 1;
                break;
            }
            if (!valid)
            {
                printf("Maximum attempts reached. Record not changed. Returning to menu.\n");
                return;
            }
            strcpy(temp->name, newName);
            printf("Student record updated successfully.\n");
            return;
        }
        temp = temp->next;
    }
    printf("Student record not found.\n");
}
void delete()
{
    struct studentinfo *temp, *prev;
    char input[100];
    char choice = 'n';
    unsigned int roll = 0;
    int attempts;
    int valid;
    if (overhead == NULL)
    {
        printf("No student records found.\n");
        return;
    }
    valid = 0;
    for (attempts = 0; attempts < MAX_ATTEMPTS; attempts++)
    {
        printf("Enter Roll Number to delete (Attempt %d of %d): ", attempts + 1, MAX_ATTEMPTS);
        if (!fgets(input, sizeof(input), stdin))
        {
            printf("Input error.\n");
            continue;
        }
        input[strcspn(input, "\n")] = '\0';
        if (!isNumber(input))
        {
            printf("Invalid roll number! Enter numbers only.\n");
            continue;
        }
        roll = atoi(input);
        if (roll == 0)
        {
            printf("Invalid roll number! Enter a positive number.\n");
            continue;
        }
        valid = 1;
        break;
    }
    if (!valid)
    {
        printf("Maximum attempts reached. Returning to menu.\n");
        return;
    }
    temp = overhead;
    prev = NULL;
    while (temp != NULL)
    {
        if (temp->rollno == roll)
        {
            printf("Student Found: %s\n", temp->name);
            valid = 0;
            for (attempts = 0; attempts < MAX_ATTEMPTS; attempts++)
            {
                printf("Are you sure you want to delete this record? (y/n) (Attempt %d of %d): ", attempts + 1, MAX_ATTEMPTS);
                if (scanf(" %c", &choice) != 1)
                {
                    printf("Input error.\n");
                    continue;
                }
                clearInput();
                if (choice == 'y' || choice == 'Y' ||
                    choice == 'n' || choice == 'N')
                {
                    valid = 1;
                    break;
                }
                printf("Invalid choice! Please enter y or n.\n");
            }
            if (!valid)
            {
                printf("Maximum attempts reached. Deletion cancelled.\n");
                return;
            }
            if (choice == 'n' || choice == 'N')
            {
                printf("Deletion cancelled.\n");
                return;
            }
            if (prev == NULL)
            {
                overhead = temp->next;
            }
            else
            {
                prev->next = temp->next;
            }
            free(temp);
            printf("Student record deleted successfully.\n");
            return;
        }
        prev = temp;
        temp = temp->next;
    }
    printf("Student record not found.\n");
}
void freeList()
{
    struct studentinfo *temp;
    while (overhead != NULL)
    {
        temp = overhead;
        overhead = overhead->next;
        free(temp);
    }
}
int main()
{
    char input[100];
    int choice = 0;
    int attempts;
    int valid;
    do
    {
        printf("\n===== LINKED LIST MENU =====\n");
        printf("1. Create\n");
        printf("2. Read\n");
        printf("3. Update\n");
        printf("4. Delete\n");
        printf("5. Exit\n");
        valid = 0;
        for (attempts = 0; attempts < MAX_ATTEMPTS; attempts++)
        {
            printf("Enter your choice (Attempt %d of %d): ", attempts + 1, MAX_ATTEMPTS);
            if (!fgets(input, sizeof(input), stdin))
            {
                printf("Input error.\n");
                continue;
            }
            input[strcspn(input, "\n")] = '\0';
            if (!isNumber(input))
            {
                printf("Invalid input! Enter a number from 1 to 5.\n");
                continue;
            }
            choice = atoi(input);
            if (choice < 1 || choice > 5)
            {
                printf("Invalid choice! Enter a number between 1 and 5.\n");
                continue;
            }
            valid = 1;
            break;
        }
        if (!valid)
        {
            printf("Maximum attempts reached. Exiting...\n");
            freeList();
            return 0;
        }
        switch (choice)
        {
        case 1:
            create();
            break;
        case 2:
            read();
            break;
        case 3:
            update();
            break;
        case 4:
            delete();
            break;
        case 5:
            printf("Exiting...\n");
            freeList();
            break;
        }
    } while (choice != 5);
    return 0;
}