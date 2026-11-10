#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct Node {
    int data;
    struct Node* next;
} Node;

void push(Node** top, int value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = value;
    newNode->next = *top;
    *top = newNode;
}

int pop(Node** top) {
    if (*top == NULL) {
        exit(1);
    }
    Node* temp = *top;
    int poppedValue = temp->data;
    *top = (*top)->next;
    free(temp);
    return poppedValue;
}

int main() {
    FILE* file = fopen("izraz.txt", "r");
    if (file == NULL) {
        printf("Greska\n");
        return 1;
    }

    Node* top = NULL;
    char buffer[100];

    while (fscanf(file, "%s", buffer) == 1) {
        if (isdigit(buffer[0]) || (buffer[0] == '-' && isdigit(buffer[1]))) {
            int val = 0;
            int predznak = 1;
            int i = 0;

            if (buffer[0] == '-') {
                predznak = -1;
                i = 1;
            }

            while (buffer[i] != '\0') {
                val = val * 10 + (buffer[i] - '0');
                i++;
            }

            val = val * predznak;
            push(&top, val);
        } else {
            int val2 = pop(&top);
            int val1 = pop(&top);
            int res = 0;
            switch (buffer[0]) {
                case '+': res = val1 + val2; break;
                case '-': res = val1 - val2; break;
                case '*': res = val1 * val2; break;
                case '/': res = val1 / val2; break;
            }
            push(&top, res);
        }
    }

    fclose(file);

    if (top != NULL) {
        printf("Rezultat: %d\n", pop(&top));
    }

    return 0;
}