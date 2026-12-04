// Queue using Array
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#define MAX 100
#define MAX_ATTEMPTS 5
int queue[MAX];
int front = -1;
int rear = -1;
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
int enqueue(int value)
{
    if (rear == MAX - 1)
    {
        printf("Queue Overflow! Queue is full.\n");
        return 0;
    }
    if (front == -1)
    {
        front = 0;
    }
    queue[++rear] = value;
    return 1;
}
int dequeue()
{
    int item;
    if (front == -1 || front > rear)
    {
        printf("Queue Underflow! Queue is empty.\n");
        return -1;
    }
    item = queue[front];
    queue[front] = 0; 
    if (front == rear)
    {
        front = rear = -1;
    }
    else
    {
        front++;
    }
    return item;
}
void display()
{
    int i;
    if (front == -1)
    {
        printf("Queue is empty.\n");
        return;
    }
    printf("Queue: ");
    for (i = front; i <= rear; i++)
    {
        printf("%d ", queue[i]);
    }
    printf("\n");
}
int main()
{
    char input[100];
    int choice = 0;
    int value = 0;
    int result;
    int attempts;
    int valid;
    while (1)
    {
        printf("\n===== QUEUE OPERATIONS =====\n");
        printf("1. Enqueue\n");
        printf("2. Dequeue\n");
        printf("3. Display\n");
        printf("4. Exit\n");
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
                printf("Invalid input! Please enter a number.\n");
                continue;
            }
            choice = atoi(input);
            if (choice < 1 || choice > 4)
            {
                printf("Invalid choice! Enter a number between 1 and 4.\n");
                continue;
            }
            valid = 1;
            break;
        }
        if (!valid)
        {
            printf("Maximum attempts reached. Exiting...\n");
            break;
        }
        if (choice == 1)
        {
            if (rear == MAX - 1)
            {
                printf("Queue Overflow! Queue is full.\n");
                continue;
            }
            valid = 0;
            for (attempts = 0; attempts < MAX_ATTEMPTS; attempts++)
            {
                printf("Enter value to enqueue (Attempt %d of %d): ", attempts + 1, MAX_ATTEMPTS);
                if (!fgets(input, sizeof(input), stdin))
                {
                    printf("Input error.\n");
                    continue;
                }
                input[strcspn(input, "\n")] = '\0';
                if (!isNumber(input))
                {
                    printf("Invalid input! Enter a positive integer.\n");
                    continue;
                }
                value = atoi(input);
                if (value <= 0)
                {
                    printf("Invalid value! Enter a positive integer.\n");
                    continue;
                }
                valid = 1;
                break;
            }
            if (!valid)
            {
                printf("Maximum attempts reached. Returning to menu.\n");
                continue;
            }
            if (enqueue(value))
            {
                printf("%d inserted successfully.\n", value);
            }
        }
        else if (choice == 2)
        {
            result = dequeue();
            if (result != -1)
            {
                printf("Dequeued element: %d\n", result);
            }
        }
        else if (choice == 3)
        {
            display();
        }
        else if (choice == 4)
        {
            printf("Exiting...\n");
            break;
        }
    }
    return 0;
}