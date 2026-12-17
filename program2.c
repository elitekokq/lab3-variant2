#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "lab3.h"
#include "operations2.h"

void free_strings(char **strings, int count) {
    for (int i = 0; i < count; i++) {
        free(strings[i]);
    }
    free(strings);
}

int read_strings(FILE *file, int stop_at_blank, char ***strings, int *count) {
    char **items = NULL;
    int total = 0;
    int capacity = 0;
    char *line = NULL;
    size_t line_capacity = 0;
    ssize_t length;

    while ((length = getline(&line, &line_capacity, file)) >= 0) {
        while (length > 0 && (line[length - 1] == '\n' || line[length - 1] == '\r')) {
            line[--length] = '\0';
        }
        if (stop_at_blank && length == 0) {
            break;
        }
        if (total == capacity) {
            if (capacity > INT_MAX / 2) {
                break;
            }
            int next_capacity;
            if (capacity == 0) {
                next_capacity = 64;
            } else {
                next_capacity = capacity * 2;
            }
            char **expanded = realloc(items, (size_t)next_capacity * sizeof(*items));
            if (expanded == NULL) {
                break;
            }
            items = expanded;
            capacity = next_capacity;
        }
        items[total] = strdup(line);
        if (items[total] == NULL) {
            break;
        }
        total++;
    }

    int success = (stop_at_blank && length == 0) || (length < 0 && feof(file) && !ferror(file));
    free(line);
    if (!success) {
        free_strings(items, total);
        return 0;
    }

    *strings = items;
    *count = total;
    return 1;
}

int input_strings(char ***strings, int *count) {
    printf("вводите по одной строке. пустая строка завершает ввод\n");
    if (!read_strings(stdin, 1, strings, count)) {
        printf("не удалось прочитать строки\n");
        return 0;
    }
    if (*count == 0) {
        printf("вы не ввели ни одной строки\n");
        return 0;
    }
    return 1;
}

int load_string_test(const char *filename, char ***strings, int *count) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        return 0;
    }
    int success = read_strings(file, 0, strings, count);
    fclose(file);
    return success;
}

void print_strings(char **strings, int count) {
    for (int i = 0; i < count; i++) {
        puts(strings[i]);
    }
}

void print_string_stack(StringNode *head) {
    while (head != NULL) {
        puts(head->value);
        head = head->next;
    }
}

int save_strings(const char *filename, char **strings, int count, StringNode *sorted) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        return 0;
    }

    fprintf(file, "исходные строки:\n");
    for (int i = 0; i < count; i++) {
        fprintf(file, "%s\n", strings[i]);
    }
    fprintf(file, "\nотсортированные строки:\n");
    while (sorted != NULL) {
        fprintf(file, "%s\n", sorted->value);
        sorted = sorted->next;
    }

    int success = !ferror(file);
    if (fclose(file) != 0) {
        return 0;
    }
    return success;
}

double measure_string_time(char **strings, int count, int use_merge) {
    int repeats = 10;
    double total = 0;

    for (int i = 0; i < repeats; i++) {
        StringNode *head = create_string_stack(strings, count);
        if (head == NULL) {
            return -1;
        }

        clock_t start = clock();
        if (use_merge) {
            head = merge_sort_strings(head);
        } else {
            head = insertion_sort_strings(head);
        }
        clock_t finish = clock();
        free_string_stack(head);

        if (start == (clock_t)-1 || finish == (clock_t)-1) {
            return -1;
        }
        total += (double)(finish - start) / CLOCKS_PER_SEC;
    }
    return total * 1000 / repeats;
}

int benchmark_strings(void) {
    int sizes[] = {100, 250, 500, 1000, 2000, 4000, 8000, 12000, 16000,
                   20000, 25000, 32000, 40000, 50000};
    int total = 14;
    struct {
        double insertion_ms;
        double merge_ms;
    } results[total];

    printf("\nколичество   вставками (мс)   слиянием (мс)\n");

    for (int i = 0; i < total; i++) {
        char filename[100];
        char **strings;
        int count;

        snprintf(filename, sizeof(filename), "tests/strings/test_%d.txt", sizes[i]);
        if (!load_string_test(filename, &strings, &count)) {
            fprintf(stderr, "ошибка чтения %s\n", filename);
            return 0;
        }
        if (count != sizes[i]) {
            fprintf(stderr, "ожидалось %d строк в %s, прочитано %d\n", sizes[i], filename, count);
            free_strings(strings, count);
            return 0;
        }

        double t1 = measure_string_time(strings, count, 0);
        double t2 = measure_string_time(strings, count, 1);
        free_strings(strings, count);
        if (t1 < 0 || t2 < 0) {
            fprintf(stderr, "не удалось замерить сортировки для %s\n", filename);
            return 0;
        }

        results[i].insertion_ms = t1;
        results[i].merge_ms = t2;
        printf("%-12d %-17.6f %.6f\n", count, t1, t2);
    }

    FILE *csv = fopen("benchmark_strings.csv", "w");
    if (csv == NULL) {
        fprintf(stderr, "не удалось открыть benchmark_strings.csv для записи\n");
        return 0;
    }
    fprintf(csv, "count,insertion_ms,merge_ms\n");
    for (int i = 0; i < total; i++) {
        fprintf(csv, "%d,%.6f,%.6f\n", sizes[i], results[i].insertion_ms, results[i].merge_ms);
    }

    int success = !ferror(csv);
    if (fclose(csv) != 0 || !success) {
        fprintf(stderr, "не удалось сохранить benchmark_strings.csv\n");
        return 0;
    }
    printf("замеры сохранены в benchmark_strings.csv\n");
    return 1;
}

void sort_string_input(void) {
    char **strings = NULL;
    int count = 0;

    if (!input_strings(&strings, &count)) {
        return;
    }
    StringNode *stack = create_string_stack(strings, count);
    if (stack == NULL) {
        printf("не удалось создать стек\n");
        free_strings(strings, count);
        return;
    }

    printf("\nисходные строки:\n");
    print_strings(strings, count);
    printf("\nстек (с вершины):\n");
    print_string_stack(stack);

    stack = insertion_sort_strings(stack);
    printf("\nотсортированные строки:\n");
    print_string_stack(stack);

    if (save_strings("strings.txt", strings, count, stack)) {
        printf("результат сохранён в strings.txt\n");
    } else {
        printf("не удалось сохранить файл\n");
    }
    free_string_stack(stack);
    free_strings(strings, count);
}

void run_string_menu(void) {
    while (1) {
        printf("\n1. ввести строки и отсортировать\n");
        printf("2. сравнить время двух сортировок\n");
        printf("3. выход\n");
        int choice = get_choice();

        if (choice == 1) {
            sort_string_input();
        } else if (choice == 2) {
            benchmark_strings();
        } else {
            break;
        }
    }
}
