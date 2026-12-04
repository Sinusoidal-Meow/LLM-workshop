#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

struct node
{
    int data;
    struct node *next;
};

struct node *front = NULL;
struct node *rear = NULL;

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

int isPrime(int n)
{
    int i;
    if (n < 2)
        return 0;
    for (i = 2; i * i <= n; i++)
    {
        if (n % i == 0)
            return 0;
    }
    return 1;
}

void enqueue(int value)
{
    struct node *newNode = (struct node *)malloc(sizeof(struct node));
    if (newNode == NULL)
    {
        printf("Memory allocation failed!\n");
        return;
    }
    newNode->data = value;
    newNode->next = NULL;

    if (front == NULL)
        front = rear = newNode;
    else
    {
        rear->next = newNode;
        rear = newNode;
    }
    printf("%d inserted successfully.\n", value);
}

void removePrimes()
{
    struct node *curr = front;
    struct node *prev = NULL;
    struct node *temp;

    while (curr != NULL)
    {
        if (isPrime(curr->data))
        {
            temp = curr;

            if (prev == NULL)
                front = curr->next;
            else
                prev->next = curr->next;

            if (curr == rear)
                rear = prev;

            curr = curr->next;
            printf("Prime %d removed from queue.\n", temp->data);
            free(temp);
        }
        else
        {
            prev = curr;
            curr = curr->next;
        }
    }
}

void dequeue()
{
    struct node *temp;
    if (front == NULL)
    {
        printf("Queue Underflow! Queue is empty.\n");
        return;
    }
    temp = front;
    printf("Dequeued element: %d\n", temp->data);
    front = front->next;
    if (front == NULL)
        rear = NULL;
    free(temp);
}

void display()
{
    struct node *temp = front;
    if (front == NULL)
    {
        printf("Queue is empty.\n");
        return;
    }
    printf("Queue: ");
    while (temp != NULL)
    {
        printf("%d ", temp->data);
        temp = temp->next;
    }
    printf("\n");
}

void freeQueue()
{
    struct node *temp;
    while (front != NULL)
    {
        temp = front;
        front = front->next;
        free(temp);
    }
    rear = NULL;
}

int readNumber()
{
    char input[100];
    if (!fgets(input, sizeof(input), stdin))
        return -1;
    input[strcspn(input, "\n")] = '\0';
    if (!isNumber(input))
        return -1;
    return atoi(input);
}

void primeOperation()
{
    int value;

    printf("\nCurrent queue before the operation:\n");
    display();

    printf("Enter a positive integer: ");
    value = readNumber();
    if (value <= 0)
    {
        printf("Invalid value! Enter a positive integer.\n");
        return;
    }

    if (isPrime(value))
    {
        printf("%d is prime. Removing all primes from queue...\n", value);
        removePrimes();
        enqueue(value);
        printf("\nQueue after the operation:\n");
        display();
    }
    else
    {
        printf("%d is not prime. Queue unchanged.\n", value);
    }
}

int main()
{
    int choice, value;

    while (1)
    {
        printf("\n===== QUEUE USING LINKED LIST =====\n");
        printf("1. Enqueue\n");
        printf("2. Dequeue\n");
        printf("3. Display\n");
        printf("4. Prime Removal\n");
        printf("5. Free Queue\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");

        choice = readNumber();
        if (choice < 1 || choice > 6)
        {
            printf("Invalid choice! Enter a number between 1 and 6.\n");
            continue;
        }

        if (choice == 1)
        {
            printf("Enter a positive integer: ");
            value = readNumber();
            if (value <= 0)
            {
                printf("Invalid value! Enter a positive integer.\n");
                continue;
            }
            enqueue(value);
        }
        else if (choice == 2)
            dequeue();
        else if (choice == 3)
            display();
        else if (choice == 4)
            primeOperation();
        else if (choice == 5)
        {
            if (front == NULL)
                printf("Queue is already empty.\n");
            else
            {
                freeQueue();
                printf("Queue freed successfully.\n");
            }
        }
        else
        {
            freeQueue();
            printf("Exiting...\n");
            break;
        }
    }
    return 0;
}