#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "hashmap.h"
#include "availability.h"


/**
 * @struct Item
 * @brief Holds a alchemy item, which can be sign or potion.
 */
typedef struct {
    int type;       /**< 0 for Sign, 1 for Potion */
    char *name;     /**< it is the name of item */
} Item;

/**
 * @struct ItemList
 * @brief Holds effective items for a monster.
 */
typedef struct {
    Item *items;                /**< Array which are holding effective items */
    int size;                   /**< number of items */
    int capacity;               /**< capacity of array */
    char monster_name[1024];    /**< name of monster */
} ItemList;

/**
 * @struct Bestiary
 * @brief Represents all bestiary with monsters.
 */
typedef struct {
    ItemList *effective_items;  /**< Array of ItemLists */
    int size;                   /**< size of monsters in the bestiary */
    int capacity;               /**< capacity of bestiary */
} Bestiary;

/**
 * @struct Ingredient
 * @brief Hold a single alchemy ingredient.
 */
typedef struct {
    int quantity;           /**< Quantity of ingredient */
    char name[1024];        /**< Name of  ingredient */
} Ingredient;

/**
 * @struct Recipe
 * @brief Holding a potion recipe includes ingredients.
 */
typedef struct {
    char name[1024];                /**< Name of potion */
    Ingredient *ingredients_of_recipe;  /**< List of ingredients */
    int size;                       /**< Number of ingredients */
    int capacity;                   /**< Capacity of ingredients list */
} Recipe;

/**
 * @struct Recipes
 * @brief A dynamic list of already known potion recipes.
 */
typedef struct {
    Recipe* items;     /**< Array of recipes */
    int size;          /**< Number of recipes */
    int capacity;      /**< Capacity of the array */
} Recipes;


/**
 * @brief Checks the character is space.
 *
 * @param c Character to check.
 * @return 1 if it's a whitespace, 0 else.
 */
int is_space1(char c) {
    return c == ' ' || c == '\t' || c == '\n' || c == '\r' || c == '\f'||c=='\v';
}

/**
 * @brief Adds effective item for monster in bestiary.
 *
 * If the monster already in, updates it's list. Else, adds a new entry.
 *
 * @param monster_name Name of the monster.
 * @param item The item (sign or potion) that will be added.
 * @param bestiary Pointer to bestiary.
 * @return 0 if added successfully, 1 if duplicate, -1 if new monster added.
 */
int add_item(char *monster_name, Item item, Bestiary *bestiary);


void print_bestiary(Bestiary *bestiary);

/**
 * @brief Parses "Geralt learns ..." command.
 *
 * Handle the cases:
 * 1. Potion is effective against given monster
 * 2. Sign is effective against given monster
 * 3. Potion consists of ingredients (recipe)
 *
 * @param line The input line which is containing the learns command.
 * @param recipes Pointer to the Recipes list.
 * @param bestiary Pointer to the Bestiary.
 * @return 0 on successful execution, or if already known; otherwise 0 after printing "INVALID".
 */
