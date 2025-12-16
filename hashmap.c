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

int main() {
    printf("HashMap implementation\n");
    HashMap* map = create_map();

    free(map->buckets);
    free(map);
    return 0;
}
