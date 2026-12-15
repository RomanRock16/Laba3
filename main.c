#include "Deck.h"
#include "Sort.h"
#include "Input.h"
#include "File.h"

int main(int argc, char* argv[]){
    Deck deck;
    init_deck(&deck);
    int res = 0;
    int parametr = 0;


    if (argc == 3 && strcmp(argv[1], "--file") == 0){
        res = print_file(argv[2]);
        parametr = 0;

        if (res == 0){
            printf("Файла нет\n");
        }
        else if (res == -1){
            printf("Файл пуст\n");
        }
        printf("\n");

        while(1){
            parametr = 0;;
            res = 0;

            printf("Введите последовательность чисел через пробел:\n");
            res = read_deck(&deck);
            if (res == 0){
                printf("Пустой ввод\n");
                continue;
            }
            else if (res == -1){
                printf("Введите менее длинную последовательность\n");
                continue;
            }

            printf("Введите 1 для сортировки по возрастанию или -1 для сортировки по убыванию:\n");
            parametr = read_sort_parametr();            
            if (parametr == 0){
                free_deck(&deck);
                break;
            }
            
            if (!write_deck_to_file(argv[2], &deck, parametr)) {
                printf("Ошибка записи в файл\n");
                free_deck(&deck);
                break;
            }

            print_file(argv[2]);

            free_deck(&deck);
            printf("Повторить? Введите <Да> или <Нет>:\n");
            if (ask_repeat() != 1){break;}
        }

    }
    else{

    }
}