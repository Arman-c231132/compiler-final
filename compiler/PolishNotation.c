#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define SIZE 50

char stack[SIZE];
int top = -1;

void push(char c) { stack[++top] = c; }
char pop() { return stack[top--]; }
char peek() { return stack[top]; }

int precedence(char c) {
    if(c=='+' || c=='-') return 1;
    if(c=='*' || c=='/') return 2;
    return 0;
}

int main() {
    char infix[SIZE], postfix[SIZE];
    int k=0;

    printf("Enter infix expression: ");
    scanf("%s", infix);

    for(int i=0; i<strlen(infix); i++) {
        char c = infix[i];
        if(isalnum(c)) {
            postfix[k++] = c; // operand
        }
        else if(c=='(') {
            push(c);
        }
        else if(c==')') {
            while(top!=-1 && peek()!='(')
                postfix[k++] = pop();
            pop(); // remove '('
        }
        else { // operator
            while(top!=-1 && precedence(peek())>=precedence(c))
                postfix[k++] = pop();
            push(c);
        }
    }
    while(top!=-1)
        postfix[k++] = pop();

    postfix[k] = '\0';
    printf("Postfix expression: %s\n", postfix);
    return 0;
}
