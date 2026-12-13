#ifndef DECK_H
#define DECK_H
#include <stdlib.h>

typedef struct Node{
    int data;
    struct Node* next;
    struct Node* prev;
}Node;

typedef struct{
    Node* head;
    Node* tail;
    int size;
}Deck;

void init_deck(Deck* deck);
void free_deck(Deck* deck);

void push_head(Deck* deck, int value);
void push_tail(Deck* deck, int value);

int pop_head(Deck* deck, int* out_value);
int pop_tail(Deck* deck, int* out_value);

#endif