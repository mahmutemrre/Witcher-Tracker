#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "hashmap.h"
#include "availability.h"

/**
 * @struct Trophy
 * @brief Holds a trophy Geralt can collect.
 */
typedef struct {
    int quantity;        /**< Number of trophies. */
    char name[1024];     /**< Name of trophy */
} Trophy;

/**
 * @struct TrophyList
 * @brief A dynamic array to store trophies.
 */
typedef struct {
    Trophy* items;       /**< Pointer to  array of trophies. */
    int size;            /**< Current number of trophies */
    int capacity;        /**< Allocated capacity of list. */
} TrophyList;

/**
 * @struct Ingredient
 * @brief Holds a single ingredient with quantity.
 */
typedef struct {
    int quantity;        /**< quantity of ingredient. */
    char name[1024];     /**< name of ingredient. */
} Ingredient;

/**
 * @struct IngredientList
 * @brief A dynamic array to store ingredients.
 */
typedef struct {
    Ingredient* items;   /**< Pointer to array of ingredients. */
    int size;            /**< size of ingredients in the list. */
    int capacity;        /**<capacity of the list. */
} IngredientList;

/**
 * @brief Parses trade command.
 *
 * This function handles the command in form:  
 * "Geralt trades <trophy list> trophy for <ingredient list>"
 * It validates format and  checks for enough trophies in inventory
 * for both the trophies and ingredients hashmaps.
 *
 * @param line The input holds the trade command.
 * @param trophies A pointer to hashmap storing current trophies and their quantities.
 * @param ing_hashmap A pointer to hashmap where ingredient quantities are stored and updated.
 * @return 1 if the trade is successful, 0 otherwise (including all INVALID cases).
 */
