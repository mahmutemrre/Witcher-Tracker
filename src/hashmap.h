#ifndef HASHMAP_H
#define HASHMAP_H

typedef struct Entry Entry;
typedef struct HashMap HashMap;

HashMap* create_map();
void put(HashMap* map, const char* key, int value);
int get(HashMap* map, const char* key, int* found);
void remove_key(HashMap* map, const char* key);
int compare_keys(const void* a, const void* b);
void print_all_pairs(HashMap* map);
void free_map(HashMap* map);
#endif