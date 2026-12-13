#include "Sort.h"

int need_swap(int left_val, int right_val, int parametr);

Deck* bubble_sort(Deck* deck, int parametr){
    if (deck == NULL || deck->size < 2){
        return deck;
    }

    int n = deck->size;
    int swapped = 1;
    int left_sorted = 0;
    int right_sorted = 0;

    while (swapped && (left_sorted + right_sorted < n-1)){
        swapped = 0;
        int temp = 0;
        int current = 0;
        int unsorted_count = n - left_sorted - right_sorted;
//Правый проход
        for (int i=0; i<left_sorted; i++){
            pop_head(deck, &temp);
            push_tail(deck, temp);
        }

        pop_head(deck, &current);
        for (int i=0; i<unsorted_count-1; i++){
            int next = 0;
            pop_head(deck, &next);
            if (need_swap(current, next, parametr)){
                push_tail(deck, next);
                swapped = 1;
            }
            else{
                push_tail(deck, current);
                current = next;
            }
        }
        push_tail(deck, current);

        for (int i=0; i<right_sorted; i++){
            pop_head(deck, &temp);
            push_tail(deck, temp);
        }
        right_sorted++;
        if (!swapped || (left_sorted + right_sorted >= n - 1)){break;}
        unsorted_count = n - left_sorted - right_sorted;
//Левый проход
        swapped = 0;
        for (int i=0; i<right_sorted; i++){
            pop_tail(deck, &temp);
            push_head(deck, temp);
        }
        pop_tail(deck, &current);

        for (int i=0; i<unsorted_count-1; i++){
            int prev = 0;
            pop_tail(deck, &prev);
            if (need_swap(prev, current, parametr)){
                swapped = 1;
                push_head(deck, prev);
            }
            else{
                push_head(deck, current);
                current = prev;
            }
        }
        push_head(deck, current);
        for (int i=0; i<left_sorted; i++){
            pop_tail(deck, &temp);
            push_head(deck, temp);
        }
        left_sorted++;
    }
    return deck;
}

int need_swap(int left_val, int right_val, int parametr){
    if (parametr == 1){//По возрастанию
        return left_val > right_val;
    }
    if (parametr == -1){//По убыванию
        return left_val < right_val;
    }
    return 0;
}