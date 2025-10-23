#include <stdio.h>
#include <string.h>

// Returns if char c is a space.
int is_space(char c) { 
    return c == ' ' || c == '\t' || c == '\n' || c == '\r' || c == '\f' || c == '\v';
}

char* find_word(const char* str, const char* word) {
    int len = strlen(word);
    while (*str) { // It travels every char in given string str
        if (strncmp(str, word, len) == 0 && (is_space(str[len]) || str[len] == '\0')) { // if matches
            return (char*)str; // Return its location
        }
        str++;
    }
    return NULL;
}


/**
 * @brief Removes spaces in a string.
 *
 * Takes the content from `input` to `output` 
 * Space characters into a single space. Leading and trailing spaces 
 * are removed.
 *
 * @param input  The input const string to normalize.
 * @param output The destination string for the no-multiple-spaces string.
 */
void normalize_spaces_inplace(const char* input, char* output) {
    int space_active = 1; // Assume starting with a space

    while (*input) {
        if (is_space(*input)) {
            if (!space_active) {
                *output++ = ' '; // Write a one space
                space_active = 1;
            }
        } else {
            *output++ = *input; // Write same character
            space_active = 0;
        }
        input++;
    }

    // Remove tail spaces if any
    if (output > input && is_space(*(output - 1))) {
        output--;
    }

    *output = '\0'; // Put a null-terminate the output string
}

/**
 * @brief It is a function to remove spaces in a line.
 *
 * This function makes normalize_spaces_inplace usable from main to clean
 * extra spaces in  given line. It is designed to be accessible 
 * and usable from anywhere mor easily. It removes leading, trailing, and inside 
 * spaces and writes the result back to the original line.
 *
 * @param line The input string to be normalized. The result is written back.
 */
void general_space_remover(char* line) { 
    char temp[2048];
    normalize_spaces_inplace(line, temp);
    int len = strlen(temp);
    while (len > 0 && is_space(temp[len - 1])) {
        temp[--len] = '\0';
    }
    strcpy(line, temp);
}

/**
 * @brief Removes unnecessary spaces in a "Geralt learns" command.
 *
 * This function makes the input line clean and consistent to give it to learn_parser. It removes 
 * extra spaces in the starting ("Geralt learns"), protects the potion name same 
 * as written (without altering its spacing), and removes the rest of the command 
 * after the word "potion". If the word "potion" cannot be found, the rest 
 * after "learns" is normalized entirely.
 *
 * @param original The input string to be normalized. The result is written back.
 */
void normalize_learn_command(char* original) {
    char* str = original;  // Original str is copied for safety
    char cleaned[2048];
    int lasposition = 0;

    while (is_space(*str)) str++; // Skip leading spaces

    
    char* learns_ptr = strstr(original, "learns"); // Finds "learns" in original input 
    if (!learns_ptr) {
        return;
    }

    // Compute the length of part before learns
    size_t length_before_learns = learns_ptr + strlen("learns") - original;
    char before_learns[128];
    strncpy(before_learns, original, length_before_learns);
    before_learns[length_before_learns] = '\0';

    // Remove spaces in first part. (Geralt learns)
    char cleaned_before[128];
    normalize_spaces_inplace(before_learns, cleaned_before);
    lasposition += sprintf(cleaned + lasposition, "%s ", cleaned_before);

    // Find potion name start
    char* potion_name_start = learns_ptr + strlen("learns");
    while (is_space(*potion_name_start)) potion_name_start++;

    char* potion_ptr = find_word(potion_name_start, "potion");
    if (!potion_ptr) {
        char cleanedrest[1024];
        normalize_spaces_inplace(potion_name_start, cleanedrest);
        strcat(cleaned + lasposition, cleanedrest);
        strcpy(original, cleaned);
        return;
    }
    // DONT TOUCH POTION NAME
    while (potion_name_start < potion_ptr) {
        cleaned[lasposition++] = *potion_name_start++;
    }

    while (lasposition > 0 && is_space(cleaned[lasposition - 1])) lasposition--; // Delete trailing spaces from potion_name
    cleaned[lasposition++] = ' ';
    char cleaned_after_potion[1024];
    normalize_spaces_inplace(potion_ptr, cleaned_after_potion);    // Normalize potion and after
    strcpy(&cleaned[lasposition], cleaned_after_potion);

    int len = strlen(cleaned);
    while (len > 0 && is_space(cleaned[len - 1])) { // Remove trailing space at the end.
        cleaned[--len] = '\0';
    }
    strcpy(original, cleaned);
}

/**
 * @brief Removes unnecessary spaces in a "Geralt brews" command.
 *
 * This function makes the input line clean and consistent to give it to brew_parser. It removes 
 * extra spaces in the starting ("Geralt brews"), protects the potion name same 
 * as written (without altering its spacing), and removes the rest of the command 
 * after the word "potion". If the word "potion" cannot be found, the rest 
 * after "brews" is normalized entirely.
 * 
 * THIS FUNCTION DOES NOT CONSISTS OF COMMENTS BECAUSE IT IS NEARLY SAME AS "normalize_learns_command".
 *
 * @param original The input string to be normalized. The result is written back.
 */
