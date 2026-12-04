// Queue using Linked List with Validations
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ATTEMPTS 5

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
            // if (('0' < str[i] && str[i] > '9')) // either this condition or the condition above this condition line
            return 0;
    }
    return 1;
}

int isPrime(int n)
{
    if (n == 1 || n == 0)
    {
        return 0;
    }
    for (int i = 2; i <= n; i++)
    {
        if (n % 2 == 0)
        {
            return 0;
        }
    }
    return 1;
}

void enqueue(int value)
{
    struct node *newNode;
    newNode = (struct node *)malloc(sizeof(struct node));
    if (newNode == NULL)
    {
        printf("Memory allocation failed! Cannot enqueue.\n");
        return;
    }

    newNode->data = value;
    newNode->next = NULL;
    if (front == NULL)
    {
        front = rear = newNode;
    }
    else
    {
        rear->next = newNode;
        rear = newNode;
    }
    printf("%d inserted successfully.\n", value);
}
void dequeue()
{
    // struct node *temp;
    // char input[100];
    // int key;
    // printf("Index at which to delete a node value: \n");
    // if(!fgets(input, sizeof(input), stdin)) {
    //     pfrintf("Input error.\n");
    //     return;
    // }

    // input[strcspn(input, '\n')] = '\0';
    // if(!isNumber(input)) {
    //     pfrintf("Invalid input! Please enter a number.\n");
    //     return;
    // }

    // key = atoi(input);

    // if (front == NULL)
    // {
    //     printf("Queue Underflow! Queue is empty.\n");
    //     return;
    // }

    // for (int i = 0; i < key ; i++) {
    //     temp = front;
    //     front = front->next;
    //     if(front == key-1){
    //         printf("Dequeued element: %d\n", temp->data);
    //         free(temp);
    //         return;
    //     }
    // }

    // struct node *temp;
    int value;
    if (front == NULL)
    {
        printf("Queue Underflow! Queue is empty.\n");
        return;
    }
    // temp = front;
    // value = front->data;
    // front = front->next;

    value = front->data;
    if (value != '\0')
    {
        printf("Dequeued element: %d\n", value);
        value = '\0';
        front = front->next;
    }

    if (front == NULL)
    {
        rear = NULL;
    }
    // free(temp);
}

void removeAllPrime()
{
    struct node *current = front;
    struct node *prev = NULL;
    struct node *temp;

    int n;

    while (current != NULL)
    {
        if (isPrime(n))
        {
            temp = current;
            if (prev == NULL)
            {
                front = current->next;
            }
            else
            {
                prev->next = current->next;
            }
            if (current == rear)
            {
                rear = prev;
            }
            current = current->next;
            printf("Removed all prime numbers");
            free(temp);
        }
        else
        {
            prev = current;
            current = current->next;
        }
    }
}

void display()
{
    struct node *temp;
    if (front == NULL)
    {
        printf("Queue is empty.\n");
        return;
    }
    temp = front;
    printf("Queue: ");
    while (temp != NULL)
    {
        // front = front->next;
        printf("%d ", temp->data);
        temp = temp->next;
    }
    printf("\n");
    // printf("%d ", front->data);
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
int main()
{
    char input[100];
    int choice = 0;
    int value = 0;
    int attempts;
    int valid;
    while (1)
    {
        printf("\n===== QUEUE USING LINKED LIST =====\n");
        printf("1. Enqueue\n");
        printf("2. Dequeue\n");
        printf("3. Display\n");
        printf("4. FreeQueue\n");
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
                printf("Invalid input! Please enter a number.\n");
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
            freeQueue();
            break;
        }
        if (choice == 1)
        {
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
            enqueue(value);
        }
        else if (choice == 2)
        {
            dequeue();
        }
        else if (choice == 3)
        {
            display();
        }
        else if (choice == 4)
        {
            freeQueue();
            if (front == NULL)
            {
                printf("Queue freed successfully.\n");
                printf("Queue is now Empty\n");
            }
            else
            {
                printf("Queue is already empty.\n");
            }
        }
        else if (choice == 5)
        {
            freeQueue();
            printf("Exiting...\n");
            break;
        }
    }
    return 0;
}

// void insertAtPosition(int value, int pos)
// {
//     struct node *newNode, *temp;
//     int i;

//     if (pos < 1 || pos > countNodes() + 1)
//     {
//         printf("Invalid position!\n");
//         return;
//     }
//     newNode = (struct node *)malloc(sizeof(struct node));
//     if (newNode == NULL)
//     {
//         printf("Memory allocation failed!\n");
//         return;
//     }
//     newNode->data = value;

//     if (pos == 1)                       // new front
//     {
//         newNode->next = front;
//         front = newNode;
//         if (rear == NULL)               // queue was empty
//             rear = newNode;
//     }
//     else
//     {
//         temp = front;
//         for (i = 1; i < pos - 1; i++)
//             temp = temp->next;
//         newNode->next = temp->next;
//         temp->next = newNode;
//         if (newNode->next == NULL)      // new rear
//             rear = newNode;
//     }
//     printf("%d inserted at position %d.\n", value, pos);
// }

