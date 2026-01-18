#include <stdio.h>
#include <string.h>

int main() {
    char op;
    char type1[10], type2[10];

    // User input for operand types
    printf("Enter type of first operand (int/float): ");
    scanf("%s", type1);

    printf("Enter type of second operand (int/float): ");
    scanf("%s", type2);

    // User input for operator
    printf("Enter operator (+, -, *, /): ");
    scanf(" %c", &op);  // note space before %c

    // Check if operator is valid
    if (op != '+' && op != '-' && op != '*' && op != '/') {
        printf("Error: Invalid operator\n");
        return 0;
    }

    // Type checking logic
    if ((strcmp(type1, "int") == 0 || strcmp(type1, "float") == 0) &&
        (strcmp(type2, "int") == 0 || strcmp(type2, "float") == 0)) {
        
        printf("Operation is valid. ");

        // Determine result type
        if (strcmp(type1, "float") == 0 || strcmp(type2, "float") == 0)
            printf("Result type: float\n");
        else
            printf("Result type: int\n");
    } else {
        printf("Error: Incompatible types\n");
    }

    return 0;
}