void normalize_brew_command(char* original) {
    char* str = original;
    char cleaned[2048];
    int last_position = 0;
    while (is_space(*str)) str++;
    char* brews_ptr = strstr(original, "brews");
    if (!brews_ptr) return;

    size_t length_of_before = brews_ptr + strlen("brews") - original;
    char before[128];
    strncpy(before, original, length_of_before);
    before[length_of_before] = '\0';

    char cleaned_before[128];
    normalize_spaces_inplace(before, cleaned_before);
    last_position += sprintf(cleaned + last_position, "%s ", cleaned_before);

    char* potion_name_start = brews_ptr + strlen("brews");
    while (is_space(*potion_name_start)) potion_name_start++;

    while (*potion_name_start) {
        cleaned[last_position++] = *potion_name_start++;
    }
    while (last_position > 0 && is_space(cleaned[last_position - 1])) last_position--;
    cleaned[last_position] = '\0';

    strcpy(original, cleaned);
}

/**
 * @brief Removes spaces in a "Total potion "name"?" query.
 *
 * This function make  all the of querie formats same: 
 * "Total potion <potion_name> ?"
 * 1. Removes spaces before and after the keyword .
 *2.  Protects the potion name form.
 * 3. Remove multiple spaces before question mark and make it 1 space only.
 *
 * The standardized  query is written back to the original input string.
 *
 * @param original The query string to normalize.
 */
void normalize_total_potion_query(char* original) {
    char* str = original; //copy the originaş
    char cleaned[2048];
    int last_position = 0;
    while (is_space(*str)) str++; // Skip leading space.
    char* potion_ptr = strstr(str, "potion"); // Look for potion keyword.
    if (!potion_ptr) return; // If it doesn't exist, return.

    size_t length_of_before = potion_ptr + strlen("potion") - str; // Calculate the length of string before potion keyword
    char before[128];
    strncpy(before, str, length_of_before);
    before[length_of_before] = '\0';

    char cleaned_before[128];
    normalize_spaces_inplace(before, cleaned_before); // Clean the spaces before keyword.
    last_position += sprintf(cleaned + last_position, "%s ", cleaned_before);

    char* potion_name_start = potion_ptr + strlen("potion"); //  Take potion name starting adress.
    while (is_space(*potion_name_start)) potion_name_start++; // Skip leading spaces.

    char* question_ptr = strrchr(potion_name_start, '?');
    if (!question_ptr) return;


    // Copy potion name samely, up to question mark
    while (potion_name_start < question_ptr) {
        cleaned[last_position] = *potion_name_start;
        last_position++;
        potion_name_start++;
    }
    //Be sure there is one space before question mark.
    if (last_position > 0 && !is_space(cleaned[last_position - 1])) {
        cleaned[last_position++] = ' ';
    } else {
        while (last_position > 0 && is_space(cleaned[last_position - 1])) last_position--;  // Remove trailing spaces.
        cleaned[last_position++] = ' ';
    }

    cleaned[last_position++] = '?'; // Put the question mark.

    cleaned[last_position] = '\0';
    int len = strlen(cleaned);
    while (len > 0 && is_space(cleaned[len - 1])) {
        cleaned[--len] = '\0';
    }
    strcpy(original, cleaned);
}

/**
 * @brief Removes spaces in a "What is in" <potion> "?" query.
 *
 * This function make  all the of querie formats same: 
 * "What is in" <potion> "?"
 * 1. Removes spaces before and after the keyword .
 *2.  Protects the potion name form.
 * 3. Remove multiple spaces before question mark and make it 1 space only.
 *
 * The standardized  query is written back to the original input string.
 * 
 * THIS FUNCTION DOES NOT CONSISTS OF COMMENTS BECAUSE IT IS NEARLY SAME AS "normalize_total_potion_query".
 *
 * @param original The query string to normalize.
 */
void normalize_potion_formula_query(char* original) {
    char* str = original;
    char cleaned[2048];
    int last_position = 0;
    while (is_space(*str)) str++;

    char* in_ptr = strstr(str, "in");
    if (!in_ptr) return;

    size_t length_of_before = in_ptr + strlen("in") - str;
    char before[128];
    strncpy(before, str, length_of_before);
    before[length_of_before] = '\0';

    char cleaned_before[128];
    normalize_spaces_inplace(before, cleaned_before);
    last_position += sprintf(cleaned + last_position, "%s ", cleaned_before);

    char* potion_name_start = in_ptr + strlen("in");
    while (is_space(*potion_name_start)) potion_name_start++;

    char* question_ptr = strrchr(potion_name_start, '?');
    if (!question_ptr) return;
    while (potion_name_start < question_ptr) {
        cleaned[last_position++] = *potion_name_start++;
    }
    while (last_position > 0 && is_space(cleaned[last_position - 1])) last_position--;
    cleaned[last_position++] = ' ';

    cleaned[last_position++] = '?';

    cleaned[last_position] = '\0';
    int len = strlen(cleaned);
    while (len > 0 && is_space(cleaned[len - 1])) {
        cleaned[--len] = '\0';
    }

    strcpy(original, cleaned);
}
