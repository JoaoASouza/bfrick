#include <stdio.h>
#include <stdlib.h>

typedef struct StackNode {
    long position;
    struct StackNode *next;
} StackNode;

void push(StackNode **top, long position) {
    StackNode *newNode = (StackNode *)malloc(sizeof(StackNode));
    newNode->position = position;
    newNode->next = *top;
    *top = newNode;
}

long pop(StackNode **top) {
    if (*top == NULL) {
        fprintf(stderr, "Error: Stack underflow\n");
        exit(1);
    }
    StackNode *temp = *top;
    long position = temp->position;
    *top = (*top)->next;
    free(temp);
    return position;
}

void printStack(StackNode *top) {
    printf("Stack: ");
    StackNode *current = top;
    while (current != NULL) {
        printf("%ld ", current->position);
        current = current->next;
    }
    printf("\n");
}

void printTape(int *tape, long dataPointer) {
    printf("Data Pointer: %ld | Tape: ", dataPointer);
    for (int i = 0; i < 10; i++) {
        printf("%d ", tape[i]);
    }
    printf("\n");
}

int main(int argc, char *argv[]) {

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <brainf*ck code>\n", argv[0]);
        return 1;
    }

    char *brainfrickCode = argv[1];

    FILE *file = fopen(brainfrickCode, "r");
    if (!file) {
        fprintf(stderr, "Error: Could not open file %s\n", brainfrickCode);
        return 1;
    }

    int tape[30000] = {0};
    long dataPointer = 0;
    char command;

    StackNode *top = malloc(sizeof(StackNode));

    while (fscanf(file, "%c", &command) != EOF) {
        switch (command) {
            case '>':
                if (dataPointer < 29999)
                    dataPointer++;
                else
                    dataPointer = 0;
                break;
            case '<':
                if (dataPointer > 0)
                    dataPointer--;
                else
                    dataPointer = 29999;
                break;
            case '+':
                tape[dataPointer]++;
                break;
            case '-':
                tape[dataPointer]--;
                break;
            case '.':
                putchar(tape[dataPointer]);
                break;
            case ',':
                char input = getchar();
                getchar(); // Consume the newline character
                tape[dataPointer] = input;
                break;
            case '[':
                if (tape[dataPointer] == 0) {
                    int loopCounter = 1;
                    while (loopCounter > 0) {
                        fscanf(file, "%c", &command);
                        if (command == '[') loopCounter++;
                        else if (command == ']') loopCounter--;
                    }
                } else {
                    push(&top, ftell(file));
                }
                break;
            case ']':
                long position = pop(&top);
                if (tape[dataPointer] != 0) {
                    fseek(file, position - 1, SEEK_SET);
                }
                break;
            default:
                break;
        }

    }

    fclose(file);
    return 0;
}