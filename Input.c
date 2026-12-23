#include "Input.h"

static void clean_input_buffer(const char* buffer);

static int parse_and_push(Deck* deck, char* token, int* idx);

int read_deck(Deck* deck) {
    char token[32] = {0};
    int idx = 0;
    int ch = 0;

    while ((ch = getchar()) != EOF) {
        if (ch == '\n') {
            break;
        }
        if (isspace(ch)) {
            if (!parse_and_push(deck, token, &idx)) {
                while ((ch = getchar()) != '\n' && ch != EOF);
                free_deck(deck);
                return 0;
            }
            continue;
        }
        if (idx >= 31) {
            while ((ch = getchar()) != '\n' && ch != EOF);
            free_deck(deck);
            return 0;
        }
        token[idx++] = (char)ch;
    }

    if (ch == EOF && is_empty(deck)) {
        free_deck(deck);
        return -1;
    }

    if (!parse_and_push(deck, token, &idx) || is_empty(deck)) {
        free_deck(deck);
        return 0;
    }
    return 1;

}

int read_sort_parametr(void) {
    while (1) {
        char buffer[20] = {0};
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            return 0;
        }
        clean_input_buffer(buffer);
        if (strcmp(buffer, "1\n") == 0) {
            return 1;
        } else if (strcmp(buffer, "-1\n") == 0) {
            return -1;
        }
        printf("Некорректный ввод, введите 1 или -1: ");
    }
}

int ask_repeat(void) {
    while (1) {
        char buffer[20] = {0};
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            return 0;
        }
        clean_input_buffer(buffer);
        if (strcmp(buffer, "Да\n") == 0) {
            return 1;
        } else if (strcmp(buffer, "Нет\n") == 0) {
            return -1;
        }
        printf("Некорректный ввод, введите <Да> или <Нет>\n");
    }
}

static int parse_and_push(Deck* deck, char* token, int* idx) {
    if (*idx == 0) { return 1; }

    token[*idx] = '\0';
    char* endptr = NULL;
    errno = 0;
    long val = strtol(token, &endptr, 10);

    if (errno == ERANGE || val < INT_MIN || val > INT_MAX || *endptr != '\0') {
        return 0;
    }

    push_tail(deck, (int)val);
    *idx = 0;
    return 1;
}

static void clean_input_buffer(const char* buffer) {
    if (strchr(buffer, '\n') == NULL) {
        char trash[128];
        while (fgets(trash, sizeof(trash), stdin) != NULL && strchr(trash, '\n') == NULL);
    }
}