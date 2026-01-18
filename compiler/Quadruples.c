#include <stdio.h>
#include <string.h>

struct Quad {
    char op[2];
    char arg1[10];
    char arg2[10];
    char res[10];
} quad[10];

int tempCount = 1;
int quadCount = 0;

char temp[5];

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
            strcpy(quad[quadCount].op, "=");
            strcpy(quad[quadCount].arg1, op1);
            strcpy(quad[quadCount].arg2, "-");
            strcpy(quad[quadCount].res, var);
            quadCount++;
        } else {
            // Create temporary for intermediate result
            sprintf(temp, "t%d", tempCount++);

            strcpy(quad[quadCount].op, op);
            strcpy(quad[quadCount].arg1, op1);
            strcpy(quad[quadCount].arg2, op2);
            strcpy(quad[quadCount].res, temp);
            quadCount++;

            // Assign temp to variable
            strcpy(quad[quadCount].op, "=");
            strcpy(quad[quadCount].arg1, temp);
            strcpy(quad[quadCount].arg2, "-");
            strcpy(quad[quadCount].res, var);
            quadCount++;
        }
    }

    printf("\nGenerated Quadruples:\n");
    printf("Op\tArg1\tArg2\tResult\n");
    for (int i = 0; i < quadCount; i++) {
        printf("%s\t%s\t%s\t%s\n",
               quad[i].op, quad[i].arg1, quad[i].arg2, quad[i].res);
    }

    return 0;
}
