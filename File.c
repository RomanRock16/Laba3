#include "File.h"
#include "Sort.h"

int write_deck_to_file(char* filename, Deck* deck, int paramentr){
    FILE *file_pointer;
    file_pointer = fopen(filename, "w");
    int temp = 0;
    
    if (file_pointer == NULL){return 0;}

    fputs("Введённая последовательность: ", file_pointer);
    for (int i = 0; i < deck->size; i++) {
        pop_head(deck, &temp);
        fprintf(file_pointer, "%d ", temp);
        push_tail(deck, temp);
    }


    fputs("\n", file_pointer);

    bubble_sort(deck, paramentr);
    temp = 0;

    fputs("Отсортированная последовательность: ", file_pointer);
    for (int i = 0; i < deck->size; i++) {
        pop_head(deck, &temp);
        fprintf(file_pointer, "%d ", temp);
        push_tail(deck, temp);
    }

    fputs("\n", file_pointer);
    fclose(file_pointer);
    return 1;
}

int print_file(char* filename){
    int ch = 0;
    int is_empty = 1;
    FILE *file_pointer;
    file_pointer = fopen(filename, "r");

    if (file_pointer == NULL){return 0;}

    while ((ch = getc(file_pointer)) != EOF){
        is_empty = 0;
        putchar(ch);
    }

    if (is_empty){
        fclose(file_pointer);
        return -1;
    }
    else{
        fclose(file_pointer);
        return 1;
    }
}