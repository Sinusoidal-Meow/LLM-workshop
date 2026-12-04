//CRUD operations on a file
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define BUF_SIZE 256
#define MAX_ATTEMPTS 5

void writeFile();
void readFile();
void updateFile();
void deleteFile();
unsigned int choice;

int isNumber(const char *str) {
    if (*str == '\0')
        return 0;
    while (*str!='\n') {
        if (!isdigit((unsigned char)*str))
            return 0;
        str++;
    }
    return 1;
}

int main() {
    FILE *fp;
    char input[BUF_SIZE];
    int attempts = 0;
    fp = fopen("data.txt", "a");
    if (fp == NULL) {
        printf("Error creating file.\n");
        exit(1);
    }
    printf("File created successfully.\n");
    fclose(fp);
    do {
        printf("\n===== FILE MENU =====\n");
        printf("1. Write\n");
        printf("2. Read\n");
        printf("3. Update\n");
        printf("4. Delete\n");
        printf("5. Exit\n");
        printf("\nEnter Your Choice (Attempt %d of %d): ", attempts + 1, MAX_ATTEMPTS);
        if (!fgets(input, sizeof(input), stdin)) {
            printf("Input error!\n");
            if (++attempts >= MAX_ATTEMPTS) {
                printf("Maximum attempts reached. Exiting...\n");
                break;
            }
            continue;
        }
        // input[strcspn(input, "\n")] = '\0';
        if (!isNumber(input)) {
            printf("Invalid input! Please enter a valid number.\n");
            if (++attempts >= MAX_ATTEMPTS) {
                printf("Maximum attempts reached. Exiting...\n");
                break;
            }
            continue;
        }
        choice = (unsigned int)atoi(input);
        if (choice < 1 || choice > 5) {
            printf("Invalid choice! Please enter between 1 and 5.\n");
            if (++attempts >= MAX_ATTEMPTS) {
                printf("Maximum attempts reached. Exiting...\n");
                break;
            }
            continue;
        }
        attempts = 0;   // valid choice, reset counter
        switch (choice) {
            case 1:
                writeFile();
                break;
            case 2:
                readFile();
                break;
            case 3:
                updateFile();
                break;
            case 4:
                deleteFile();
                break;
            case 5:
                printf("Exiting...\n");
                break;
        }
    } while (choice != 5);
    return 0;
}

void writeFile() {
    FILE *fp;
    char text[BUF_SIZE];
    int attempts;
    int valid = 0;

    fp = fopen("data.txt", "a");
    if (fp == NULL) {
        printf("File not found.\n");
        return;
    }
    for (attempts = 0; attempts < MAX_ATTEMPTS; attempts++) {
        printf("Enter text (Attempt %d of %d): ", attempts + 1, MAX_ATTEMPTS);
        if (!fgets(text, sizeof(text), stdin)) {
            printf("Input error.\n");
            continue;
        }
        if (text[0] == '\n' || text[0] == '\0') {
            printf("Invalid input! Text cannot be empty.\n");
            continue;
        }
        valid = 1;
        break;
    }
    if (!valid) {
        printf("Maximum attempts reached. Returning to menu.\n");
        fclose(fp);
        return;
    }
    fputs(text, fp);
    fclose(fp);
    printf("Data written successfully.\n");
}

void readFile() {
    FILE *fp;
    int ch;
    fp = fopen("data.txt", "r");
    if (fp == NULL) {
        printf("File not found.\n");
        return;
    }
    printf("\nFile Contents:\n");
    while ((ch = fgetc(fp)) != EOF)
        printf("%c", ch);
    fclose(fp);
}

