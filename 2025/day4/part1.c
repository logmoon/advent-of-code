#include <stdio.h>
#include <memory.h>
#include <string.h>
#include <stdlib.h>

struct llist_t {
    char line[256];
    size_t line_len;
    struct llist_t* next;
    struct llist_t* prev;
};

struct llist_t* ll_create() {
    struct llist_t* main = (struct llist_t*)malloc(sizeof(struct llist_t));
    if (main == NULL) {
        printf("ERROR: Buy more ram lol\n");
        return NULL;
    }
    memset(main, 0, sizeof(struct llist_t));
    main->prev = NULL;
    return main;
}
struct llist_t* ll_append(struct llist_t* current, size_t new_line_len, char new_line[256]) {
    current->line_len = new_line_len;
    memcpy(current->line, new_line, 256);

    struct llist_t* next = (struct llist_t*)malloc(sizeof(struct llist_t));
    memset(next, 0, sizeof(struct llist_t));

    current->next = next;
    next->prev = current;

    current = next;
    return current;
}
void ll_free(struct llist_t* main) {
    struct llist_t* current = main;
    
    while (current != NULL) {
        struct llist_t* next = current->next;
        free(current);
        current = next;
    }
}

int main() {
    const char* file_name = "input.txt";
    FILE* file = fopen(file_name, "r");
    if (file == NULL) {
        printf("ERROR: Couldn't read file %s\n", file_name);
        return 1;
    }

    struct llist_t* main = ll_create();
    struct llist_t* debug = ll_create(); // Just so we can write the output to stdout or to a file

    if (main == NULL || debug == NULL) {
        return 1;
    }

    struct llist_t* main_iter = main;
    struct llist_t* debug_iter = debug;

    char buffer[256];
    while (fgets(buffer, 256, file)) {
        main_iter = ll_append(main_iter, strcspn(buffer, "\r\n"), buffer);
        debug_iter = ll_append(debug_iter, strcspn(buffer, "\r\n"), buffer);
    }

    if (fclose(file) != 0) {
        printf("ERRPR: Failed to close file %s\n", file_name);
        return 1;
    }

    main_iter = main;
    debug_iter = debug;

    size_t number_of_rolls = 0;
    while (main_iter->next != NULL) {
        for (size_t i = 0; i < main_iter->line_len; ++i) {
            if (main_iter->line[i] == '@') {
                size_t counter = 0;
                // Right
                if (i < main_iter->line_len - 1) {
                    counter = main_iter->line[i+1] == '@' ? counter + 1 : counter;
                }
                // Left
                if (i >= 1) {
                    counter = main_iter->line[i-1] == '@' ? counter + 1 : counter;
                }
                // Up
                if (main_iter->prev != NULL) {
                    counter = main_iter->prev->line[i] == '@' ? counter + 1 : counter;
                    // Up Right
                    if (i < main_iter->prev->line_len - 1) {
                        counter = main_iter->prev->line[i+1] == '@' ? counter + 1 : counter;
                    }
                    // Up Left
                    if (i >= 1) {
                        counter = main_iter->prev->line[i-1] == '@' ? counter + 1 : counter;
                    }
                }
                // Down
                if (main_iter->next != NULL) {
                    counter = main_iter->next->line[i] == '@' ? counter + 1 : counter;
                    // Down Right
                    if (i < main_iter->next->line_len - 1) {
                        counter = main_iter->next->line[i+1] == '@' ? counter + 1 : counter;
                    }
                    // Down Left
                    if (i >= 1) {
                        counter = main_iter->next->line[i-1] == '@' ? counter + 1 : counter;
                    }
                }

                if (counter < 4) {
                    debug_iter->line[i] = 'X';
                    number_of_rolls++;
                }
            }
        }
        main_iter = main_iter->next;
        debug_iter = debug_iter->next;
    }
    ll_free(main);

    printf("Number of rolls of paper that can be accessed by a forklift: %lu\n", number_of_rolls);

    // Let's write the output to a file
    file = fopen("part1_output.txt", "w");
    fprintf(file, "Number of rolls of paper that can be accessed by a forklift: %lu\n\n", number_of_rolls);
    fprintf(file, "OUTPUT:\n\n");
    debug_iter = debug;
    while (debug_iter != NULL) {
        fprintf(file, "%s", debug_iter->line);
        debug_iter = debug_iter->next;
    }
    fclose(file);
    ll_free(debug);

    return 0;
}