#include<stdio.h>

int main() {
    printf("Hello, World!\n");
    int c;
    scanf("%c", &c);
    printf("You entered: %c\n", c);
    getchar();
    char input[100];
    fgets(input, sizeof(input), stdin);
    printf("You entered: %s\n", input);
    return 0;
}