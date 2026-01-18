#include <stdio.h>
#include <string.h>

int main() {
    char input[10];
    int stack[10];
    int top = 0;
    int i = 0;
    int state = 0;

    printf("Enter input string (end with $): ");
    scanf("%s", input);

    stack[top] = 0;

    printf("\nStack\tInput\tAction\n");

    while (1) {
        printf("%d\t%s\t", stack[top], &input[i]);

        // State 0
        if (stack[top] == 0 && input[i] == 'a') {
            stack[++top] = 1;
            i++;
            printf("Shift to state 1\n");
        }
        // State 1
        else if (stack[top] == 1 && input[i] == '$') {
            top--;               // pop for reduction
            stack[++top] = 2;    // goto state
            printf("Reduce S -> a\n");
        }
        // State 2 (accept)
        else if (stack[top] == 2 && input[i] == '$') {
            printf("Accept\n");
            break;
        }
        else {
            printf("Reject\n");
            break;
        }
    }

    return 0;
}
