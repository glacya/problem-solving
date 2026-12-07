// BOJ 9935 - 문자열 폭발
// 난이도: Gold IV
// 푼 날짜: 2023-03-23
// https://www.acmicpc.net/problem/9935

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Node {
  int value;
  struct Node *next;
};

struct Stack {
    struct Node *top;
};

void node_init(struct Node *node, int value) {
    node->value = value;
    node->next = NULL;
}

void stack_init(struct Stack *stack) {
    stack->top = NULL;
}

void stack_pop(struct Stack *stack) {;
    if (stack == NULL || stack->top == NULL) return;
    
    struct Node *top = stack->top;
    stack->top = top->next;
    free(top);
}

void stack_drop(struct Stack *stack) {;
    if (stack == NULL) return;
    
    while (stack->top != NULL) {
        stack_pop(stack);
    }
}

void stack_push(struct Stack *stack, struct Node *node) {
    if (node == NULL || stack == NULL) return;
    
    node->next = stack->top;
    stack->top = node;
}

int main() {
    char *str = (char *) malloc(1000001);
    char *bomb = (char *) malloc(37);
    char *answer = (char *) malloc(1000001);
    
    scanf("%s", str);
    scanf("%s", bomb);
    
    struct Stack stack;
    stack_init(&stack);
    struct Node *node = (struct Node *) malloc(sizeof(struct Node));
    node_init(node, 0);
    stack_push(&stack, node);
    
    int str_len = strlen(str);
    int bomb_len = strlen(bomb);
    
    int tail = 0;
    for (int i = 0; i < str_len; i++) {
        answer[tail++] = str[i];
        answer[tail] = 0;
        // printf("Step %d: %s\n", i, answer);
        struct Node *top = stack.top;
        if (str[i] == bomb[top->value]) {
            if (top->value == bomb_len - 1) {
                tail -= bomb_len;
                answer[tail] = 0;
                stack_pop(&stack);
                
                if (stack.top == NULL) {
                    struct Node *new_node = (struct Node *) malloc(sizeof(struct Node));
                    node_init(new_node, 0);
                    stack_push(&stack, new_node);
                }
            }
            else {
                top->value++;
            }
        }
        else if (str[i] == bomb[0]) {
            struct Node *new_node = (struct Node *) malloc(sizeof(struct Node));
            node_init(new_node, 1);
            stack_push(&stack, new_node);
        }
        else {
            stack_drop(&stack);
            struct Node *new_node = (struct Node *) malloc(sizeof(struct Node));
            node_init(new_node, 0);
            stack_push(&stack, new_node);
        }
    }
    
    if (tail == 0) {
        printf("FRULA");
    }
    else {
        printf("%s\n", answer);
    }
    
    
    stack_drop(&stack);
    free(str);
    free(bomb);
    free(answer);

    return 0;
}
