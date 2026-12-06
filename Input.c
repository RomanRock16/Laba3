#include "Input.h"

void clean_input_buffer(const char* buffer){
    if (strchr(buffer, '\n') == NULL) {
        char trash[128];
        while (fgets(trash, sizeof(trash), stdin) != NULL && strchr(trash, '\n') == NULL);
    }
}

int read_deck(Deck* deck){
    char buffer[MAX_INPUT_LENGTH] = {0};
    char* ptr = buffer;
    char* endptr = {0};

    if (fgets(buffer, sizeof(buffer), stdin) == NULL){
        return 0;
    }
    if (strchr(buffer, '\n') == NULL && !feof(stdin)) {
        clean_input_buffer(buffer);
        return -1; //Превышение длины
    }
    clean_input_buffer(buffer);

    while(*ptr != '\0'){
        while(isspace((unsigned char)*ptr)){ptr++;}
        if (*ptr == '\0'){break;}
        errno = 0;
        long val = strtol(ptr, &endptr, 10);
        if (errno == ERANGE || val < INT_MIN || val > INT_MAX ||
            ptr == endptr || (*endptr != '\0' && !isspace((unsigned char)*endptr))){
            free_deck(deck);
            return 0;
        }
        push_tail(deck, (int)val);
        ptr = endptr;
    }
    if (deck->head == NULL){
        return 0;
    }
    return 1;
}

int read_sort_parametr(){
    while(1){
        char buffer[20] = {0};
        if (fgets(buffer, sizeof(buffer), stdin) == NULL){
            return 0;
        }
        clean_input_buffer(buffer);
        if (strcmp(buffer, "1\n") == 0){
            return 1;
        }
        else if (strcmp(buffer, "-1\n") == 0){
            return -1;
        }
        printf("Некорректный ввод, введите 1 или -1: ");
    }
}

int ask_repeat(){
    while(1){
        char buffer[20] = {0};
        if (fgets(buffer, sizeof(buffer), stdin) == NULL){
            return 0;
        }
        clean_input_buffer(buffer);
        if (strcmp(buffer, "Да\n") == 0){
            return 1;
        }
        else if (strcmp(buffer, "Нет\n") == 0){
            return -1;
        }
        printf("Некорректный ввод, введите <Да> или <Нет>\n");
    }
}