#include <stdlib.h>
#ifndef DECK_H
#define DECK_H

typedef struct Node{
    int data;
    struct Node* next;
    struct Node* prev;
}Node;

typedef struct{
    Node* head;
    Node* tail;
}Deck;

void init_deck(Deck* deck);
void free_deck(Deck* deck);

void push_head(Deck* deck, Node* node);
void push_tail(Deck* deck, Node* node);

Node* pop_head(Deck* deck);
Node* pop_tail(Deck* deck);

Node* create_node(int value);

#endif