#include <stdlib.h>
#include <string.h>
#include "operations2.h"

size_t count_uppercase(const char *value) {
    size_t count = 0;
    for (const unsigned char *p = (const unsigned char *)value; *p != '\0'; p++) {
        if ((*p >= 'A' && *p <= 'Z') ||
            (*p == 0xD0 && (p[1] == 0x81 || (p[1] >= 0x90 && p[1] <= 0xAF)))) {
            count++;
        }
    }
    return count;
}

int compare_string_nodes(const StringNode *left, const StringNode *right) {
    if (left->uppercase < right->uppercase) {
        return -1;
    }
    if (left->uppercase > right->uppercase) {
        return 1;
    }
    return strcmp(left->value, right->value);
}

void push_string_node(StringNode **top, StringNode *node) {
    node->next = *top;
    *top = node;
}

StringNode *push_string(StringNode *top, const char *value) {
    StringNode *node = malloc(sizeof(*node));
    if (node == NULL) {
        return NULL;
    }
    size_t size = strlen(value) + 1;
    node->value = malloc(size);
    if (node->value == NULL) {
        free(node);
        return NULL;
    }
    memcpy(node->value, value, size);
    node->uppercase = count_uppercase(value);
    push_string_node(&top, node);
    return top;
}

StringNode *pop_string(StringNode **top) {
    if (*top == NULL) {
        return NULL;
    }
    StringNode *node = *top;
    *top = node->next;
    node->next = NULL;
    return node;
}

StringNode *create_string_stack(char **strings, int count) {
    StringNode *top = NULL;
    for (int i = count - 1; i >= 0; i--) {
        StringNode *new_top = push_string(top, strings[i]);
        if (new_top == NULL) {
            free_string_stack(top);
            return NULL;
        }
        top = new_top;
    }
    return top;
}

void free_string_stack(StringNode *head) {
    while (head != NULL) {
        StringNode *node = pop_string(&head);
        free(node->value);
        free(node);
    }
}

void move_all_strings(StringNode **from, StringNode **to) {
    while (*from != NULL) {
        push_string_node(to, pop_string(from));
    }
}

StringNode *insertion_sort_strings(StringNode *head) {
    StringNode *sorted = NULL;
    StringNode *temporary = NULL;

    while (head != NULL) {
        StringNode *node = pop_string(&head);
        while (sorted != NULL && compare_string_nodes(sorted, node) <= 0) {
            push_string_node(&temporary, pop_string(&sorted));
        }
        push_string_node(&sorted, node);
        move_all_strings(&temporary, &sorted);
    }
    return sorted;
}

StringNode *merge_string_stacks(StringNode *left, StringNode *right) { //сливание в один
    StringNode *reversed = NULL;
    StringNode *sorted = NULL;

    while (left != NULL && right != NULL) {
        if (compare_string_nodes(left, right) <= 0) {
            push_string_node(&reversed, pop_string(&left));
        } else {
            push_string_node(&reversed, pop_string(&right));
        }
    }
    move_all_strings(&left, &reversed);
    move_all_strings(&right, &reversed);
    move_all_strings(&reversed, &sorted);
    return sorted;
}

StringNode *sort_string_top(StringNode **input, size_t count) { //сортировка
    if (count == 0) {
        return NULL;
    }
    if (count == 1) {
        return pop_string(input);
    }

    size_t left_count = count / 2;
    StringNode *left = sort_string_top(input, left_count);
    StringNode *right = sort_string_top(input, count - left_count);
    return merge_string_stacks(left, right);
}

StringNode *merge_sort_strings(StringNode *head) { //подсчет элементов и запуск
    StringNode *temporary = NULL;
    size_t count = 0;

    while (head != NULL) {
        push_string_node(&temporary, pop_string(&head));
        count++;
    }
    move_all_strings(&temporary, &head);
    return sort_string_top(&head, count);
}
