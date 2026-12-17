#ifndef OPERATIONS2_H
#define OPERATIONS2_H

#include <stddef.h>

typedef struct StringNode {
    char *value;
    size_t uppercase;
    struct StringNode *next;
} StringNode;

StringNode *push_string(StringNode *top, const char *value);
StringNode *pop_string(StringNode **top);
StringNode *create_string_stack(char **strings, int count);
void free_string_stack(StringNode *head);
StringNode *insertion_sort_strings(StringNode *head);
StringNode *merge_sort_strings(StringNode *head);

#endif
