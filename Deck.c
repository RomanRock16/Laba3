#include "Deck.h"

void init_deck(Deck* deck){
    deck->head = NULL;
    deck->tail = NULL;
}

Node* create_node(int value){
    Node* node = (Node*)malloc(sizeof(Node));
    if (node == NULL){return NULL;}
    node->data = value;
    node->next = NULL;
    node->prev = NULL;
    return node;
}

void push_head(Deck* deck, Node* node){
    if (node == NULL){return;}
    if (deck->head == NULL){
        deck->head = node;
        deck->tail = node;
    }
    else{
        node->next = deck->head;
        deck->head->prev = node;
        deck->head = node;
    }
}

void push_tail(Deck* deck, Node* node){
    if (node == NULL){return;}
    if (deck->tail == NULL){
        deck->head = node;
        deck->tail = node;
    }
    else{
        node->prev = deck->tail;
        deck->tail->next = node;
        deck->tail = node;
    }
}

Node* pop_head(Deck* deck){
    if (deck->head == NULL){
        return NULL;
    }
    Node* temp = deck->head;
    if (deck->head == deck->tail){
        deck->head = NULL;
        deck->tail = NULL;
    }
    else{
        deck->head = deck->head->next;
        deck->head->prev = NULL;
    }
    temp->next = NULL;
    temp->prev = NULL;
    return temp;
}

Node* pop_tail(Deck* deck){
    if (deck->tail == NULL){
        return NULL;
    }
    Node* temp = deck->tail;
    if (deck->head == deck->tail){
        deck->head = NULL;
        deck->tail = NULL;
    }
    else{
        deck->tail = deck->tail->prev;
        deck->tail->next = NULL;
    }
    temp->next = NULL;
    temp->prev = NULL;
    return temp;
}

void free_deck(Deck* deck){
    Node* temp = NULL;;
    while((temp = pop_head(deck)) != NULL){
        free(temp);
    }
}