#include <stdio.h>
#include <memory.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <inttypes.h>

typedef struct {
    uint64_t lower;
    uint64_t upper;
} range_t;

typedef struct {
    range_t* items;
    size_t count;
    size_t capacity;
} ranges_t;

typedef struct {
    uint64_t* items;
    size_t count;
    size_t capacity;
} ingredients_t;

#define DA_APPEND(da, item)                                                    \
    do {                                                                       \
        if ((da)->count >= (da)->capacity) {                                   \
            (da)->capacity = (da)->capacity == 0 ? 8 : (da)->capacity * 2;    \
            (da)->items = realloc((da)->items, (da)->capacity * sizeof(*(da)->items)); \
            if ((da)->items == NULL) {                                         \
                printf("ERROR: Buy more ram lol\n");                           \
                exit(1);                                                       \
            }                                                                  \
        }                                                                      \
        (da)->items[(da)->count++] = (item);                                   \
    } while (0)


// Compare em by their lower
int compare_ranges(const void* a, const void* b) {
    const range_t* r1 = (const range_t*)a;
    const range_t* r2 = (const range_t*)b;
    if (r1->lower < r2->lower) return -1;
    if (r1->lower > r2->lower) return 1;
    return 0;
}

int main() {

    // --------------------------------
    // Part 1
    const char* file_name = "input.txt";
    FILE* file = fopen(file_name, "r");
    if (file == NULL) {
        printf("ERROR: Couldn't read file %s\n", file_name);
        return 1;
    }

    ranges_t ranges = {0};
    ranges.capacity = 256;
    ranges.count = 0;
    ranges.items = malloc(sizeof(range_t) * ranges.capacity);
    if (ranges.items == NULL) {
        printf("ERROR: Buy more ram lol\n");
        return 1;
    }
    memset(ranges.items, 0, sizeof(range_t));

    ingredients_t ingredients = {0};
    ingredients.capacity = 1024;
    ingredients.count = 0;
    ingredients.items = malloc(sizeof(uint64_t) * ingredients.capacity);
    if (ingredients.items == NULL) {
        printf("ERROR: Buy more ram lol\n");
        return 1;
    }
    memset(ingredients.items, 0, sizeof(uint64_t));

    char buffer[64];
    while (fgets(buffer, 64, file)) {
        uint64_t lower, upper, ing = 0;
        if (sscanf(buffer, "%llu-%llu", &lower, &upper) == 2) {
            range_t r = {0};
            r.lower = lower;
            r.upper = upper;
            DA_APPEND(&ranges, r);
        }
        else if (sscanf(buffer, "%llu", &ing) == 1) {
            DA_APPEND(&ingredients, ing);
        }
    }
    fclose(file);


    // Merge ranges cuz why not
    qsort(ranges.items, ranges.count, sizeof(range_t), compare_ranges);
    ranges_t merged = {0};
    merged.capacity = 256;
    merged.count = 0;
    merged.items = malloc(sizeof(range_t) * merged.capacity);
    if (merged.items == NULL) {
        printf("ERROR: Buy more ram lol\n");
        return 1;
    }
    memset(merged.items, 0, sizeof(range_t));
    if (ranges.count > 0) {
        range_t current = ranges.items[0];
        
        for (size_t i = 1; i < ranges.count; i++) {
            range_t* next = &ranges.items[i];
            if (next->lower <= current.upper + 1) {
                if (next->upper > current.upper) {
                    current.upper = next->upper;
                }
            } else {
                DA_APPEND(&merged, current);
                current = *next;
            }
        }
        DA_APPEND(&merged, current);
    }
    free(ranges.items);
    ranges = merged;
    
    size_t fresh_ingredient_count = 0;
    for (size_t i = 0; i < ingredients.count; ++i) {
        uint64_t ingredient = ingredients.items[i];
        for (size_t j = 0; j < ranges.count; ++j) {
            range_t* range = &ranges.items[j];
            if (ingredient <= range->upper && ingredient >= range->lower) {
                fresh_ingredient_count++;
                break;
            }
        }
    }
    printf("There are %lu fresh ingredients in the database\n", fresh_ingredient_count);

    // --------------------------------
    // Part 2
    // We already merge the ranges, so this is insanely simple to do:
    // Glad the merging turned out to be useful, cuz I did waste some time figuring it out
    uint64_t fresh_id_count = 0;
    for (size_t i = 0; i < ranges.count; ++i) {
        range_t* range = &ranges.items[i];
        fresh_id_count += range->upper - range->lower + 1;
    }
    printf("There are %llu fresh ingredients in total\n", fresh_id_count);

    
    return 0;
}