int trade_parser(const char* line, HashMap *trophies, HashMap *ing_hashmap){
    int return_val=1;

    const char *trade_line = line + 13;
    int line_len = strlen(trade_line);
    if (trade_line[0] == ',' || trade_line[line_len - 1] == ',' || strstr(trade_line, ",,") != NULL) { // ıf there are multiple commas return invalid.
        printf("INVALID\n");
        return 0;
    }
    if (*trade_line == '\0'){ // if there is no input, return invalid.
        printf("INVALID\n");
        return 0;
    } 

    char *copy = malloc(strlen(trade_line) + 1); // Allocate memory 
    strcpy(copy, trade_line);

    char *right_side = strstr(copy, " trophy for "); // Find the right side of the string.
    if (right_side == NULL) { // If not found, return invalid.
        free(copy);
        printf("INVALID\n");
        return 0;
    }
    right_side += 12;  // Move pointer to the right side of the string.
    int len = right_side - 12 - copy;
    char *left_side_original = malloc(len + 1);
    strncpy(left_side_original, copy, len);
    left_side_original[len] = '\0';

    char *left_side = left_side_original;
    while (isspace(*left_side)) left_side++; // Trim spaces.

    if (*left_side == '\0' || *left_side == ',') { // If left side is empty or starts with comma, return invalid.
        printf("INVALID\n");
        free(copy);
        free(left_side_original);
        return 0;
    }

    char *end = left_side + strlen(left_side) - 1; 
    while (end > left_side && isspace(*end)) { // Trim spaces.
        *end = '\0';
        end--;
    }

    if (*end == ',') { // If left side ends with comma, return invalid.
        printf("INVALID\n");
        free(copy);
        free(left_side_original);
        return 0;
    }
    
    char *each_trophy=strtok(left_side,","); // Parse the trophies.
    if (each_trophy==NULL) return_val=0;

    TrophyList *tmp_trophies=malloc(sizeof(TrophyList));
    tmp_trophies->items = malloc(24 * sizeof(Trophy));
    (*tmp_trophies).capacity=24;       
    (*tmp_trophies).size=0;

    while (each_trophy!=NULL && return_val!=0){ // While there are trophies.
        int quantity;
        char name[1024];
        char extra[1024];

        while (isspace(*each_trophy)) each_trophy++; // Trim spaces.
        char *end = each_trophy + strlen(each_trophy) - 1;  
        while (end > each_trophy && isspace(*end)) { // Trim spaces.
            *end = '\0';
            end--;
        }
        if (*each_trophy == '\0') { // If there is empty trophy, retturn invalid.
            printf("INVALID\n");
            return 0;
        }

        if (!isValidQuantityToken(each_trophy)) { // Check if int str pair is valid. 
            printf("INVALID\n");
            return 0;
        }

        int tester=sscanf(each_trophy,"%d %s %s",&quantity,name,extra); 

        if(tester!=2 || quantity<=0){ // İf more than three tokens or quantity is not positive, return invalid.
            return_val=0;
        }
        
        if (!isValidNameForMonster(name)){ // Check if name is valid.
            return_val=0;   
        }

        if (return_val==0){
            break;
        }

        else{
            Trophy trophy;
            strcpy(trophy.name, name);
            trophy.quantity=quantity;
            tmp_trophies->items[tmp_trophies->size] = trophy; // Add trophy to list.
            tmp_trophies->size++;
            if (tmp_trophies->size >= tmp_trophies->capacity){
                tmp_trophies->capacity *= 2;
                tmp_trophies->items = realloc(tmp_trophies->items, sizeof(Trophy) * tmp_trophies->capacity); 
                }
        }
        each_trophy=strtok(NULL,",");
    }


    while (isspace(right_side[0])){ right_side++;}; // Trim spaces.
    if (right_side[0]==','){ // If right side starts with comma, return invalid.
        printf("INVALID\n");
        return 0;
    }
    char *each_ingredient=strtok(right_side,","); // Parse the ingredients.
    if (each_ingredient==NULL) return_val=0;

    IngredientList *tmp_ingredients=malloc(sizeof(IngredientList)); // Allocate memory for ingredientts.
    tmp_ingredients->items =malloc(24 * sizeof(Ingredient));
    (*tmp_ingredients).capacity=24;
    (*tmp_ingredients).size=0;

    while (each_ingredient!=NULL && return_val!=0){ // While there are ingredients.
        int quantity;
        char name[1024];
        char extra[1024];

        while (isspace(*each_ingredient)) each_ingredient++; // Trim spaces.
        char *end = each_ingredient + strlen(each_ingredient) - 1; // Trim spaces.
        while (end > each_ingredient && isspace(*end)) { // Trim spaces.
            *end = '\0';
            end--;
        }
        if (*each_ingredient == '\0') { // If there is empty ingredient, return invalid
            printf("INVALID\n");
            return 0;
        }

        if (!isValidQuantityToken(each_ingredient)) { // Check if int str pair is valid
            printf("INVALID\n");
            return 0;
        }

        int tester=sscanf(each_ingredient,"%d %s %s",&quantity,name,extra); // Parse the quantity and name.

        if(tester!=2 || quantity<=0){ // If more than three tokens or quantity is not positive, return invalid.
            return_val=0;
        }
        for (int i = 0; name[i] != '\0'; i++) {
            if (!isalpha(name[i]))
                return_val=0;   
        }

        if (return_val==0){
            break;
        }

        else{
            Ingredient ingredient; 
            strcpy(ingredient.name, name);
            ingredient.quantity=quantity;
            tmp_ingredients->items[tmp_ingredients->size] = ingredient; // Add ingredient to list.
            tmp_ingredients->size++;
            if (tmp_ingredients->size >= tmp_ingredients->capacity){
                tmp_ingredients->capacity *= 2;
                tmp_ingredients->items = realloc(tmp_ingredients->items, sizeof(Ingredient) * tmp_ingredients->capacity); 
                }
        }
        each_ingredient=strtok(NULL,",");
    }

    if (return_val==0) { // If there is invalid token, return invalid.
        printf("INVALID\n");
        free(copy);
        free(left_side_original);
        free(tmp_trophies->items);
        free(tmp_trophies);
        free(tmp_ingredients->items);
        free(tmp_ingredients);
        return return_val;

    }
    
    else{
        for (int i = 0; i < tmp_trophies->size; i++) { // Check if trophy name is in trophies.
            const char *name_for_hashmap = tmp_trophies->items[i].name;
            int isfound;
            int current_quantity = get(trophies, name_for_hashmap, &isfound);

            if (!isfound || current_quantity < tmp_trophies->items[i].quantity) {
                printf("Not enough trophies\n"); // If not found or not enough trophies, return invalid.
                free(copy);
                free(left_side_original);
                free(tmp_trophies->items);
                free(tmp_trophies);
                free(tmp_ingredients->items);
                free(tmp_ingredients);
                return 0;
            }
        }

        for (int i = 0; i < tmp_trophies->size; i++) { // For each trophy name in trophies.
            const char *name_for_hashmap = tmp_trophies->items[i].name;
            int isfound;
            int current_quantity = get(trophies, name_for_hashmap, &isfound);
            int new_quantity = current_quantity - tmp_trophies->items[i].quantity;

            if (new_quantity == 0) { // If quantity is 0, remove the trophy from the hashmap.
                remove_key(trophies, name_for_hashmap);
            } else { // Else, update the quantity.
                put(trophies, name_for_hashmap, new_quantity);
            }
        }

        for (int i=0; i<tmp_ingredients->size;i++){
            // printf("%d %s\n",tmp_ingredients->items[i].quantity,tmp_ingredients->items[i].name); // Line for debugging.
            const char *name_for_hashmap = tmp_ingredients->items[i].name; 
            int isfound;
            int current_quantity = get(ing_hashmap, name_for_hashmap, &isfound);
            int new_quantity = (isfound ? current_quantity : 0) + tmp_ingredients->items[i].quantity;
            put(ing_hashmap, name_for_hashmap, new_quantity); // Update the quantity of the ingredient in the hashmap.


        }
        printf("Trade successful\n");
        free(copy);
        free(left_side_original);
        free(tmp_trophies->items);
        free(tmp_trophies);
        free(tmp_ingredients->items);
        free(tmp_ingredients);
    
        return 1; 
    }
}