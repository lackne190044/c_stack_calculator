#include <stdio.h>
#include <stdlib.h>

struct Node {
    struct Node* next;
    struct Node* prev;
    double val;
};

struct Node* AddNode(struct Node* last, double value) {
    if (last == NULL) {
        last = malloc(sizeof(struct Node));
        last->val = value;
        return last;
    }
    
    last->next = malloc(sizeof(struct Node));
    last->next->val = value;
    last->next->prev = last;
    return last->next;
}

int getCurrentExponent(double value) {
    int current_exponent = 0;
    if (value < 0.0) value *= -1;
    while (value > 0) {
        value /= 10;
        current_exponent++;
    }
    return current_exponent;
}

int getHighestExponent(struct Node* last) {
    int max_exponent = 0;
    int current_exponent;
    while (last != NULL) {
        current_exponent = getCurrentExponent(last->val);

        if (current_exponent > max_exponent) {
            max_exponent = current_exponent;
        }
        last = last->prev;
    }
    return max_exponent;
}

void printNodes(struct Node* last) {
    if (last == NULL) return;

    int max_exponent = getHighestExponent(last);

    while (last != NULL) {
        int current_exponent = getCurrentExponent(last->val);
        int other_offsett = 0;

        if (last->val > 0.0) other_offsett++;
        printf(" %*c%f\n", max_exponent-current_exponent+other_offsett, ' ', last->val);
        last = last->prev;
    }
}

int isNumber(unsigned int character) {
    if (character < (int)'0') {
        return 0;
    }
    if (character > (int)'9') {
        return 0;
    }
    return 1;
}

int main() {
    double num_arr[0];
    char user_input[BUFSIZ];
    unsigned int character;
    unsigned int action;
    struct Node* last = NULL;
    int counter;

    last = AddNode(last, 1.0);
    last = AddNode(last, 1e10);
    last = AddNode(last, 1e5);
    last = AddNode(last, -1e5);

    char* str = "Hello";

    printNodes(last);

    do {
        action = 0;
        counter = 0;
        do {
            counter++;
            character = getc(stdin);
            // printf("typed: %d\n", tmp);
            // printf("Is Number: %d\n", isNumber(character));

            if (character != (int)'\n') {
                if (!isNumber(character)) {
                    action = 1;
                } else {
                    printf("You typed the Integer: %c\n", (char)character);
                }
            }
        }while (character != 10);
        if (counter > 509) {
            printf("To many characters!");
            break;
        }
        if (action == 0) {
            
        }
    }while (action == 0);

    return 0;
}