#include "Deck.h"
#include "Sort.h"
#include "Input.h"

int main(int argc, char* argv[]){
    Deck deck;
    init_deck(&deck);

    if (argc == 3 && strcmp(argv[1], "--file") == 0){

    }
    else{
        while(1){
            if (feof(stdin)){break;}
            int parametr = 0;;
            int res = 0;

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
            
            bubble_sort(&deck, parametr);
            printf("Отсортированный ряд: ");
            for (Node* cur = deck.head; cur != NULL; cur = cur->next){
                printf("%d ", cur->data);
            }
            printf("\n");
            free_deck(&deck);
            printf("Повторить? Введите <Да> или <Нет>:\n");
            if (ask_repeat() != 1){break;}
        }
    }
}