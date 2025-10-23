#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "hashmap.h"

#define TABLE_SIZE 100

struct Entry {
    char* key;
    int value;
    struct Entry* next;
};

struct HashMap {
    Entry* buckets[TABLE_SIZE];
};

typedef struct {
    char* key;
    int value;
} KeyValuePair;


unsigned int hash(const char* key) {
    unsigned long hash = 5381;
    int c;
    while ((c = *key++))
        hash = ((hash << 5) + hash) + c;
    return hash % TABLE_SIZE;
}

HashMap* create_map() {
    HashMap* map = malloc(sizeof(HashMap));
    for (int i = 0; i < TABLE_SIZE; i++)
        map->buckets[i] = NULL;
    return map;
}

Entry* create_entry(const char* key, int value) {
    Entry* entry = malloc(sizeof(Entry));
    entry->key = strdup(key);
    entry->value = value;
    entry->next = NULL;
    return entry;
}

void put(HashMap* map, const char* key, int value) {
    unsigned int index = hash(key);
    Entry* current = map->buckets[index];

    while (current) {
        if (strcmp(current->key, key) == 0) {
            current->value = value;
            return;
        }
        current = current->next;
    }

    Entry* new_entry = create_entry(key, value);
    new_entry->next = map->buckets[index];
    map->buckets[index] = new_entry;
}

int get(HashMap* map, const char* key, int* found) {
    unsigned int index = hash(key);
    Entry* current = map->buckets[index];

    while (current) {
        if (strcmp(current->key, key) == 0) {
            *found = 1;
            return current->value;
        }
        current = current->next;
    }

    *found = 0;
    return -1;
}

void remove_key(HashMap* map, const char* key) {
    unsigned int index = hash(key);
    Entry* current = map->buckets[index];
    Entry* prev = NULL;

    while (current) {
        if (strcmp(current->key, key) == 0) {
            if (prev) prev->next = current->next;
            else map->buckets[index] = current->next;

            free(current->key);
            free(current);
            return;
        }
        prev = current;
        current = current->next;
    }
}

void free_map(HashMap* map) {
    for (int i = 0; i < TABLE_SIZE; i++) {
        Entry* current = map->buckets[i];
        while (current) {
            Entry* temp = current;
            current = current->next;
            free(temp->key);
            free(temp);
        }
    }
    free(map);
}

int compare_keys(const void* a, const void* b) {
    KeyValuePair* kv1 = (KeyValuePair*)a;
    KeyValuePair* kv2 = (KeyValuePair*)b;
    return strcmp(kv1->key, kv2->key);
}

void print_all_pairs(HashMap* map) {
    KeyValuePair* list = malloc(sizeof(KeyValuePair) * 1000); // tahmini kapasite
    int count = 0;

    for (int i = 0; i < TABLE_SIZE; i++) {
        Entry* current = map->buckets[i];
        while (current) {
            list[count].key = current->key;
            list[count].value = current->value;
            count++;
            current = current->next;
        }
    }

    if (count == 0) {
        printf("None\n");
        free(list);
        return;
    }

    qsort(list, count, sizeof(KeyValuePair), compare_keys);
    
    for (int i = 0; i < count; i++) {
        if (i > 0) printf(", ");
        printf("%d %s", list[i].value, list[i].key);
    }
    printf("\n");

    free(list);
}