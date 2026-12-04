#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

struct Node {
    char name[50];
    int rollNo;
    struct Node *left;
    struct Node *right;
};

struct Queue {
    struct Node *data[100];
    int front;
    int rear;
};

struct Stack {
    struct Node *data[100];
    int top;
};

struct Node *root = NULL;

void insert();
void display();
void update();
void deleteNode();

void enqueue(struct Queue *q, struct Node *ptr);
struct Node *dequeue(struct Queue *q);
int isQueueEmpty(struct Queue *q);

void push(struct Stack *s, struct Node *ptr);
struct Node *pop(struct Stack *s);
int isStackEmpty(struct Stack *s);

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

int getName(char *name) {
    int attempts;

    for (attempts = 1; attempts <= 3; attempts++) {
        printf("Enter Student Name (Attempt %d of 3): ", attempts);

        if (!fgets(name, 50, stdin)) {
            printf("Input error!\n");
            return 0;
        }

        name[strcspn(name, "\n")] = '\0';

        if (isName(name))
            return 1;

        printf("Invalid name! Please enter a valid name.\n");
    }

    printf("Maximum attempts reached.\n");
    return 0;
}

int getRollNo(int *rollNo) {
    char input[100];
    int attempts;

    for (attempts = 1; attempts <= 3; attempts++) {
        printf("Enter Roll Number (Attempt %d of 3): ", attempts);

        if (!fgets(input, sizeof(input), stdin)) {
            printf("Input error!\n");
            return 0;
        }

        input[strcspn(input, "\n")] = '\0';

        if (isNumber(input) && atoi(input) > 0) {
            *rollNo = atoi(input);
            return 1;
        }

        printf("Invalid roll number! Please enter a valid number.\n");
    }

    printf("Maximum attempts reached.\n");
    return 0;
}

int main() {
    char input[100];
    unsigned int choice;
    int attempts;
    int valid;

    do {
        valid = 0;

        for (attempts = 1; attempts <= 3; attempts++) {
            printf("\n===== STUDENT BINARY TREE =====\n");
            printf("1. Insert\n");
            printf("2. Display\n");
            printf("3. Update\n");
            printf("4. Delete\n");
            printf("5. Exit\n");
            printf("\nEnter Your Choice (Attempt %d of 3): ", attempts);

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

            if (choice < 1 || choice > 5) {
                printf("Invalid choice! Please enter between 1 and 5.\n");
                continue;
            }

            valid = 1;
            break;
        }

        if (!valid) {
            printf("Maximum attempts reached. Returning to menu.\n");
            continue;
        }

        switch (choice) {
            case 1:
                insert();
                break;

            case 2:
                display();
                break;

            case 3:
                update();
                break;

            case 4:
                deleteNode();
                break;

            case 5:
                printf("Exiting...\n");
                break;
        }

    } while (choice != 5);

    return 0;
}

void enqueue(struct Queue *q, struct Node *ptr) {
    if ((*q).rear >= 100) {
        printf("Queue Overflow!\n");
        return;
    }

    (*q).data[(*q).rear] = ptr;
    (*q).rear++;
}

struct Node *dequeue(struct Queue *q) {
    struct Node *ptr;

    if ((*q).front >= (*q).rear)
        return NULL;

    ptr = (*q).data[(*q).front];
    (*q).front++;

    return ptr;
}

int isQueueEmpty(struct Queue *q) {
    return (*q).front >= (*q).rear;
}

void push(struct Stack *s, struct Node *ptr) {
    if ((*s).top >= 99) {
        printf("Stack Overflow!\n");
        return;
    }

    (*s).top++;
    (*s).data[(*s).top] = ptr;
}

struct Node *pop(struct Stack *s) {
    if ((*s).top < 0)
        return NULL;

    return (*s).data[(*s).top--];
}

int isStackEmpty(struct Stack *s) {
    return (*s).top < 0;
}

void insert() {
    struct Node *newNode;
    struct Node *temp;
    struct Queue q;

    newNode = (struct Node *)malloc(sizeof(struct Node));

    if (newNode == NULL) {
        printf("Memory allocation failed!\n");
        return;
    }

    if (!getName((*newNode).name)) {
        printf("Insert cancelled.\n");
        free(newNode);
        return;
    }

    if (!getRollNo(&(*newNode).rollNo)) {
        printf("Insert cancelled.\n");
        free(newNode);
        return;
    }

    (*newNode).left = NULL;
    (*newNode).right = NULL;

    if (root == NULL) {
        root = newNode;
        printf("Student inserted successfully.\n");
        return;
    }

    q.front = 0;
    q.rear = 0;

    enqueue(&q, root);

    while (!isQueueEmpty(&q)) {
        temp = dequeue(&q);

        if (temp == NULL)
            break;

        if ((*temp).left == NULL) {
            (*temp).left = newNode;
            printf("Student inserted successfully.\n");
            return;
        } else {
            enqueue(&q, (*temp).left);
        }

        if ((*temp).right == NULL) {
            (*temp).right = newNode;
            printf("Student inserted successfully.\n");
            return;
        } else {
            enqueue(&q, (*temp).right);
        }
    }

    free(newNode);
    printf("Insert failed.\n");
}

