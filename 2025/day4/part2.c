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
struct llist_t* ll_copy(struct llist_t* head) {
    if (head == NULL) {
        return NULL;
    }
    
    struct llist_t* new_head = NULL;
    struct llist_t* new_current = NULL;
    struct llist_t* old_current = head;
    
    while (old_current != NULL) {
        struct llist_t* new_node = malloc(sizeof(struct llist_t));
        if (new_node == NULL) {
            printf("ERROR: Buy more ram lol\n");
            ll_free(new_head);
            return NULL;
        }
        
        // Copy the data
        memcpy(new_node->line, old_current->line, 256);
        new_node->line_len = old_current->line_len;
        new_node->next = NULL;
        new_node->prev = new_current;
        
        if (new_head == NULL) {
            new_head = new_node;
        } else {
            new_current->next = new_node;
        }
        
        new_current = new_node;
        old_current = old_current->next;
    }
    
    return new_head;
}

int main() {
    const char* file_name = "input.txt";
    FILE* file = fopen(file_name, "r");
    if (file == NULL) {
        printf("ERROR: Couldn't read file %s\n", file_name);
        return 1;
    }

    struct llist_t* main = ll_create();

    if (main == NULL) {
        return 1;
    }

    struct llist_t* main_iter = main;

    char buffer[256];
    while (fgets(buffer, 256, file)) {
        main_iter = ll_append(main_iter, strcspn(buffer, "\r\n"), buffer);
    }

    if (fclose(file) != 0) {
        printf("ERROR: Failed to close file %s\n", file_name);
        return 1;
    }

    main_iter = main;

    struct llist_t* swap = ll_copy(main);
    struct llist_t* swap_iter = swap;

    // These are just for displaying the results between iterations
    struct llist_t* debug = ll_copy(swap);
    struct llist_t* debug_iter = debug;

    size_t total_number_of_rolls = 0;
    size_t iteration = 0;

    file = fopen("part2_output.txt", "w");
    fclose(file);

    size_t current_number_of_rolls = 0;
    do {
        current_number_of_rolls = 0;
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
                        swap_iter->line[i] = '.';
                        debug_iter->line[i] = 'X';
                        current_number_of_rolls++;
                    }
                }
            }
            main_iter = main_iter->next;
            debug_iter = debug_iter->next;
            swap_iter = swap_iter->next;
        }
        
        if (current_number_of_rolls > 0) {
            // Display info
            file = fopen("part2_output.txt", "a");
            fprintf(file, "ITERATION %lu\n", iteration);
            fprintf(file, "Number of rolls that can be accessed: %lu\n", current_number_of_rolls);
            fprintf(file, "OUTPUT:\n");
            debug_iter = debug;
            while (debug_iter != NULL) {
                fprintf(file, "%s", debug_iter->line);
                debug_iter = debug_iter->next;
            }
            fprintf(file, "\n\n");
            fclose(file);

            ll_free(main);
            ll_free(debug);
            main = ll_copy(swap); // Double buffering? In this economy?!!
            debug = ll_copy(swap);
            main_iter = main;
            swap_iter = swap;
            debug_iter = debug;
            total_number_of_rolls += current_number_of_rolls;
            iteration++;
        }
    } while (current_number_of_rolls > 0);

    printf("Number of rolls that can be accessed in total: %lu\n", total_number_of_rolls);

    ll_free(main);
    ll_free(swap);
    ll_free(debug);

    return 0;
}