#include "Deck.h"
#include "Sort.h"
#include "Input.h"
#include "File.h"
#include "Graph.h"

int main(int argc, char* argv[]){
    
    int res = 0;
    int parametr = 0;
    printf("Программу можно запустить через:\n"
            "  ./lab_app (запись в result.txt)\n"
            "  ./lab_app --file <имя файла> (работа с указанным файлом)\n"
            "  ./lab_app --graph (сравнение двух сортировок)\n\n");


    if (argc == 3 && strcmp(argv[1], "--file") == 0){
        Deck* deck = create_deck();
        res = print_file(argv[2]);
        parametr = 0;

        if (res == 0){
            printf("Файла нет\n");
        }
        else if (res == -1){
            printf("Файл пуст\n");
        }
        printf("\n");

        parametr = 0;;
        res = 0;

        printf("Введите последовательность чисел через пробел:\n");
        res = read_deck(deck);
        if (res == 0){
            printf("Пустой ввод\n");
            return 1;
        }
        else if (res == -1){
            printf("Введите менее длинную последовательность\n");
            return 1;
        }

        printf("Введите 1 для сортировки по возрастанию или -1 для сортировки по убыванию:\n");
        parametr = read_sort_parametr();            
        if (parametr == 0){
            free_deck(deck);
            return 1;
        }

        if (!write_deck_to_file(argv[2], deck, parametr)) {
            printf("Ошибка записи в файл\n");
            free_deck(deck);
            return 1;
        }

        print_file(argv[2]);

        free_deck(deck);
    }
    else if (argc == 2 && strcmp(argv[1], "--graph") == 0){
        int sizes[] = {100, 300, 600, 1000, 1200, 1500, 3500, 6000, 7000, 10000};
        int count = 10;

        if (generate_test_files(sizes, count)){
            if (run_benchmarks(sizes, count, "benchmark.csv")){
                system("python3 Graph_Scrypt.py");
                printf("Замеры завершены и записаны в 'benchmark.csv'\n");
            }
        }
    }
    else{
        if (argc != 1){
            printf("Неверные аргументы\n");
            return 1;
        }
        while(1){
            Deck* deck = create_deck();
            parametr = 0;;
            res = 0;

            printf("Введите последовательность чисел через пробел:\n");
            res = read_deck(deck);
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
                free_deck(deck);
                break;
            }

            if (!write_deck_to_file("result.txt", deck, parametr)) {
                printf("Ошибка записи в файл\n");
                free_deck(deck);
                break;
            }

            print_file("result.txt");

            free_deck(deck);
            printf("Повторить? Введите <Да> или <Нет>:\n");
            if (ask_repeat() != 1){break;}
        }
    }
}