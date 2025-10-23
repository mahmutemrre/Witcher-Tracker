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
 * @brief Comparison function to sort items by name.
 *
 * It will be used in qsort function
 *
 * @param a Pointer to the first Item.
 * @param b Pointer to the second Item.
 * @return Negative value if a < b, 0 if equal, positive if a > b .
 */
int compare_by_name_for_item(const void *a, const void *b) {
    const Item *item1 = (const Item *)a;
    const Item *item2 = (const Item *)b;
    return strcmp(item1->name, item2->name);
}

/**
 * @brief Comparison function to sort items by quantity.
 *
 * if same quantity, sort by name.
 * It will be used in qsort function
 *
 * @param a Pointer to the first Item.
 * @param b Pointer to the second Item.
 * @return Negative value if a < b, 0 if equal, positive if a > b .
 */
int compare_by_quantity_for_ingredient(const void *a, const void *b) {
    const Ingredient *ing1 = (const Ingredient *)a;
    const Ingredient *ing2 = (const Ingredient *)b;

    if (ing2->quantity != ing1->quantity) // If different quantities, sort by quantity
        return ing2->quantity - ing1->quantity; 

    return strcmp(ing1->name, ing2->name);       // else, alphabetically by name
}

/**
 * @brief  Gets the input and prints known effective items against a given monster.
 *
 * This function checks if there is knowledge about given monster in bestiary.
 * Ifit is  known, it prints the list of signs and potion that are effective
 * against it.
 *
 * @param monster_name Name of the monster to query.
 * @param bestiary Pointer to the Bestiary which contains all known monster information.
 * @return 1 if effectiveness data is successfully retrieved, 0 if invalid or unknown.
 */
int get_efectiveness(const char* monster_name, Bestiary* bestiary){
    if (!isValidNameForMonster(monster_name)){
        printf("INVALID\n");
        return 0 ;
    }
    
    int is_in_bestiary=0;
    for (int i=0;i<bestiary->size;i++){
        if (strcmp(bestiary->effective_items[i].monster_name,monster_name)==0){
            is_in_bestiary=1;
            ItemList *effective_items = &bestiary->effective_items[i]; // assign the effective_items to the current monster's effective items

            if (effective_items->size == 0) { // If the list is empty, print a message and return 0
                printf("No knowledge of %s\n",monster_name);
                return 0 ;
            }

            Item* tmp_item_array = malloc(effective_items->size * sizeof(Item)); 
            if (!tmp_item_array) { // Check if memory allocation was successful
                return 0;
            }


            for (int k=0;k<effective_items->size;k++){ 
                tmp_item_array[k]=effective_items->items[k];

            }
            qsort(tmp_item_array,effective_items->size,sizeof(Item),compare_by_name_for_item); // Sort the items by name
          
            for(int j=0;j<effective_items->size;j++){ // Print the items
                if(j<effective_items->size-1){
                    printf("%s, ",tmp_item_array[j].name);
                }
                else{
                    printf("%s\n",tmp_item_array[j].name);
                }
            }

            free(tmp_item_array);
        }

    }

    if(!is_in_bestiary){  // If the monster is not found in the bestiary, print a message and return 0
        printf("No knowledge of %s\n",monster_name);
        return 0 ;
    }
    return 1;
}

/**
 * @brief Print the ingredient formula for a given potion.
 *
 * This function checks if the potion exists in the known recipe list. If it is,
 * it prints the ingredients sorted by quantity, if quantities same, sort by name. 
 * If the potion is unknown or the name is invalid, a message is printed.
 *
 * @param potion_name Name of the potion.
 * @param recipes Pointer to the Recipes structure which includes all known formulas.
 * @return 1 if the formula is found and printed, 0 if invalid or unknown.
 */
int get_formulas(const char* potion_name, Recipes* recipes){
    if (!isValidNameForPotion(potion_name)){ // Controls the potion name is valid
        printf("INVALID\n");
        return 0 ;
    }
    
    int is_in_recipes=0;

    for(int i=0; i<recipes->size;i++){
        if(strcmp(potion_name,recipes->items[i].name)==0){ // If potion name is found in recipes
            is_in_recipes=1;
            Recipe *potion_ingredients = &recipes->items[i];

            if (potion_ingredients->size == 0) { // If the potion has no ingredients,  print it  and return 0
                printf("No formula for %s\n",potion_name);
                return 0 ;
            }

            Ingredient* tmp_item_array = malloc(potion_ingredients->size * sizeof(Ingredient)); // Allocate memory for the ingredients
            if (!tmp_item_array) {
                return 0;
            }

            for (int k=0;k<potion_ingredients->size;k++){ 
                tmp_item_array[k]=potion_ingredients->ingredients_of_recipe[k];
            }
            qsort(tmp_item_array,potion_ingredients->size,sizeof(Ingredient),compare_by_quantity_for_ingredient);// Sort the ingredients by quantity and name
            
            for(int j=0;j<potion_ingredients->size;j++){ // Print the ingredients
                if(j<potion_ingredients->size-1){
                    printf("%d %s, ", tmp_item_array[j].quantity, tmp_item_array[j].name);
                }
                else{
                    printf("%d %s\n",tmp_item_array[j].quantity,tmp_item_array[j].name);
                }
            }

            free(tmp_item_array);

        }

    }
    

    if(!is_in_recipes){ // If the potion is not found in the recipes, print a message and return 0
        printf("No formula for %s\n",potion_name);
        return 0 ;
    }
    return 1;
}