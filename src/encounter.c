#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "hashmap.h"
#include "availability.h"  

/**
    * @struct Item
    * @brief Identifies a sign or potions.
*/
typedef struct {
    int type; // 0 = Sign, 1 = Potion
    char *name;
} Item;

/**
    * @struct ItemList
    * @brief Holds a list of effective items against a monster.
*/
typedef struct {
    Item *items;
    int size;
    int capacity;
    char monster_name[1024];
} ItemList;

/**
    * @struct Bestiary
    * @brief A collection of known monsters and the potions and signs that are effective against them.
*/
typedef struct {
    ItemList *effective_items;
    int size;
    int capacity;
} Bestiary;

/**
    * @brief Parses and processes the "Geralt encounters" command.
    *
    * This function takes a command string describing a monster that Geralt encounters
    * and checks if Geralt is prepared for the encounter based on his potions.
    * If Geralt is prepared, it updates the potions and trophies.
    *
    * @param line The full command input string starting with "Geralt encounters".
    * @param bestiary The collection of monsters and their effective items.
    * @param potions The hashmap of potions .
    * @param trophies The hashmap of trophies .
    *
    * @return 1 if the encounter is successfully processed, 0 otherwise.
*/
int encounter_parser(const char* line, Bestiary* bestiary, HashMap *potions, HashMap *trophies) {
    
    if (strncmp(line, "Geralt encounters a ", 20) != 0) {
        // If the line does not start with "Geralt encounters a" return invalid
        printf("INVALID\n");
        return 0;
    }
    
    
    const char *monster_name = line + 20;
    
    
    if (!isValidNameForMonster(monster_name)) {
        // If the monster name is invalid, return invalid
        printf("INVALID\n");
        return 0;
    }

    // Check that is there a monster with this name in the bestiary
    int found = 0;
    ItemList *itemlist = NULL;

    for (int i = 0; i < bestiary->size; i++) {
        if (strcmp(bestiary->effective_items[i].monster_name, monster_name) == 0) {
            found = 1;
            itemlist = &bestiary->effective_items[i];
            break;
        }
    }
    // If the monster is not in the bestiary, return invalid
    if (!found || itemlist->size == 0) {
        printf("Geralt is unprepared and barely escapes with his life\n");
        return 0;
    }

    // Check if Geralt has the required items in his potions
    int effective_found = 0;
    for (int i = 0; i < itemlist->size; i++) {
        if (itemlist->items[i].type == 0) {
            // Signs are infinite
            effective_found = 1;
            break;
        } else {
            int has_potion;
            int quantity = get(potions, itemlist->items[i].name, &has_potion); 
            if (has_potion && quantity > 0) {
                effective_found = 1;
                break;
            }
        }
    }
    // If Geralt does not have any effective items, return unprepared
    if (!effective_found) {
        printf("Geralt is unprepared and barely escapes with his life\n");
        return 0;
    }

    // Geralt defeats the monster
    printf("Geralt defeats %s\n", monster_name);

    // Remove the potions from the potions
    // If the item is a sign, it is infinite and not removed
    for (int i = 0; i < itemlist->size; i++) {
        if (itemlist->items[i].type == 1) { 
            int has_potion;
            int current_quantity = get(potions, itemlist->items[i].name, &has_potion);
            if (has_potion && current_quantity > 0) {
                if (current_quantity == 1) {
                    remove_key(potions, itemlist->items[i].name); 
                } else {
                    put(potions, itemlist->items[i].name, current_quantity - 1);
                }
            }
        }
    }

    // Update the trophies
    int has_trophy;
    int current_trophies = get(trophies, monster_name, &has_trophy);
    if (!has_trophy) current_trophies = 0;
    put(trophies, monster_name, current_trophies + 1);

    return 1;
}
