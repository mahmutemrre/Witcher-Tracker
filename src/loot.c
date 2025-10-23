#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "hashmap.h"
#include "availability.h"
/**
    * @brief Parses and processes the "Geralt loots" command.
    * 
    * This function takes a command string describing ingredients that Geralt loots
    * and updates the ingredient hashmap accordingly.
    * It validates the input format strictly, checking for proper spacing, comma usage,
    * numeric quantities, and valid ingredient names.
    * 
    * If the input is invalid (e.g., invalid commas, non-numeric quantities, trailing spaces),
    * it prints "INVALID" and returns 0.
    * 
    * @param line The full command input string starting with "Geralt loots".
    * @param ingredient_hashmap A pointer to the ingredient inventory hashmap to be updated.
    * 
    * @return 1 if the loot command is successfully parsed and processed, 0 otherwise.
 */
int loot_parser(const char *line, HashMap *ingredient_hashmap) {
    if (strncmp(line, "Geralt loots", 12) != 0 || !isspace(line[12])) {
        // If the line does not start with "Geralt loots" or is not followed by a space
        printf("INVALID\n");
        return 0;
    }
    
    const char *ingredients_string = line + 13;
    
    // Remove leading spaces
    while (isspace(*ingredients_string)) ingredients_string++;
    
    // Remove trailing spaces
    if (*ingredients_string == '\0') {
        printf("INVALID\n");
        return 0;
    }
    
    // Take the length of the string
    size_t len = strlen(ingredients_string);
    
    // Check for invalid commas
    if (ingredients_string[0] == ',' || ingredients_string[len - 1] == ',' || strstr(ingredients_string, ",,") != NULL) {
        printf("INVALID\n");
        return 0;
    }

    // Check for empty string
    char *copy = malloc(strlen(ingredients_string) + 1);
    strcpy(copy, ingredients_string);

    // Temporary structure to hold ingredient names and quantities
    typedef struct {
        int quantity;
        char name[64];
    } TempIngredient;

    TempIngredient temp_list[100];
    int temp_count = 0;

    // Tokenize the input string by commas
    char *token = strtok(copy, ",");
    while (token) {
        while (isspace(*token)) token++;
        char *end = token + strlen(token) - 1;
        while (end > token && isspace(*end)) {
            *end = '\0';
            end--;
        }
        // Check that a number is not directly followed by a letter 
        if (isdigit(token[0])) {
            for (int i = 1; token[i]; i++) {
                if (isalpha(token[i]) && isdigit(token[i - 1])) {
                    printf("INVALID\n");
                    free(copy);
                    return 0;
                }
            }
        }

        int quantity;
        char name[64], extra[64];
        // Parse the token to extract quantity and name
        if (!isValidQuantityToken(token)){
            // Check if the token is valid
            printf("INVALID\n");
            free(copy);
            return 0;
        }
        int parsed = sscanf(token, "%d %63s %63s", &quantity, name, extra);
        if (parsed != 2 || quantity <= 0 || !isValidNameForIngredient(name)) {
            // Check if the token is valid
            printf("INVALID\n");
            free(copy);
            return 0;
        }
        
        strcpy(temp_list[temp_count].name, name);
        temp_list[temp_count].quantity = quantity;
        temp_count++;

        token = strtok(NULL, ",");
    }

    // If tokens are valid , update the hashmap
    for (int i = 0; i < temp_count; i++) {
        int found;
        int current = get(ingredient_hashmap, temp_list[i].name, &found);
        put(ingredient_hashmap, temp_list[i].name,
            found ? current + temp_list[i].quantity : temp_list[i].quantity);
    }

    printf("Alchemy ingredients obtained\n");
    free(copy);
    return 1;
}

