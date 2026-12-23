#include "Graph.h"

static int load_deck_from_file(char* filename, Deck* deck);

int generate_test_files(int* sizes, int count){
    srand((unsigned int)time(NULL));
    for (int i = 0; i<count; i++){
        int size = sizes[i];
        FILE *file_pointer;
        char filename[32] = {0};

        sprintf(filename, "test_%d.txt", size);
        file_pointer = fopen(filename, "w");

        if (file_pointer == NULL){return 0;}
        for (int j=0; j<size; j++){
            fprintf(file_pointer, "%d ", rand()%10000);
        }
        fclose(file_pointer);
    }
    return 1;
}

int run_benchmarks(int* sizes, int count, char* csv_filename){
    FILE *csv_pointer;
    csv_pointer = fopen(csv_filename, "w");

    if (csv_pointer == NULL){return 0;}

    fprintf(csv_pointer, "Кол-во чисел,Пузырёк,Пирамида\n");
    for (int i = 0; i<count; i++){
        int size = sizes[i];
        char filename[32] = {0};
        Deck* deck = create_deck();
        double res_bubble = 0;
        double res_heap = 0;

        sprintf(filename, "test_%d.txt", size);
//BUBBLE

        if (!load_deck_from_file(filename, deck)){
            fclose(csv_pointer);
            free_deck(deck);
            return 0;
        }

        clock_t start = clock();
        bubble_sort(deck, 1);
        res_bubble = (double)(clock() - start) / CLOCKS_PER_SEC;
        free_deck(deck);
//HEAP
        deck = create_deck();
        if (!load_deck_from_file(filename, deck)){
            fclose(csv_pointer);
            free_deck(deck);
            return 0;
        }
        start = clock();
        heap_sort(deck, 1);
        res_heap = (double)(clock() - start) / CLOCKS_PER_SEC;
        free_deck(deck);
        fprintf(csv_pointer, "%d,%.6f,%.6f\n", size, res_bubble, res_heap);
    }
    fclose(csv_pointer);
    return 1;
}

static int load_deck_from_file(char* filename, Deck* deck){
    FILE *file_pointer;
    file_pointer = fopen(filename, "r");
    int temp = 0;

    if (file_pointer == NULL){return 0;}

    while (fscanf(file_pointer, "%d", &temp) == 1){
        push_tail(deck, temp);
    }
    fclose(file_pointer);
    return 1;
}

