#ifndef DECK_H
#define DECK_H
#include <stdlib.h>

typedef struct  Deck Deck;

void push_head(Deck* deck, int value);
void push_tail(Deck* deck, int value);

int pop_head(Deck* deck, int* out_value);
int pop_tail(Deck* deck, int* out_value);

Deck* create_deck();
void free_deck(Deck* deck);

int is_empty(Deck* deck);

#endif