// {
// void deleteAtPosition(int pos)
// {
//     struct node *curr, *prev = NULL;
//     int i;

//     if (front == NULL)
//     {
//         printf("Queue Underflow! Queue is empty.\n");
//         return;
//     }
//     if (pos < 1 || pos > countNodes())
//     {
//         printf("Invalid position!\n");
//         return;
//     }
//     curr = front;
//     for (i = 1; i < pos; i++)
//     {
//         prev = curr;
//         curr = curr->next;
//     }
//     if (prev == NULL)                   // deleting front
//         front = curr->next;
//     else
//         prev->next = curr->next;
//     if (curr == rear)                   // deleting rear
//         rear = prev;
//     printf("Deleted element: %d\n", curr->data);
//     free(curr);
// }

// void deleteByValue(int value)
// {
//     struct node *curr = front, *prev = NULL;

//     while (curr != NULL && curr->data != value)
//     {
//         prev = curr;
//         curr = curr->next;
//     }
//     if (curr == NULL)
//     {
//         printf("%d not found.\n", value);
//         return;
//     }
//     if (prev == NULL)
//         front = curr->next;
//     else
//         prev->next = curr->next;
//     if (curr == rear)
//         rear = prev;
//     printf("Deleted element: %d\n", value);
//     free(curr);
// }

// int countNodes()
// {
//     struct node *temp = front;
//     int count = 0;
//     while (temp != NULL)
//     {
//         count++;
//         temp = temp->next;
//     }
//     return count;
// }

// void searchElement(int value)
// {
//     struct node *temp = front;
//     int pos = 1;
//     while (temp != NULL)
//     {
//         if (temp->data == value)
//         {
//             printf("%d found at position %d.\n", value, pos);
//             return;
//         }
//         temp = temp->next;
//         pos++;
//     }
//     printf("%d not found.\n", value);
// }

// void findMaxMin()
// {
//     struct node *temp;
//     int max, min;
//     if (front == NULL)
//     {
//         printf("Queue is empty.\n");
//         return;
//     }
//     max = min = front->data;
//     for (temp = front->next; temp != NULL; temp = temp->next)
//     {
//         if (temp->data > max) max = temp->data;
//         if (temp->data < min) min = temp->data;
//     }
//     printf("Max: %d, Min: %d\n", max, min);
// }

// void reverseQueue()
// {
//     struct node *prev = NULL, *curr = front, *next = NULL;

//     if (front == NULL)
//     {
//         printf("Queue is empty.\n");
//         return;
//     }
//     rear = front;                       // old front becomes rear
//     while (curr != NULL)
//     {
//         next = curr->next;
//         curr->next = prev;
//         prev = curr;
//         curr = next;
//     }
//     front = prev;                       // old rear becomes front
//     printf("Queue reversed.\n");
// }

// void enqueueCircular(int value)
// {
//     struct node *newNode = (struct node *)malloc(sizeof(struct node));
//     if (newNode == NULL)
//     {
//         printf("Memory allocation failed!\n");
//         return;
//     }
//     newNode->data = value;
//     if (front == NULL)
//         front = rear = newNode;
//     else
//         rear->next = newNode;
//     rear = newNode;
//     rear->next = front;                 // circular link
//     printf("%d inserted successfully.\n", value);
// }

// void dequeueCircular()
// {
//     struct node *temp;
//     if (front == NULL)
//     {
//         printf("Queue Underflow! Queue is empty.\n");
//         return;
//     }
//     temp = front;
//     printf("Dequeued element: %d\n", temp->data);
//     if (front == rear)                  // only one node
//         front = rear = NULL;
//     else
//     {
//         front = front->next;
//         rear->next = front;
//     }
//     free(temp);
// }

// void displayCircular()
// {
//     struct node *temp = front;
//     if (front == NULL)
//     {
//         printf("Queue is empty.\n");
//         return;
//     }
//     printf("Queue: ");
//     do                                  // do-while, because list never hits NULL
//     {
//         printf("%d ", temp->data);
//         temp = temp->next;
//     } while (temp != front);
//     printf("\n");
// }

// void enqueuePriority(int value)
// {
//     struct node *newNode, *temp;

//     newNode = (struct node *)malloc(sizeof(struct node));
//     if (newNode == NULL)
//     {
//         printf("Memory allocation failed!\n");
//         return;
//     }
//     newNode->data = value;
//     newNode->next = NULL;

//     if (front == NULL)                  // empty queue
//         front = rear = newNode;
//     else if (value < front->data)       // smaller than front
//     {
//         newNode->next = front;
//         front = newNode;
//     }
//     else
//     {
//         temp = front;
//         while (temp->next != NULL && temp->next->data <= value)
//             temp = temp->next;
//         newNode->next = temp->next;
//         temp->next = newNode;
//         if (newNode->next == NULL)      // became last
//             rear = newNode;
//     }
//     printf("%d inserted successfully.\n", value);
// }