void updateFile() {
    FILE *fp, *temp;
    char line[BUF_SIZE];
    char word[BUF_SIZE];
    char newText[BUF_SIZE];
    char input[BUF_SIZE];
    int found = 0;
    int attempts;
    int valid;

    fp = fopen("data.txt", "r");
    if (fp == NULL) {
        printf("File not found.\n");
        return;
    }
    temp = fopen("temp.txt", "w");
    if (temp == NULL) {
        printf("Error creating temporary file.\n");
        fclose(fp);
        return;
    }

    for (attempts = 0; attempts < MAX_ATTEMPTS; attempts++) {
        printf("Enter word to update (Attempt %d of %d): ", attempts + 1, MAX_ATTEMPTS);
        if (!fgets(input, sizeof(input), stdin)) {
            printf("Input error.\n");
            continue;
        }
        input[strcspn(input, "\n")] = '\0';
        if (strlen(input) == 0) {
            printf("Invalid input! Please enter a word.\n");
            continue;
        }
        strcpy(word, input);
        break;
    }
    if (attempts == MAX_ATTEMPTS) {
        printf("Maximum attempts reached. Returning to menu.\n");
        fclose(fp);
        fclose(temp);
        remove("temp.txt");
        return;
    }

    valid = 0;
    for (attempts = 0; attempts < MAX_ATTEMPTS; attempts++) {
        printf("Enter new text (Attempt %d of %d): ", attempts + 1, MAX_ATTEMPTS);
        if (!fgets(newText, sizeof(newText), stdin)) {
            printf("Input error.\n");
            continue;
        }
        newText[strcspn(newText, "\n")] = '\0';
        if (strlen(newText) == 0) {
            printf("Invalid input! New text cannot be empty.\n");
            continue;
        }
        valid = 1;
        break;
    }
    if (!valid) {
        printf("Maximum attempts reached. Returning to menu.\n");
        fclose(fp);
        fclose(temp);
        remove("temp.txt");
        return;
    }

    while (fgets(line, sizeof(line), fp) != NULL) {
        if (!found) {
            char *position = line;
            int replaced_in_line = 0;
            while ((position = strstr(position, word)) != NULL) {
                int before = (position == line || !isalnum((unsigned char)position[-1]));
                int after = (position[strlen(word)] == '\0' ||
                             position[strlen(word)] == '\n' ||
                             !isalnum((unsigned char)position[strlen(word)]));
                if (before && after) {
                    found = 1;
                    fwrite(line, 1, position - line, temp);
                    fputs(newText, temp);
                    fputs(position + strlen(word), temp);
                    replaced_in_line = 1;
                    break;
                }
                position += strlen(word);
            }
            if (!replaced_in_line)
                fputs(line, temp);
        } else {
            fputs(line, temp);
        }
    }

    fclose(fp);
    fclose(temp);
    if (!found) {
        printf("Word not found.\n");
        remove("temp.txt");
        return;
    }
    remove("data.txt");
    rename("temp.txt", "data.txt");
    printf("Word updated successfully.\n");
}

void deleteFile() {
    FILE *fp, *temp;
    char line[BUF_SIZE];
    char word[BUF_SIZE];
    char input[BUF_SIZE];
    int found = 0;
    int attempts;

    fp = fopen("data.txt", "r");
    if (fp == NULL) {
        printf("File not found.\n");
        return;
    }
    temp = fopen("temp.txt", "w");
    if (temp == NULL) {
        printf("Error creating temporary file.\n");
        fclose(fp);
        return;
    }

    for (attempts = 0; attempts < MAX_ATTEMPTS; attempts++) {
        printf("Enter word to delete (Attempt %d of %d): ", attempts + 1, MAX_ATTEMPTS);
        if (!fgets(input, sizeof(input), stdin)) {
            printf("Input error.\n");
            continue;
        }
        input[strcspn(input, "\n")] = '\0';
        if (strlen(input) == 0) {
            printf("Invalid input! Please enter a word.\n");
            continue;
        }
        strcpy(word, input);
        break;
    }
    if (attempts == MAX_ATTEMPTS) {
        printf("Maximum attempts reached. Returning to menu.\n");
        fclose(fp);
        fclose(temp);
        remove("temp.txt");
        return;
    }

    while (fgets(line, sizeof(line), fp) != NULL) {
        char *position;
        while ((position = strstr(line, word)) != NULL) {
            found = 1;
            fwrite(line, 1, position - line, temp);
            memmove(line, position + strlen(word), strlen(position + strlen(word)) + 1);
        }
        fputs(line, temp);
    }

    fclose(fp);
    fclose(temp);
    if (!found) {
        printf("Word not found.\n");
        remove("temp.txt");
        return;
    }
    remove("data.txt");
    rename("temp.txt", "data.txt");
    printf("Word deleted successfully.\n");
}