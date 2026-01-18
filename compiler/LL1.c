#include <stdio.h>
#include <string.h>

int main() {
    char stack[20], input[20];
    int top = -1, i = 0;

    printf("Enter input string (end with $): ");
    scanf("%s", input);

    // Initialize stack with $E
    stack[++top] = '$';
    stack[++top] = 'E';

    printf("\nStack\tInput\tAction\n");

    while (top >= 0) {
        printf("%s\t%s\t", stack, &input[i]);

        // Match terminal
        if (stack[top] == input[i]) {
            top--;
            i++;
            printf("Match\n");
        }
        // E → TR
        else if (stack[top] == 'E') {
            stack[top] = 'R';
            stack[++top] = 'T';
            printf("E -> TR\n");
        }
        // R → +TR or ε
        else if (stack[top] == 'R') {
            if (input[i] == '+') {
                stack[top] = 'R';
                stack[++top] = 'T';
                stack[++top] = '+';
                printf("R -> +TR\n");
            } else {
                top--;   // ε production
                printf("R -> ε\n");
            }
        }
        // T → i
        else if (stack[top] == 'T') {
            stack[top] = 'i';
            printf("T -> i\n");
        }
        else {
            printf("Error\n");
            return 0;
        }
    }

    if (input[i] == '\0')
        printf("\nString Accepted\n");
    else
        printf("\nString Rejected\n");

    return 0;
}
