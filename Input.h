#include "Deck.h"
#include <stdio.h>
#include <ctype.h>
#include <limits.h>
#include <errno.h>
#include <string.h>
#define MAX_INPUT_LENGTH 4096

void clean_input_buffer(const char* buffer);

int read_deck(Deck* deck);

int read_sort_parametr();

int ask_repeat();