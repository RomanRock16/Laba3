#ifndef FILE_H
#define FILE_H
#include "Deck.h"
#include <stdio.h>

int write_deck_to_file(char* filename, Deck* deck, int parametr);
int print_file(char* filename);

#endif