#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "hashmap.h"
#include "availability.h"

/**
    * @struct Ingredient
    * @brief Represents an ingredient with its quantity.
*/  
typedef struct{
    int quantity;
    char name[1024];
}Ingredient;

/**
    * @struct Recipe   
    * @brief Represents a recipe with name and ingredients.
*/
typedef struct {
    char name[1024];
    Ingredient *ingredients_of_recipe;
    int size;
    int capacity;
}Recipe;

/**
    * @struct Recipes
    * @brief A collection of recipes.
*/
typedef struct{
    Recipe* items;
    int size;
    int capacity;
}Recipes;

/**
    * @brief Parses and processes the "Geralt brews" command.
    *
    * This function takes a command string for a potion that Geralt brews
    * and updates the ingredient hashmap and potions accordingly.
    * It controls the input format strictly, checking for proper spacing, potion name,
    * and available ingredients.
    *
    * @param line The full command input string starting with "Geralt brews".
    * @param recipes The collection of recipes.
    * @param ingredients The hashmap of ingredients.
    * @param potions The hashmap of potions.
    *
    * @return 0 if successful, -1 if invalid command.
*/
int brew_parser(const char* line, Recipes recipes, HashMap *ingredients, HashMap *potions){
    // Split the line after "Geralt brews" 
    const char *brew_line = line + 13;
    char prefix[14]; 
    strncpy(prefix, line, 13); 
    prefix[13] = '\0';

    // Validate the input format and potion name
    if (!isValidNameForPotion(brew_line) || strcmp(prefix,"Geralt brews ")){
        printf("INVALID\n");
        return 0;
    }

    int isfound=0;
    int where=-1;
    // Search for a potion in recipes
    for (int i=0;i<recipes.size;i++){
        if (strcmp(recipes.items[i].name,brew_line)==0) {
            isfound=1;
            where=i;
    }
    }
    
    if (isfound){
        int is_brewable=1;
        // Check if all ingredients are available
        for (int i=0;i<recipes.items[where].size;i++){
            int in_ingredients;
            int quantity_present = get(ingredients,recipes.items[where].ingredients_of_recipe[i].name,&in_ingredients);

            if (!in_ingredients || quantity_present<recipes.items[where].ingredients_of_recipe[i].quantity){
                is_brewable=0;
            }
        }
        // If all ingredients are available, update the potions and ingredients
        if  (is_brewable){
            for (int i=0;i<recipes.items[where].size;i++){
                int in_ingredients;
                int quantity_present = get(ingredients,recipes.items[where].ingredients_of_recipe[i].name,&in_ingredients);
                int new_quantity=quantity_present - recipes.items[where].ingredients_of_recipe[i].quantity;

                if (new_quantity==0){
                remove_key(ingredients,recipes.items[where].ingredients_of_recipe[i].name);
                }
                else{
                put(ingredients,recipes.items[where].ingredients_of_recipe[i].name,new_quantity);
                }
            }
            // Add the potion to the potions
            int is_in_potions;
            int quantity_of_potion = get(potions,brew_line,&is_in_potions);
            // If the potion is already in the potions, increase its quantity
            if (is_in_potions){
                put(potions,brew_line,quantity_of_potion+1);
            }
            else{
                put(potions,brew_line,1);
            }
            printf("Alchemy item created: %s\n",brew_line);
        }
        // If not enough ingredients are available, print a message
        else{
            printf("Not enough ingredients\n");
        }
    }
    // If the potion is not found in recipes, print a message
    else{
        printf("No formula for %s\n",brew_line);
    }


    return 0;
}