#ifndef AVAILABILITY_H
#define AVAILABILITY_H

#include "stdbool.h" 

bool isAlpha(char c);
bool isValidNameForPotion(const char *name);
bool isValidNameForMonster(const char *name);
bool isValidNameForIngredient(const char *name);
bool isValidNameForSign(const char *name);
bool isValidQuantityToken(const char* token);

#endif