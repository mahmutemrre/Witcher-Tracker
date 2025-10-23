#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "hashmap.h"
#include "availability.h"


/**
    * @brief Prints the quantity of a specific ingredient from the inventory.
    * 
    * Accepts input in the form of "Total ingredient "name" ?" or "Total ingredient "name?".
    * 
    * @param line Full command input.
    * @param ingredients HashMap of ingredient s
    * @return Prints quantity or 0 if not found, or "INVALID" on error.
 */
int spesific_ingredient(const char *line, HashMap *ingredients ){
    if (strncmp(line,"Total ingredient ",17)!=0){
        printf("INVALID\n");
        return 0;
    }
    // Check if the line starts with "Total ingredient "
    const char *rest = line + 17;
    int len = strlen(rest);
    char ingredient_name[1024];

    // Check if the line is valid
    if (len < 2) {
    printf("INVALID\n");
    return 0;
    }
    // Check for the end of the line
    const char *end = rest + len;
    if (len >= 2 && strcmp(end - 2, " ?") == 0) {
        end -= 2;
    } else if (len >= 1 && strcmp(end - 1, "?") == 0) {
        end -= 1;
    } else {
        printf("INVALID\n");
        return 0;
    }
    // 
    strncpy(ingredient_name, rest, end - rest);
    ingredient_name[end - rest] = '\0';
    // Check if the ingredient name is valid
    if (!isValidNameForIngredient(ingredient_name)) {
        printf("INVALID\n");
        return 0;
    }
    // Check if the ingredient is in the inventory
    int isfound;
    int quantity= get(ingredients,ingredient_name,&isfound);

    if (isfound){
        printf("%d\n",quantity);
    }
    else{
        printf("0\n");
    }
    return 0;
}
/**
    * @brief Prints the quantity of a specific potion from the inventory.
    * 
    * Accepts input in the form of "Total potion "name" ?" or "Total potion "name"?.
    * 
    * @param line Full command input.
    * @param inventory HashMap of potions
    * @return Prints quantity or 0 if not found, or "INVALID" on error.
*/
int spesific_potion(const char *line, HashMap *potions ){
    if (strncmp(line,"Total potion ",13)!=0){
        printf("INVALID\n");
        return 0;
    }
    // Check if the line starts with "Total potion "
    const char *rest = line + 13;
    int len = strlen(rest);
    char potion_name[1024];

    if (len < 2) {
    printf("INVALID\n");
    return 0;
    }
    // Check for the end of the line
    const char *end = rest + len;
    if (len >= 2 && strcmp(end - 2, " ?") == 0) {
        end -= 2;
    } else if (len >= 1 && strcmp(end - 1, "?") == 0) {
        end -= 1;
    } else {
        printf("INVALID\n");
        return 0;
    }
    strncpy(potion_name, rest, end - rest);
    potion_name[end - rest] = '\0';
    // Check if the potion name is valid
    if (!isValidNameForPotion(potion_name)) {
        printf("INVALID\n");
        return 0;
    }
    // Check if the potion is in the inventory
    int isfound;
    int quantity= get(potions,potion_name,&isfound);

    if (isfound){
        printf("%d\n",quantity);
    }
    else{
        printf("0\n");
    }
    return 0;
}
/**
    * @brief Prints the quantity of a specific trophy from the inventory.
    * 
    * Accepts input in the form of "Total trophy "name" ?" or "Total trophy "name"?.
    * 
    * @param line Full command input.
    * @param trophies HashMap of trophies
    * @return Prints quantity or 0 if not found, or "INVALID" on error.
*/
int spesific_trophy(const char *line, HashMap *trophies ){
    if (strncmp(line,"Total trophy ",13)!=0){
        printf("INVALID\n");
        return 0;
    }
    // Check if the line starts with "Total trophy "

    const char *rest = line + 13;
    int len = strlen(rest);
    char trophy_name[1024];

    if (len < 2) {
    printf("INVALID\n");
    return 0;
    }
    // Check for the end of the line
    const char *end = rest + len;
    if (len >= 2 && strcmp(end - 2, " ?") == 0) {
        end -= 2;
    } else if (len >= 1 && strcmp(end - 1, "?") == 0) {
        end -= 1;
    } else {
        printf("INVALID\n");
        return 0;
    }
    strncpy(trophy_name, rest, end - rest);
    trophy_name[end - rest] = '\0';
    // Check if the trophy name is valid
    if (!isValidNameForMonster(trophy_name)) {
        printf("INVALID\n");
        return 0;
    }

    // Check if the trophy is in the inventory
    int isfound;
    int quantity= get(trophies,trophy_name,&isfound);

    if (isfound){
        printf("%d\n",quantity);
    }
    else{
        printf("0\n");
    }
    return 0;
}
/**
    * @brief Prints all ingredients in the inventory.
    * 
    * Accepts input in the form of "Total ingredient?" or "Total ingredient ?".
    * 
    * @param line Full command input.
    * @param ingredients HashMap of ingredients
    * @return Always 0, prints "INVALID" if command is not suitable.
*/
int all_ingredients(const char *line, HashMap *ingredients ){
    // Check if the line starts with "Total ingredient "
    if (!(strcmp(line, "Total ingredient?") == 0 || strcmp(line, "Total ingredient ?") == 0)) {
        printf("INVALID\n");
        return 0;
    }
    print_all_pairs(ingredients);
    return 0;
}
/**
    * @brief Prints all potions in the inventory.
    * 
    * Accepts input in the form of "Total potion?" or "Total potion ?".
    * 
    * @param line Full command input.
    * @param inventory HashMap of potions
    * @return Always 0, prints "INVALID" if command is not suitable.
*/
int all_potions(const char *line, HashMap *inventory ){
    // Check if the line starts with "Total potion "
    if (!(strcmp(line, "Total potion?") == 0 || strcmp(line, "Total potion ?") == 0)) {
        printf("NVALID\n");
        return 0;
    }
    print_all_pairs(inventory);
    return 0;
}

/**
    * @brief Prints all trophies in the inventory.
    * 
    * Accepts input in the form of "Total trophy?" or "Total trophy ?".
    * 
    * @param line Full command input.
    * @param trophies HashMap of trophies
    * @return Always 0, prints "INVALID" if command is not suitable.
*/
int all_trophies(const char *line, HashMap *trophies ){
    // Check if the line starts with "Total trophy "
    if (!(strcmp(line, "Total trophy?") == 0 || strcmp(line, "Total trophy ?") == 0)) {
        printf("INVALID\n");
        return 0;
    }
    print_all_pairs(trophies);
    return 0;
}
