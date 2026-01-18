#include <stdio.h>
#include <string.h>

struct Triple {
    char op[2];
    char arg1[10];
    char arg2[10];
} triples[10];

int tripleCount = 0;

int main() {
    int n;
    char stmt[50], var[10], op1[10], op[2], op2[10];

    printf("Enter number of statements: ");
    scanf("%d", &n);
    getchar(); // consume newline

    for (int i = 0; i < n; i++) {
        printf("Enter statement %d (format a=b+c): ", i+1);
        fgets(stmt, 50, stdin);
        stmt[strcspn(stmt, "\n")] = 0;

        sscanf(stmt, "%[^=]=%[^+-*/]%1[+-*/]%s", var, op1, op, op2);

        if (strlen(op) == 0) {
            // Simple assignment
            strcpy(triples[tripleCount].op, "=");
            strcpy(triples[tripleCount].arg1, op1);
            strcpy(triples[tripleCount].arg2, "-");
            tripleCount++;
        } else {
            // Binary operation
            strcpy(triples[tripleCount].op, op);
            strcpy(triples[tripleCount].arg1, op1);
            strcpy(triples[tripleCount].arg2, op2);
            tripleCount++;

            // Assignment to variable
            strcpy(triples[tripleCount].op, "=");
            sprintf(triples[tripleCount].arg1, "%d", tripleCount - 1); // reference previous triple
            strcpy(triples[tripleCount].arg2, "-");
            tripleCount++;
        }
    }

    printf("\nGenerated Triples:\n");
    printf("Index\tOp\tArg1\tArg2\n");
    for (int i = 0; i < tripleCount; i++) {
        printf("%d\t%s\t%s\t%s\n", i, triples[i].op, triples[i].arg1, triples[i].arg2);
    }

    return 0;
}
