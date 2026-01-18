#include <stdio.h>
#include <string.h>

char prod[10][10];
char firstSet[10][10];
char followSet[10][10];
int n;

int isNonTerminal(char c) {
    return (c >= 'A' && c <= 'Z');
}

void add(char *set, char c) {
    if (c == '\0') return;
    if (!strchr(set, c)) {
        int len = strlen(set);
        set[len] = c;
        set[len + 1] = '\0';
    }
}

void findFirst(char c, int idx) {
    for (int i = 0; i < n; i++) {
        if (prod[i][0] == c) {
            char x = prod[i][2];
            if (!isNonTerminal(x)) {
                add(firstSet[idx], x);
            } else {
                findFirst(x, idx);
            }
        }
    }
}

void findFollow(char c, int idx) {
    if (idx == 0)
        add(followSet[idx], '$');

    for (int i = 0; i < n; i++) {
        for (int j = 2; j < strlen(prod[i]); j++) {
            if (prod[i][j] == c) {

                if (prod[i][j + 1] != '\0') {
                    char next = prod[i][j + 1];

                    if (!isNonTerminal(next)) {
                        add(followSet[idx], next);
                    } else {
                        // add FIRST(next)
                        for (int k = 0; k < n; k++) {
                            if (prod[k][0] == next) {
                                for (int m = 0; m < strlen(firstSet[k]); m++)
                                    add(followSet[idx], firstSet[k][m]);
                            }
                        }
                    }
                }
                else if (prod[i][0] != c) {
                    // add FOLLOW of LHS
                    for (int k = 0; k < n; k++) {
                        if (prod[k][0] == prod[i][0])
                            findFollow(prod[i][0], idx);
                    }
                }
            }
        }
    }
}

int main() {
    printf("Enter number of productions: ");
    scanf("%d", &n);

    printf("Enter productions (Example: E=TR):\n");
    for (int i = 0; i < n; i++)
        scanf("%s", prod[i]);

    for (int i = 0; i < n; i++) {
        findFirst(prod[i][0], i);
    }

    for (int i = 0; i < n; i++) {
        findFollow(prod[i][0], i);
    }

    printf("\nFIRST Sets:\n");
    for (int i = 0; i < n; i++)
        printf("FIRST(%c) = { %s }\n", prod[i][0], firstSet[i]);

    printf("\nFOLLOW Sets:\n");
    for (int i = 0; i < n; i++)
        printf("FOLLOW(%c) = { %s }\n", prod[i][0], followSet[i]);

    return 0;
}
