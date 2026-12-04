#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

struct Node {
    char name[50];
    int rollNo;
    struct Node *next;
};

struct Node *top = NULL;

void push();
void pop();
void display();

int isNumber(const char *str) {
    if (*str == '\0')
        return 0;

    while (*str) {
        if (!isdigit((unsigned char)*str))
            return 0;
        str++;
    }

    return 1;
}

int isName(const char *str) {
    int hasLetter = 0;

    if (*str == '\0')
        return 0;

    while (*str) {
        if (isalpha((unsigned char)*str)) {
            hasLetter = 1;
        } else if (*str != ' ') {
            return 0;
        }
        str++;
    }

    return hasLetter;
}

int main() {
    char input[100];
    unsigned int choice;

    do {
        printf("\n===== STUDENT STACK =====\n");
        printf("1. Push\n");
        printf("2. Pop\n");
        printf("3. Display\n");
        printf("4. Exit\n");
        printf("\nEnter Your Choice: ");

        if (!fgets(input, sizeof(input), stdin)) {
            printf("Input error!\n");
            continue;
        }

        input[strcspn(input, "\n")] = '\0';

        if (!isNumber(input)) {
            printf("Invalid input! Please enter a valid number.\n");
            continue;
        }

        choice = (unsigned int)atoi(input);

        if (choice < 1 || choice > 4) {
            printf("Invalid choice! Please enter between 1 and 4.\n");
            continue;
        }

        switch (choice) {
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

void push() {
    struct Node *newNode;
    char input[100];
    int attempts;
    int valid = 0;

    newNode = (struct Node *)malloc(sizeof(struct Node));

    if (newNode == NULL) {
        printf("Stack Overflow! Memory allocation failed.\n");
        return;
    }

    for (attempts = 1; attempts <= 3; attempts++) {
        printf("Enter Student Name (Attempt %d of 3): ", attempts);

        if (!fgets((*newNode).name, sizeof((*newNode).name), stdin)) {
            printf("Input error!\n");
            free(newNode);
            return;
        }

        (*newNode).name[strcspn((*newNode).name, "\n")] = '\0';

        if (isName((*newNode).name)) {
            valid = 1;
            break;
        }

        printf("Invalid name! Please enter a valid name.\n");
    }

    if (!valid) {
        printf("Maximum attempts reached. Push cancelled.\n");
        free(newNode);
        return;
    }

    valid = 0;

    for (attempts = 1; attempts <= 3; attempts++) {
        printf("Enter Roll Number (Attempt %d of 3): ", attempts);

        if (!fgets(input, sizeof(input), stdin)) {
            printf("Input error!\n");
            free(newNode);
            return;
        }

        input[strcspn(input, "\n")] = '\0';

        if (isNumber(input) && atoi(input) > 0) {
            (*newNode).rollNo = atoi(input);
            valid = 1;
            break;
        }

        printf("Invalid roll number! Please enter a valid number.\n");
    }

    if (!valid) {
        printf("Maximum attempts reached. Push cancelled.\n");
        free(newNode);
        return;
    }

    (*newNode).next = top;
    top = newNode;

    printf("Student pushed successfully.\n");
}

void pop() {
    struct Node *temp;

    if (top == NULL) {
        printf("Stack Underflow! Stack is empty.\n");
        return;
    }

    temp = top;

    printf("\nRemoved Student:\n");
    printf("Name: %s\n", (*temp).name);
    printf("Roll Number: %d\n", (*temp).rollNo);

    top = (*temp).next;
    free(temp);

    printf("Student popped successfully.\n");
}

void display() {
    struct Node *temp;

    if (top == NULL) {
        printf("Stack is empty.\n");
        return;
    }

    temp = top;

    printf("\n===== STUDENT STACK =====\n");

    while (temp != NULL) {
        printf("Name: %s\n", (*temp).name);
        printf("Roll Number: %d\n", (*temp).rollNo);
        printf("-------------------------\n");
        temp = (*temp).next;
    }
}