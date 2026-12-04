#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX 5
#define MAX_CHOICE_ATTEMPTS 4

struct Student
{
    char name[50];
    int rollNo;
};

struct Student stack[MAX];
int top = -1;

void push();
void pop();
void display();

int isNumber(const char *str)
{
    if (*str == '\0')
        return 0;

    while (*str)
    {
        if (!isdigit((unsigned char)*str))
            return 0;
        str++;
    }

    return 1;
}

int isName(const char *str)
{
    int hasLetter = 0;

    if (*str == '\0')
        return 0;

    while (*str)
    {
        if (isalpha((unsigned char)*str))
            hasLetter = 1;
        else if (*str != ' ')
            return 0;
        str++;
    }

    return hasLetter;
}

int getChoice()
{
    char input[100];
    int attempts;
    int choice;

    for (attempts = 1; attempts <= MAX_CHOICE_ATTEMPTS; attempts++)
    {
        printf("\nEnter Your Choice (Attempt %d of %d): ", attempts, MAX_CHOICE_ATTEMPTS);

        if (!fgets(input, sizeof(input), stdin))
        {
            printf("Input error!\n");
            return 0;
        }

        if (!strchr(input, '\n'))
        {
            int c;
            while ((c = getchar()) != '\n' )
                ;
        }

        input[strcspn(input, "\n")] = '\0';
        
        if (!isNumber(input))
        {
            printf("Invalid input! Please enter a valid number.\n");
            continue;
        }

        choice = atoi(input);

        if (choice < 1 || choice > 4)
        {
            printf("Invalid choice! Please enter between 1 and 4.\n");
            continue;
        }

        return choice;   
    }

    return 0;           
}

int main()
{
    int choice;

    do
    {
        printf("\n===== STUDENT STACK =====\n");
        printf("1. Push\n");
        printf("2. Pop\n");
        printf("3. Display\n");
        printf("4. Exit\n");

        choice = getChoice();

        if (choice == 0)
        {
            printf("Maximum attempts reached. Exiting...\n");
            break;
        }

        switch (choice)
        {
        case 1:
            push();
            break;
        case 2:
            pop();
            break;
        case 3:
            display();
            break;
        case 4:
            printf("Exiting...\n");
            break;
        }

    } while (choice != 4);

    return 0;
}

void push()
{
    char input[100];
    int attempts;
    int valid = 0;
    struct Student *ptr;

    if (top == MAX - 1)
    {
        printf("Stack Overflow! Stack is full.\n");
        return;
    }

    ptr = &stack[top + 1];   /* moved AFTER the full check */

    for (attempts = 1; attempts <= 3; attempts++)
    {
        printf("Enter Student Name (Attempt %d of 3): ", attempts);

        if (!fgets((*ptr).name, sizeof((*ptr).name), stdin))
        {
            printf("Input error!\n");
            return;
        }

        (*ptr).name[strcspn((*ptr).name, "\n")] = '\0';

        if (isName((*ptr).name))
        {
            valid = 1;
            break;
        }

        printf("Invalid name! Please enter a valid name.\n");
    }

    if (!valid)
    {
        printf("Maximum attempts reached. Push cancelled.\n");
        return;
    }

    valid = 0;

    for (attempts = 1; attempts <= 3; attempts++)
    {
        printf("Enter Roll Number (Attempt %d of 3): ", attempts);

        if (!fgets(input, sizeof(input), stdin))
        {
            printf("Input error!\n");
            return;
        }

        input[strcspn(input, "\n")] = '\0';

        if (isNumber(input) && atoi(input) > 0)
        {
            (*ptr).rollNo = atoi(input);
            valid = 1;
            break;
        }

        printf("Invalid roll number! Please enter a valid number.\n");
    }

    if (!valid)
    {
        printf("Maximum attempts reached. Push cancelled.\n");
        return;
    }

    top++;

    printf("Student pushed successfully.\n");
}

void pop()
{
    struct Student *ptr;

    if (top == -1)
    {
        printf("Stack Underflow! Stack is empty.\n");
        return;
    }

    ptr = &stack[top];

    printf("\nRemoved Student:\n");
    printf("Name: %s\n", (*ptr).name);
    printf("Roll Number: %d\n", (*ptr).rollNo);

    top--;

    printf("Student popped successfully.\n");
}

void display()
{
    int i;

    if (top == -1)
    {
        printf("Stack is empty.\n");
        return;
    }

    printf("\n===== STUDENT STACK =====\n");

    for (i = top; i >= 0; i--)
    {
        printf("Name: %s\n", stack[i].name);
        printf("Roll Number: %d\n", stack[i].rollNo);
        printf("-------------------------\n");
    }
}