int learn(const char *line,Recipes *recipes,Bestiary *bestiary){
    const char *learn_line = line + 14; // Skip Geralt learns
    if (strncmp(line, "Geralt learns ", 14) != 0) { // Check if same
    printf("INVALID\n");
    return 0;
}

    char *copy = malloc(strlen(learn_line) + 1);
    strcpy(copy, learn_line);

    if (strstr(copy, " potion is effective against ")) { // Look for this pattern.
        char potion_name[1024];
        char target[1024];
        int len=strstr(copy, " potion is effective against ") - copy; // Take the left side for potion name 
        strncpy(potion_name,copy,len);
        potion_name[len] = '\0';

        const char *target_start = strstr(copy, " potion is effective against ") + 29;
        strcpy(target, target_start);
        
        if (isValidNameForPotion(potion_name) && isValidNameForMonster(target)){ // Check whether potion_name and monster_name are valid. 
            Item item;  // If all of these are valid, create an item. Create an item. 
            item.name = strdup(potion_name);
            item.type=1;
            add_item(target,item,bestiary); // Add the item to bestiary.
        }

        else{
            printf("INVALID\n");
        }

    }
    else if (strstr(copy, "sign is effective against ")){ // Look for this pattern.
        char sign_name[1024];
        char target[1024];
        int len=strstr(copy, " sign is effective against ") - copy; // Take the left side for sign_name.
        strncpy(sign_name,copy,len);
        sign_name[len] = '\0';

        const char *target_start = strstr(copy, " sign is effective against ") + 27; // Go to the right side for target monster_name. 
        strcpy(target, target_start);
        
        if (isValidNameForSign(sign_name) && isValidNameForMonster(target)){ // Check whether it is valid.
            Item item; // If valid, create a new item.
            item.name = strdup(sign_name);
            item.type=0;
            add_item(target,item,bestiary);
        }

        else{
            printf("INVALID\n");
        }
    }
    else if (strstr(copy, " potion consists of")) { //Look for this pattern. 
        char potion_name[1024];
        char ingredients[1024];
        int len=strstr(copy, " potion consists of") - copy; // Take the left side for potion name.
        strncpy(potion_name,copy,len);
        potion_name[len] = '\0';

        if (isValidNameForPotion(potion_name)==false) { // Check whether if potion_name valid.
            printf("INVALID\n");
            return 0;
        }

        const char *ingStart = strstr(copy, " potion consists of") + 19; // Go to right side for ingredients.

        char *tmp = (char *)ingStart; 
        while (is_space1(*tmp)) tmp++; // Trim the spaces.
        if (*tmp == ',') { // If starts with comma, return invalid.
            printf("INVALID\n");
            return 0;
        }
        strcpy(ingredients, ingStart);

        if (strstr(ingredients, ",,")) { // If there are multiple commas, return invalid.
            printf("INVALID\n");
            return 0;
        }

        if (ingredients[strlen(ingredients) - 1] == ',') { // If there is a comma at the end, return invalid.
            printf("INVALID\n");
            return 0;
        }
        
        if (recipes->size == recipes->capacity) { // If the recipes array is full, double it's capacity.
            recipes->capacity *= 2;
            recipes->items = realloc(
                recipes->items,
                sizeof(Recipe) * recipes->capacity);
        }

        recipes->items[recipes->size].ingredients_of_recipe=malloc(sizeof(Ingredient)*32);
        recipes->items[recipes->size].capacity=32;
        recipes->items[recipes->size].size=0;

        strcpy(recipes->items[recipes->size].name, potion_name);


        char *each_ing=strtok(ingredients,","); // Parse the ingredients.

        if (each_ing==NULL){ // If there is no ingredient, return invalid.
            printf("INVALID\n");
            return 0;
        }

        while (each_ing!=NULL){ // While there are ingredients.

            if (*each_ing == '\0') { // If there is empty ingredient,return invalid.
                printf("INVALID\n");
                return 0;
            }
            while (*each_ing == ' ') each_ing++; // Trim spaces.

            if (!isValidQuantityToken(each_ing)) { // Iff integer string pair is not valid, return invalid.
            printf("INVALID\n");
            return 0;
        }

            char* end_ptr = each_ing + strlen(each_ing) - 1; 
            while (end_ptr > each_ing && is_space1(*end_ptr)) { // Trim spaces.
                *end_ptr = '\0';
                end_ptr--;
            }            
            int quantity;
            char name[1024];
            Ingredient ingredient;
            if (sscanf(each_ing, "%d %[^\n]", &quantity, name) == 2){ // If sscanf works well, parse the quantity and name.
                if (isValidNameForIngredient(name) && quantity>0){ // Check whether name valid and quantity is positive.
                    strcpy(ingredient.name,name);
                    ingredient.quantity=quantity;

                    if (recipes->items[recipes->size].size == recipes->items[recipes->size].capacity) { // Iff recipes is full, realloc and double the capacity.
                        recipes->items[recipes->size].capacity*=2;
                        recipes->items[recipes->size].ingredients_of_recipe = realloc(
                            recipes->items[recipes->size].ingredients_of_recipe,
                            sizeof(Ingredient) * recipes->items[recipes->size].capacity);
                    }

                    recipes->items[recipes->size].ingredients_of_recipe[recipes->items[recipes->size].size]=ingredient;
                    recipes->items[recipes->size].size++;
                }

                else{
                    printf("INVALID\n");
                    return 0;
                }
            }
            else{
                printf("INVALID\n");
                return 0;
            }

            each_ing=strtok(NULL,","); //Parse the next ingredient.
        }

        for (int i=0;i<recipes->size;i++){ // Check if the potion name is already in recipes.
            if (!strcmp(recipes->items[i].name,potion_name)){
                printf("Already known formula\n");
                return 0;
            }
        }
        printf("New alchemy formula obtained: %s\n",potion_name); // Else, add the new recipe to the recipes.
        recipes->size++;

    } else {
        printf("INVALID\n");
    }
    free(copy);
    return 0;
}

int add_item(char *monster_name, Item item, Bestiary *bestiary){ 
    for (int i = 0; i < bestiary->size; i++) {
        if (!strcmp(bestiary->effective_items[i].monster_name, monster_name)) { // If monster already in the bestiary
            for (int j = 0; j < bestiary->effective_items[i].size; j++) {
                if (!strcmp(bestiary->effective_items[i].items[j].name, item.name) && bestiary->effective_items[i].items[j].type == item.type) { // If item is already in the list
                    printf("Already known effectiveness\n");
                    return 1;
                }
            }
            if (bestiary->effective_items[i].size == bestiary->effective_items[i].capacity) { // If list is ful double the capacity.
                bestiary->effective_items[i].capacity *= 2;
                bestiary->effective_items[i].items = realloc(bestiary->effective_items[i].items,sizeof(Item) * bestiary->effective_items[i].capacity);
            }
            bestiary->effective_items[i].items[bestiary->effective_items[i].size] = item; // Add item to list.
            bestiary->effective_items[i].size++;
            printf("Bestiary entry updated: %s\n", bestiary->effective_items[i].monster_name);
            return 0;
        }
    }
    if (bestiary->size == bestiary->capacity) { // If bestiary full double capacity.
        bestiary->capacity *= 2;
        bestiary->effective_items = realloc(bestiary->effective_items,sizeof(ItemList) * bestiary->capacity);
    }
    strcpy(bestiary->effective_items[bestiary->size].monster_name, monster_name); // Add monster name.
    bestiary->effective_items[bestiary->size].items = malloc(sizeof(Item) * 16); // Allocate memory for items.
    bestiary->effective_items[bestiary->size].capacity = 16;
    bestiary->effective_items[bestiary->size].size = 0;
    bestiary->effective_items[bestiary->size].items[0] = item;
    bestiary->effective_items[bestiary->size].size++;
    printf("New bestiary entry added: %s\n", monster_name);
    bestiary->size++;
    return -1;
}
