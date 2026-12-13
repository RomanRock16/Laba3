#ifndef INPUT_H
#define INPUT_H

#include "Deck.h"
#include <stdio.h>
#include <ctype.h>
#include <limits.h>
#include <errno.h>
#include <string.h>

int read_deck(Deck* deck);
int read_sort_parametr(void);
int ask_repeat(void);

#endif
