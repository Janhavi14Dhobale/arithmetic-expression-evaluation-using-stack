#include <stdio.h>
#include <ctype.h>
#include <math.h>

#define MAX 100

int values[MAX];
char ops[MAX];
int topVal = -1, topOp = -1;

void pushVal(int x) {
    values[++topVal] = x;
}

int popVal() {
    return values[topVal--];
}

void pushOp(char op) {
    ops[++topOp] = op;
}

char popOp() {
    return ops[topOp--];
}

int precedence(char op) {
    if (op == '+' || op == '-') return 1;
    if (op == '*' || op == '/') return 2;
    if (op == '^') return 3;
    return 0;
}

int applyOp(int a, int b, char op) {
    switch (op) {
        case '+': return a + b;
        case '-': return a - b;
        case '*': return a * b;
        case '/': return a / b;
        case '^': return pow(a, b);
    }
    return 0;
}

int evaluate(char exp[]) {
    int i;

    for (i = 0; exp[i] != '\0'; i++) {

        if (exp[i] == ' ') continue;

        if (isdigit(exp[i])) {
            int num = 0;

            while (isdigit(exp[i])) {
                num = num * 10 + (exp[i] - '0');
                i++;
            }
            i--;
            pushVal(num);
        }

        else if (exp[i] == '(') {
            pushOp(exp[i]);
        }

        else if (exp[i] == ')') {
            while (topOp != -1 && ops[topOp] != '(') {
                int b = popVal();
                int a = popVal();
                char op = popOp();
                pushVal(applyOp(a, b, op));
            }
            popOp();
        }

        else {
            while (topOp != -1 && precedence(ops[topOp]) >= precedence(exp[i])) {
                int b = popVal();
                int a = popVal();
                char op = popOp();
                pushVal(applyOp(a, b, op));
            }
            pushOp(exp[i]);
        }
    }

    while (topOp != -1) {
        int b = popVal();
        int a = popVal();
        char op = popOp();
        pushVal(applyOp(a, b, op));
    }

    return popVal();
}

int main() {
    char exp[MAX];

    printf("Enter an arithmetic expression: ");
    scanf("%[^\n]s", exp);

    int result = evaluate(exp);
    printf("Result = %d\n", result);

    return 0;
}

