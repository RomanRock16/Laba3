#include "Sort.h"

int need_swap(int left_val, int right_val, int parametr);

int get_val(Deck* deck, int index);

int swap_at(Deck* deck, int index1, int index2);

void heapify(Deck* deck, int heap_size, int root_node, int parametr);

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

Deck* heap_sort(Deck* deck, int parametr){
    if (deck == NULL || deck->size < 2){return deck;}
    int n = deck->size;
    
    for (int i=n/2 - 1; i>=0; i--){
        heapify(deck, n, i, parametr);
    }

    for (int i=n-1; i>=0; i--){
        swap_at(deck, 0, i);
        heapify(deck, i, 0, parametr);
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

int get_val(Deck* deck, int index){
    int counter = 0;
    int temp = 0;
    int res = 0;

    while (counter != index){
        pop_head(deck, &temp);
        push_tail(deck, temp);
        counter++;
    }
    pop_head(deck, &res);
    push_head(deck, res);
    temp = 0;

    while (counter > 0){
        pop_tail(deck, &temp);
        push_head(deck, temp);
        counter--;
    }
    return res;
}

int swap_at(Deck* deck, int index1, int index2){
    if (index1 == index2){return 0;}
    else if (index1 > index2){
        int t = index1;
        index1 = index2;
        index2 = t;
    }
    int counter = 0;
    int temp = 0;
    int val1 = 0;
    int val2 = 0;

    while (counter != index1){
        pop_head(deck, &temp);
        push_tail(deck, temp);
        counter++;
    }
    pop_head(deck, &val1);
    
    while (counter != index2-1){
        pop_head(deck, &temp);
        push_tail(deck, temp);
        counter++;
    }
    pop_head(deck, &val2);

    push_head(deck, val1);
    while (counter != index1){
        pop_tail(deck, &temp);
        push_head(deck, temp);
        counter--;
    }

    push_head(deck, val2);
    while (counter > 0){
        pop_tail(deck, &temp);
        push_head(deck, temp);
        counter--;
    }
    return 1;
}

void heapify(Deck* deck, int heap_size, int root_node, int parametr){
    int largest = root_node;
    int left = 2*root_node + 1;
    int right = 2*root_node + 2;

    if (left < heap_size && need_swap(get_val(deck, left), get_val(deck, largest), parametr)){
        largest = left;
    }
    if (right < heap_size && need_swap(get_val(deck, right), get_val(deck, largest), parametr)){
        largest = right;
    }

    if (largest != root_node){
        swap_at(deck, root_node, largest);
        heapify(deck, heap_size, largest, parametr);
    }
}