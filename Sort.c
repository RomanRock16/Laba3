#include "Sort.h"

int need_swap(int left_val, int right_val, int parametr){
    if (parametr == 1){//По возрастанию
        return left_val > right_val;
    }
    if (parametr == -1){//По убыванию
        return left_val < right_val;
    }
    return 0;
}

Deck* bubble_sort(Deck* deck, int parametr){
    if (deck == NULL || deck->head == NULL || deck->tail == NULL || deck->head == deck->tail){
        return deck;
    }
    
    Deck depo = {0};
    init_deck(&depo);
    int swapped = 1;
    Node* current_node = {0};
    Node* next_node = {0};

    while(swapped){
//Пробегаем вправо
        swapped = 0;
        current_node = pop_head(deck);
        while((next_node = pop_head(deck)) != NULL){
            if (need_swap(current_node->data, next_node->data, parametr)){
                swapped = 1;
                push_tail(&depo, next_node);
            }
            else{
                push_tail(&depo, current_node);
                current_node = next_node;
            }
        }
        push_tail(&depo, current_node);

        if (swapped == 0){
            while((current_node = pop_head(&depo)) != NULL){
                push_tail(deck, current_node);
            }
            free_deck(&depo);
            return deck;
        }
//Пробегаем влево
        swapped = 0;
        current_node = pop_tail(&depo);
        while((next_node = pop_tail(&depo)) != NULL){
            if (need_swap(next_node->data, current_node->data, parametr)){
                swapped = 1;
                push_head(deck, next_node);
            }
            else{
                push_head(deck, current_node);
                current_node = next_node;
            }
        }
        push_head(deck, current_node);
    }

    free_deck(&depo);
    return deck;
}