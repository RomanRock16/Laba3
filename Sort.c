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
    
    Node* left = deck->head;
    Node* right = deck->tail;
    int swapped = 1;

    while(swapped && (left != right)){
        Node* current = left;
        swapped = 0;

        while(current != right){
            if (need_swap(current->data, current->next->data, parametr)){
                int pop = current->data;
                current->data = current->next->data;
                current->next->data = pop;
                swapped = 1;
            }
            current = current->next;
        }
        right = right->prev;

        if (swapped == 0 || left == right){break;}

        current = right;
        swapped = 0;

        while(current != left){
            if (need_swap(current->prev->data, current->data, parametr)){
                int pop = current->prev->data;
                current->prev->data = current->data;
                current->data = pop;
                swapped = 1;
            }
            current = current->prev;
        }
        left = left->next;

        if (swapped == 0 || left == right){break;}
    }
    return deck;
}