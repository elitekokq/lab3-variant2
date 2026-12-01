#include <stdlib.h>
#include "lab3.h"

void push_node(Node **top, Node *node) {
    node->next = *top;
    *top = node;
}

Node *push(Node *top, int value) {
    Node *node = malloc(sizeof(*node));
    if (node == NULL) {
        return NULL;
    }
    node->value = value;
    push_node(&top, node);
    return top;
}

Node *pop(Node **top) {
    if (*top == NULL) {
        return NULL;
    }
    Node *node = *top;
    *top = node->next;
    node->next = NULL;
    return node;
}

Node *create_stack(int *numbers, int count) {
    Node *top = NULL;
    for (int i = 0; i < count; i++) {
        Node *new_top = push(top, numbers[i]);
        if (new_top == NULL) {
            free_stack(top);
            return NULL;
        }
        top = new_top;
    }
    return top;
}

void free_stack(Node *head) {
    while (head != NULL) {
        free(pop(&head));
    }
}

void move_all(Node **from, Node **to) {
    while (*from != NULL) {
        push_node(to, pop(from));
    }
}

Node *insertion_sort(Node *head) {
    Node *sorted = NULL;
    Node *temporary = NULL;

    while (head != NULL) {
        Node *node = pop(&head);
        while (sorted != NULL && sorted->value <= node->value) {
            push_node(&temporary, pop(&sorted));
        }
        push_node(&sorted, node);
        move_all(&temporary, &sorted);
    }
    return sorted;
}

Node *merge_stacks(Node *left, Node *right) {
    Node *reversed = NULL;
    Node *sorted = NULL;

    while (left != NULL && right != NULL) {
        if (left->value <= right->value) {
            push_node(&reversed, pop(&left));
        } else {
            push_node(&reversed, pop(&right));
        }
    }
    move_all(&left, &reversed);
    move_all(&right, &reversed);
    move_all(&reversed, &sorted);
    return sorted;
}

Node *sort_top(Node **input, size_t count) {
    if (count == 0) {
        return NULL;
    }
    if (count == 1) {
        return pop(input);
    }

    size_t left_count = count / 2;
    Node *left = sort_top(input, left_count);
    Node *right = sort_top(input, count - left_count);
    return merge_stacks(left, right);
}

Node *merge_sort(Node *head) {
    Node *temporary = NULL;
    size_t count = 0;

    while (head != NULL) {
        push_node(&temporary, pop(&head));
        count++;
    }
    move_all(&temporary, &head);
    return sort_top(&head, count);
}
