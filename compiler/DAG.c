#include <stdio.h>
#include <string.h>

struct Node {
    char op;        // Operator (+,-,*,/) or '=' for assignment
    char left[10];  // Left operand
    char right[10]; // Right operand
    char result[10];// Result variable
} dag[20];

int nodeCount = 0;

// Function to check if operation already exists in DAG
int findNode(char op, char *left, char *right) {
    for (int i = 0; i < nodeCount; i++) {
        if (dag[i].op == op && strcmp(dag[i].left, left) == 0 && strcmp(dag[i].right, right) == 0) {
            return i;
        }
    }
    return -1;
}

// Function to create node
int createNode(char op, char *left, char *right, char *result) {
    int idx = findNode(op, left, right);
    if (idx != -1)
        return idx; // Reuse existing node

    dag[nodeCount].op = op;
    strcpy(dag[nodeCount].left, left);
    strcpy(dag[nodeCount].right, right);
    strcpy(dag[nodeCount].result, result);
    nodeCount++;
    return nodeCount - 1;
}

// Main function
int main() {
    char stmt[50];
    char var[10], op1[10], op[2], op2[10];
    int n;

    printf("Enter number of statements: ");
    scanf("%d", &n);
    getchar(); // consume newline

    for (int i = 0; i < n; i++) {
        printf("Enter statement %d (format a=b+c): ", i + 1);
        fgets(stmt, 50, stdin);
        stmt[strcspn(stmt, "\n")] = 0; // remove newline

        sscanf(stmt, "%[^=]=%[^+-*/]%1[+-*/]%s", var, op1, op, op2);

        if (strlen(op) == 0) {
            // Simple assignment: a=b
            createNode('=', op1, "", var);
        } else {
            int idx = createNode(op[0], op1, op2, var);
        }
    }

    // Print DAG / optimized three-address code
    printf("\nOptimized Three-Address Code (using DAG):\n");
    for (int i = 0; i < nodeCount; i++) {
        if (dag[i].op == '=') {
            printf("%s = %s\n", dag[i].result, dag[i].left);
        } else {
            printf("%s = %s %c %s\n", dag[i].result, dag[i].left, dag[i].op, dag[i].right);
        }
    }

    return 0;
}
