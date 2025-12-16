#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TABLE_SIZE 100

typedef struct Entry {
    char* key;
    int value;
    struct Entry* next;
} Entry;

typedef struct {
    Entry** buckets;
    int size;
} HashMap;

unsigned int hash(const char* key) {
    unsigned int hash = 0;
    while (*key) {
        hash = (hash << 5) + *key++;
    }
    return hash % TABLE_SIZE;
}

HashMap* create_map() {
    HashMap* map = malloc(sizeof(HashMap));
    map->size = TABLE_SIZE;
    map->buckets = calloc(TABLE_SIZE, sizeof(Entry*));
    return map;
}

void insert(HashMap* map, const char* key, int value) {
    unsigned int index = hash(key);
    Entry* entry = map->buckets[index];

    while (entry != NULL) {
        if (strcmp(entry->key, key) == 0) {
            entry->value = value;
            return;
        }
        entry = entry->next;
    }

    Entry* new_entry = malloc(sizeof(Entry));
    new_entry->key = strdup(key);
    new_entry->value = value;
    new_entry->next = map->buckets[index];
    map->buckets[index] = new_entry;
}

int get(HashMap* map, const char* key, int* value) {
    unsigned int index = hash(key);
    Entry* entry = map->buckets[index];

    while (entry != NULL) {
        if (strcmp(entry->key, key) == 0) {
            *value = entry->value;
            return 1;
        }
        entry = entry->next;
    }
    return 0;
}

int main() {
    printf("HashMap implementation\n");
    HashMap* map = create_map();

    free(map->buckets);
    free(map);
    return 0;
}