void display() {
    struct Queue q;
    struct Node *temp;

    if (root == NULL) {
        printf("Tree is empty.\n");
        return;
    }

    q.front = 0;
    q.rear = 0;

    enqueue(&q, root);

    printf("\n===== STUDENT BINARY TREE =====\n");

    while (!isQueueEmpty(&q)) {
        temp = dequeue(&q);

        if (temp == NULL)
            continue;

        printf("Name: %s\n", (*temp).name);
        printf("Roll Number: %d\n", (*temp).rollNo);
        printf("-------------------------\n");

        if ((*temp).left != NULL)
            enqueue(&q, (*temp).left);

        if ((*temp).right != NULL)
            enqueue(&q, (*temp).right);
    }
}

void update() {
    struct Queue q;
    struct Node *temp;
    char name[50];
    int rollNo;
    int newRollNo;
    int found = 0;

    if (root == NULL) {
        printf("Tree is empty.\n");
        return;
    }

    if (!getRollNo(&rollNo)) {
        printf("Update cancelled.\n");
        return;
    }

    q.front = 0;
    q.rear = 0;

    enqueue(&q, root);

    while (!isQueueEmpty(&q)) {
        temp = dequeue(&q);

        if (temp == NULL)
            continue;

        if ((*temp).rollNo == rollNo) {
            found = 1;
            break;
        }

        if ((*temp).left != NULL)
            enqueue(&q, (*temp).left);

        if ((*temp).right != NULL)
            enqueue(&q, (*temp).right);
    }

    if (!found) {
        printf("Roll number not found.\n");
        return;
    }

    printf("Enter new details:\n");

    if (!getName(name)) {
        printf("Update cancelled.\n");
        return;
    }

    if (!getRollNo(&newRollNo)) {
        printf("Update cancelled.\n");
        return;
    }

    strcpy((*temp).name, name);
    (*temp).rollNo = newRollNo;

    printf("Student updated successfully.\n");
}

void deleteNode() {
    struct Stack s;
    struct Node *temp;
    struct Node *deleteNodePtr = NULL;
    struct Node *deepest = NULL;
    char input[100];
    int rollNo;
    int attempts;
    int valid = 0;

    if (root == NULL) {
        printf("Tree is empty.\n");
        return;
    }

    for (attempts = 1; attempts <= 3; attempts++) {
        printf("Enter Roll Number to delete (Attempt %d of 3): ", attempts);

        if (!fgets(input, sizeof(input), stdin)) {
            printf("Input error!\n");
            return;
        }

        input[strcspn(input, "\n")] = '\0';

        if (isNumber(input) && atoi(input) > 0) {
            rollNo = atoi(input);
            valid = 1;
            break;
        }

        printf("Invalid roll number! Please enter a valid number.\n");
    }

    if (!valid) {
        printf("Maximum attempts reached. Delete cancelled.\n");
        return;
    }

    s.top = -1;
    push(&s, root);

    while (!isStackEmpty(&s)) {
        temp = pop(&s);

        if (temp == NULL)
            continue;

        if ((*temp).rollNo == rollNo && deleteNodePtr == NULL)
            deleteNodePtr = temp;

        deepest = temp;

        if ((*temp).right != NULL)
            push(&s, (*temp).right);

        if ((*temp).left != NULL)
            push(&s, (*temp).left);
    }

    if (deleteNodePtr == NULL) {
        printf("Roll number not found.\n");
        return;
    }

    if (deepest == root) {
        free(root);
        root = NULL;
        printf("Student deleted successfully.\n");
        return;
    }

    strcpy((*deleteNodePtr).name, (*deepest).name);
    (*deleteNodePtr).rollNo = (*deepest).rollNo;

    s.top = -1;
    push(&s, root);

    while (!isStackEmpty(&s)) {
        temp = pop(&s);

        if (temp == NULL)
            continue;

        if ((*temp).left == deepest) {
            (*temp).left = NULL;
            free(deepest);
            printf("Student deleted successfully.\n");
            return;
        }

        if ((*temp).right == deepest) {
            (*temp).right = NULL;
            free(deepest);
            printf("Student deleted successfully.\n");
            return;
        }

        if ((*temp).right != NULL)
            push(&s, (*temp).right);

        if ((*temp).left != NULL)
            push(&s, (*temp).left);
    }

    printf("Delete failed.\n");
}