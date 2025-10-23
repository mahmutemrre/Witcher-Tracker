/**
 * @file main.c
 * @brief The Witcher Tracker system. Parses lines and executes commands.
 *
 * This file defines dynamic data structures for recipes, bestiaries, and inventories
 * reads lines of input from the user and directs them to the correct functions,
 * executes commands such as potion learning, brewing, looting, and monster encounters.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "hashmap.h"
#include <ctype.h>


/**
    * @struct Item
    * @brief Identifies an alchemical item - a sign or potion..
 */
typedef struct {
    int type; // 0->Sign 1->Potion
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
    * @brief A collection of known monsters and the potions and signs that are effective against them
 */
typedef struct {
    ItemList *effective_items;
    int size;
    int capacity;
} Bestiary;

/**
    * @struct Ingredient
    * @brief Represents an ingredient with its quantity.
 */
typedef struct {
    int quantity;
    char name[1024];
} Ingredient;
/**
    * @struct Recipe   
    * @brief Represents a recipe with name and ingredients.
 */
typedef struct {
    char name[1024];
    Ingredient *ingredients_of_recipe;
    int size;
    int capacity;
} Recipe;
/**
    * @struct Recipes
    * @brief A collection of recipes.
*/       
typedef struct {
    Recipe* items;
    int size;
    int capacity;
} Recipes;

// Parser function prototypes    
int loot_parser(const char *line, HashMap *ing_hashmap);   
int learn(const char *line, Recipes *recipes, Bestiary *bestiary); 
int brew_parser(const char* line, Recipes recipes, HashMap *ingredients, HashMap *inventory);
int encounter_parser(const char* line, Bestiary* bestiary, HashMap *inventory, HashMap *trophies);
int trade_parser(const char* line, HashMap *trophies, HashMap *ing_hashmap);
int spesific_ingredient(const char *line, HashMap *ingredients);
int spesific_potion(const char *line, HashMap *inventory);
int spesific_trophy(const char *line, HashMap *trophies);
int all_ingredients(const char *line, HashMap *ingredients);
int all_potions(const char *line, HashMap *inventory);
int all_trophies(const char *line, HashMap *trophies);
int get_efectiveness(const char* monster_name, Bestiary* bestiary);
int get_formulas(const char* potion_name, Recipes* recipes);
void normalize_potion_formula_query(char* original);
void normalize_total_potion_query(char* original);
void normalize_brew_command(char* original);
void normalize_learn_command(char* original);
void normalize_spaces_inplace(const char* src, char* dest);
void general_space_remover(char* line);
/**
    * @brief Removes leading and trailing spaces and normalizes multiple spaces to a single space for getformula function. .
*/  
int starts_with_what_is_in(const char* line) {
    char temp[256];
    normalize_spaces_inplace(line, temp); 
    return strncmp(temp, "What is in", 10) == 0;
}
/**
    * @brief Removes leading and trailing spaces and normalizes multiple spaces to a single space for brew function. .
*/
int starts_with_geralt_brews(const char* line) {
    char temp[256];
    normalize_spaces_inplace(line, temp); 
    return strncmp(temp, "Geralt brews", 12) == 0;
}
/**
    * @brief Removes leading and trailing spaces and normalizes multiple spaces to a single space for learn function. 
*/
int starts_with_geralt_learns(const char* line) {
    char temp[256];
    normalize_spaces_inplace(line, temp);
    return strncmp(temp, "Geralt learns", 13) == 0;
}
/**
    * @brief Removes leading and trailing spaces and normalizes multiple spaces to a single space for total potion function. 
*/
int starts_with_total_potion(const char* line) {
    char temp[256];
    normalize_spaces_inplace(line, temp);
    return strncmp(temp, "Total potion", 12) == 0;
}

/**
    * @brief Executes the command according to the input line.
    *
    * This function parses the lines and directs it to the suitable parser function.
    * It handles commands for looting, learning, brewing, encountering, trading,
    * number of ingredients, potions, and trophies.
    *
    * @param line The input line to be executed.
    * @param recipes The collection of recipes.
    * @param bestiary The collection of monsters and their effective items.
    * @param ingredients The hashmap of ingredients.
    * @param potions The hashmap of potions.
    * @param trophies The hashmap of trophies.
    * @return 0 if successful, -1 if invalid command.
*/  
int execute_line(char *line, Recipes *recipes, Bestiary *bestiary, HashMap *ingredients, HashMap *potions, HashMap *trophies){
    if (strncmp(line, "Geralt loots", 12) == 0){
        // If the line starts with "Geralt loots" direct to loot_parser
        return loot_parser(line, ingredients);  

    }
        

    else if (strncmp(line, "Geralt learns", 13) == 0){
        // If the line starts with "Geralt learns" direct to learn_parser
        return learn(line, recipes, bestiary);

    }
        

    else if (strncmp(line, "Geralt brews", 12) == 0){
        // If the line starts with "Geralt brews" direct to brew_parser
        return brew_parser(line, *recipes, ingredients, potions); 
    }
    
        
    else if (strncmp(line, "Geralt encounters", 17) == 0){
        // If the line starts with "Geralt encounters" direct to encounter_parser
        return encounter_parser(line, bestiary, potions, trophies);

    }
        

    else if (strncmp(line, "Geralt trades", 13) == 0){
        // If the line starts with "Geralt trades" direct to trade_parser
        return trade_parser(line, trophies, ingredients);
    }
        
    else if (strncmp(line, "Total ingredient", 16) == 0) {
        // If the line starts with "Total ingredient" direct to all_ingredients
        if ((line[16] == '?' && line[17] == '\0') || (line[16] == ' ' && line[17] == '?' && line[18] == '\0')) { 
            // If the line is "Total ingredient?"
            // or "Total ingredient ?"
            return all_ingredients(line, ingredients);
        }

        // If the line is "Total ingredient "name" ?
        char *question_mark = strchr(line + 16, '?');
        if (question_mark == NULL || *(question_mark + 1) != '\0') return -1;
        return spesific_ingredient(line, ingredients);
    }


    else if (strncmp(line, "Total potion", 12) == 0) {
        // If the line starts with "Total potion" direct to all_potions
        if ((line[12] == '?' && line[13] == '\0') ||
            (line[12] == ' ' && line[13] == '?' && line[14] == '\0')) {
                // If the line is "Total potion?"
                // or "Total potion ?"
            return all_potions(line, potions);
        }
        // If the line is "Total potion "name" ?
        char *question_mark = strchr(line + 12, '?');
        if (question_mark == NULL || *(question_mark + 1) != '\0') return -1;
        return spesific_potion(line, potions);
    }
    

    else if (strncmp(line, "Total trophy", 12) == 0) {
        // If the line starts with "Total trophy" direct to all_trophies
        if ((line[12] == '?' && line[13] == '\0') ||
            (line[12] == ' ' && line[13] == '?' && line[14] == '\0')) {
            // If the line is "Total trophy?"
            // or "Total trophy ?"
            return all_trophies(line, trophies);
        }
        // If the line is "Total trophy "name" ?
        char *question_mark = strchr(line + 12, '?');
        if (question_mark == NULL || *(question_mark + 1) != '\0') return -1;
        return spesific_trophy(line, trophies);
    }
    

    else if (strncmp(line, "What is in", 10) == 0) {
        // If the line starts with "What is in" direct to get_formulas
        if ((line[10] != ' ' && line[10] != '\0')) return -1; // If the line is "What is in" or "What is in ?" return -1
        // Question mark check
        char *question_mark = strchr(line, '?');
        if (!question_mark) return -1;

        // After the question mark, only whitespace should be present
        for (char *p = question_mark + 1; *p != '\0'; ++p) {
            if (!isspace(*p)) return -1;
        }
        // Determine the place_in_line for potion name
        // If there is a space after "What is in", place_in_line is 11, otherwise 10
        int place_in_line = (line[10] == ' ') ? 11 : 10;
    
        // Spaces before the question mark should be removed 
        char* end = question_mark - 1;
        while (end > line + place_in_line && isspace(*end)) {
            end--;
        }
    
        // Copy the potion name from line + place_in_line to end
        size_t len = end - (line + place_in_line) + 1;
        char potion_name[1024];
        strncpy(potion_name, line + place_in_line, len);
        potion_name[len] = '\0';
    
        return get_formulas(potion_name, recipes);
    }
    
    

    else if (strncmp(line, "What is effective against", 25) == 0) {
        // If the line starts with "What is effective against" direct to get_efectiveness
        if ((line[25] != ' ' && line[25] != '\0')) return -1;
        // Question mark check
        char *question_mark = strchr(line, '?');
        if (!question_mark) return -1;

       
        // After the question mark, only whitespace should be present
        for (char *p = question_mark + 1; *p != '\0'; ++p) {
            if (!isspace(*p)) return -1;
        }
        // Determine the place_in_line for monster name
        // If there is a space after "What is effective against", place_in_line is 26, otherwise 25
        int place_in_line = (line[25] == ' ') ? 26 : 25;
    
        // Spaces before the question mark should be removed
        char* end = question_mark - 1;
        while (end > line + place_in_line && isspace(*end)) {
            end--;
        }
    
        // Copy the monster name from line + place_in_line to end
        size_t len = end - (line + place_in_line) + 1;
        char monster_name[1024];
        strncpy(monster_name, line + place_in_line, len);
        monster_name[len] = '\0';
    
        return get_efectiveness(monster_name, bestiary);
    }
    

    else
        return -1; // INVALID
}
/**
    * @brief Main function of the program.
    *
    * This function initializes the data structures, reads input lines,
    * normalizes them, and executes the commands.
    *
    * @return 0 if it is successfull.
*/
int main() {    
    char line[1025];
    // Dynamic data structures
    Recipes recipes;
    recipes.size = 0;
    recipes.capacity = 10;
    recipes.items = malloc(sizeof(Recipe) * recipes.capacity);

    Bestiary bestiary;
    bestiary.size = 0;
    bestiary.capacity = 10;
    bestiary.effective_items = malloc(sizeof(ItemList) * bestiary.capacity);

    HashMap *ingredients = create_map();  // HashMap for ingredients
    HashMap *potions = create_map();       // HashMap for potions
    HashMap *trophies = create_map();     // HashMap for trophies
    

    // Start the main loop
    while (1) {
        // Print the ">>" for grading
        printf(">> "); 
        fflush(stdout);  
        // Read a line from stdin
        if (fgets(line, sizeof(line), stdin) == NULL) {
            break; 
        }
    
        
        // Normalize the line by removing leading and trailing spaces
        int len = strlen(line);
        while (len > 0 && (line[len - 1] == ' ' || line[len - 1] == '\t' || line[len - 1] == '\r' || line[len - 1] == '\n')) {
            line[--len] = '\0';
        }
        // Check for empty line
        if (strcmp(line, "Exit") == 0)
        break;
        char original_line[1025];
        strcpy(original_line, line);   // Copy the original line for later use
        if (starts_with_geralt_learns(line)) {
            // Normalize the line for "Geralt learns" command
            normalize_learn_command(line);
        } else if (starts_with_geralt_brews(line)) {
            // Normalize the line for "Geralt brews" command
            normalize_brew_command(line);
        } else if (starts_with_total_potion(line)) {
            // Normalize the line for "Total potion" command
            normalize_total_potion_query(line);
        } else if (starts_with_what_is_in(line)) {
            // Normalize the line for "What is in" command
            normalize_potion_formula_query(line);
            
        } else {
            // Normalize the line for other commands
            general_space_remover(line);
        }
        // Return Invalid if there is a character after the question mark
        int invalid = 0;
        char* q = strchr(original_line, '?');
        if (q) {
            for (char* p = q + 1; *p; ++p) {
                if (!isspace(*p)) {
                    printf("INVALID\n");
                    invalid = 1;
                    break;
                }
            }
        }
        // If there is a character after the question mark, return INVALID and continue to the next line
        if (invalid) continue; 
        // Execute the command
        // If the line is "Exit", break the loop
        int result = execute_line(line, &recipes, &bestiary, ingredients, potions, trophies);
        if (result == -1)
            printf("INVALID\n");
        
        
    }

    // Free allocated memory
    for (int i = 0; i < recipes.size; i++) {
        free(recipes.items[i].ingredients_of_recipe);
    }
    free(recipes.items);
    // Free the items in the bestiary
    for (int i = 0; i < bestiary.size; i++) {
        for (int j = 0; j < bestiary.effective_items[i].size; j++) {
            free(bestiary.effective_items[i].items[j].name);
        }
        free(bestiary.effective_items[i].items);
    }
    // Free the effective items in the bestiary
    free(bestiary.effective_items);
    // Free the HashMaps
    free_map(ingredients);
    free_map(potions);
    free_map(trophies);

    return 0;
}
