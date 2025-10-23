#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>


/**
 * @brief Returns the validity of a potion name based on formatting rules.
 *
 * This function checks if the given name is a valid potion name.
 * A valid potion name must:
 * 1. Nonempty.
 * 2. Not start or end with a space.
 * 3. Contains only alphabetic characters
 * 4. CAnnot contain consecutive spaces.
 *
 * @param name The potion name string to validate.
 * @return true if the name is valid.
 */
bool isValidNameForPotion(const char *name) {
    int len = strlen(name);
    if (len == 0) return false; // It cannot be empty string. 

    if (name[0] == ' ' || name[len - 1] == ' ') // HEading and trailing spaces should be trimmed.
        return false; 

    bool lastWasSpace = false;

    for (int i = 0; name[i] != '\0'; i++) {
        if (isalpha(name[i])) { // Should be alphabetic
            lastWasSpace = false;
        } else if (name[i] == ' ') { // Can be only one space between words
            if (lastWasSpace) {
                return false; 
            }
            lastWasSpace = true;
        } else {
            return false; 
        }
    }
    return true;
}

/**
 * @brief Returns the validity of a monster name based on formatting rules.
 *
 * This function checks if given name is a valid monster name.
 * A valid ingredient name must:
 * 1. Nonempty and one word.
 * 2. Contains only alphabetic characters
 *
 * @param name The monster name string to validate.
 * @return true if the name is valid.
 */
bool isValidNameForMonster(const char *name) {
    int len = strlen(name); 
    if (len == 0) return false;// cannot be empty 

    for (int i = 0; i < len; i++) {
        if (!isalpha(name[i])) { // should be alphabetic.
            return false;
        }
    }

    return true;
}

/**
 * @brief Returns the validity of a Ingredient name based on formatting rules.
 *
 * This function checks if the given name is a valid ingredient name.
 * A valid ingredient name must:
 * 1. Nonempty and one word.
 * 2. Contains only alphabetic characters
 *
 * @param name The ingredient name string to validate.
 * @return true if the name is valid.
 */
bool isValidNameForIngredient(const char *name) {
    int len = strlen(name);
    if (len == 0) return false;

    for (int i = 0; i < len; i++) {
        if (!isalpha(name[i])) {
            return false;
        }
    }

    return true;
}

/**
 * @brief Returns the validity of a sign name based on formatting rules.
 *
 * This function checks if the given name is a valid sign name.
 * A valid ingredient name must:
 * 1. Nonempty and one word.
 * 2. Contains only alphabetic characters
 *
 * @param name The sign name string to validate.
 * @return true if the name is valid.
 */
bool isValidNameForSign(const char *name) {
    int len = strlen(name);
    if (len == 0) return false;

    for (int i = 0; i < len; i++) {
        if (!isalpha(name[i])) {
            return false;
        }
    }

    return true;
}
/**
 * @brief Returns the validity of a Quantity token based on formatting rules.
 *
 * This function checks if the given number string pair is valid.
 * A valid token name must be in the format <int quantity> <string name>
 * @param token The token string to validate.
 * @return true if the token is valid.
 */
bool isValidQuantityToken(const char* token) {
    if (token == NULL) return false;

    while (isspace(*token)) {
        token++; //trim the spaces
    }
    char temp[256];
    strncpy(temp, token, sizeof(temp) - 1);
    temp[sizeof(temp) - 1] = '\0'; //put the null pointer.

    int len = strlen(temp);
    while (len > 0 && isspace(temp[len - 1])) { //trim the trailing spaces
        temp[len - 1] = '\0';
        len--;
    }
    if (temp[0] == '0' && strlen(temp) > 1) return false; // should not start with 0
    if (temp[0] == '\0' || !isdigit(temp[0])) {
        return false;  // should be a digit
    }
    for (int i = 1; temp[i]; i++) {
        if (isalpha(temp[i]) && isdigit(temp[i - 1])) { //should be alphabetic
            return false;
        }
    }
    return true;
}