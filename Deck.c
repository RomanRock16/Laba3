#include "Deck.h"

typedef struct Node{
    int data;
    struct Node* next;
    struct Node* prev;
}Node;


struct Deck{
    Node* head;
    Node* tail;
};

Deck* create_deck(){
    Deck* deck = (Deck*)malloc(sizeof(Deck));
    deck->head = NULL;
    deck->tail = NULL;
    return deck;
}

void free_deck(Deck* deck){
    int temp = 0;
    while(pop_head(deck, &temp));
    free(deck);
}

int is_empty(Deck* deck){
    if (deck == NULL || deck->head == NULL){
        return 1;
    }
    return 0;
}


void push_head(Deck* deck, int value){
    Node* new_node = (Node*)malloc(sizeof(Node));
    new_node->data = value;
    new_node->prev = NULL;

    if (deck->head == NULL){
        new_node->next = NULL;
        deck->head = new_node;
        deck->tail = new_node;
    }
    else{
        new_node->next = deck->head;
        deck->head->prev = new_node;
        deck->head = new_node;
    }
}

void push_tail(Deck* deck, int value){
    Node* new_node = (Node*)malloc(sizeof(Node));
    new_node->data = value;
    new_node->next = NULL;

    if (deck->tail == NULL){
        new_node->prev = NULL;
        deck->head = new_node;
        deck->tail = new_node;
    }
    else{
        new_node->prev = deck->tail;
        deck->tail->next = new_node;
        deck->tail = new_node;
    }
}

int pop_head(Deck* deck, int* out_value){
    if (deck->head == NULL){
        return 0;
    }
    else{
        Node* temp = deck->head;
        *out_value = deck->head->data;
        if (deck->head == deck->tail){
            deck->head = NULL;
            deck->tail = NULL;
        }
        else{
            deck->head = deck->head->next;
            deck->head->prev = NULL;
        }
        free(temp);
    }
    return 1;
}

int pop_tail(Deck* deck, int* out_value){
    if (deck->tail == NULL){
        return 0;
    }
    else{
        Node* temp = deck->tail;
        *out_value = deck->tail->data;
        if (deck->head == deck->tail){
            deck->head = NULL;
            deck->tail = NULL;
        }
        else{
            deck->tail = deck->tail->prev;
            deck->tail->next = NULL;
        }
        free(temp);
    }
    return 1;
}
