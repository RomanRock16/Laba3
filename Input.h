#include "Deck.h"
#include <stdio.h>
#include <ctype.h>
#include <limits.h>
#include <errno.h>
#include <string.h>
#ifndef INPUT_H
#define INPUT_H

void clean_input_buffer(const char* buffer);

int read_deck(Deck* deck);

int read_sort_parametr();

int ask_repeat();

int parse_and_push(Deck* deck, char* token, int* idx);
#endif