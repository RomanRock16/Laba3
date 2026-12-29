#include "Sort.h"

static int need_swap(int left_val, int right_val, int parametr);
static int peek_head(Deck* deck, int* out_val);
static void sift_up(int* root, Deck* parents, int parents_size, Deck* leaves, int leaves_size, int parametr);
static void sift_down_parents_rec(Deck* parents, int parents_size, Deck* leaves, int leaves_size,
                                  Deck* prefix, int cur_pos, int k, int moving_val, int parametr);
static void sift_down_branch(int* root, Deck* parents, int parents_size, Deck* leaves, int leaves_size, int parametr);

/*
 * Пузырьковая сортировка дека (оставлена для сравнения на графиках и режима работы с файлом).
 * parametr = 1  -> сортировка по возрастанию
 * parametr = -1 -> сортировка по убыванию
 */
Deck* bubble_sort(Deck* deck, int parametr) {
    if (is_empty(deck)) {
        return deck;
    }

    int swapped = 1;
    Deck* temp_deck = create_deck();

    while (swapped) {
        swapped = 0;
        int next = 0;
        int current = 0;
        int val = 0;

        if (!pop_head(deck, &current)) {
            break;
        }

        while (pop_head(deck, &next)) {
            if (need_swap(current, next, parametr)) {
                push_tail(temp_deck, next);
                swapped = 1;
            } else {
                push_tail(temp_deck, current);
                current = next;
            }
        }

        push_tail(temp_deck, current);
        while (pop_head(temp_deck, &val)) {
            push_tail(deck, val);
        }
    }

    free_deck(temp_deck);
    return deck;
}

/*
 * Пирамидальная сортировка (Heap Sort) исключительно на деках, без структур и узлов дерева.
 * Пирамида разбита на:
 *   1) root — главный корень пирамиды (вершина кучи)
 *   2) left_parents / left_leaves — внутренние узлы и нижний слой листьев левого поддерева
 *   3) right_parents / right_leaves — внутренние узлы и нижний слой листьев правого поддерева
 */
Deck* heap_sort(Deck* deck, int parametr) {
    if (is_empty(deck)) {
        return deck;
    }

    // --- БЛОК 1: Инициализация пирамиды ---
    int root = 0;
    Deck* left_parents = create_deck();
    Deck* left_leaves = create_deck();
    Deck* right_parents = create_deck();
    Deck* right_leaves = create_deck();

    int level_cap = 1;    // Вместимость деков листьев для ОДНОГО поддерева на текущем уровне (1, 2, 4, 8...)
    int left_count = 0;   // Текущее количество элементов в left_leaves
    int right_count = 0;  // Текущее количество элементов в right_leaves
    int temp = 0;

    // Первый элемент из входного дека сразу становится корнем пирамиды
    pop_head(deck, &root);

    // --- БЛОК 2: Построение пирамиды (вставка элементов и просеивание вверх) ---
    while (pop_head(deck, &temp)) {
        // Если текущий уровень заполнен полностью (и слева, и справа по level_cap элементов),
        // переносим все листья в конец деков родителей и переходим на следующий уровень (в 2 раза шире)
        if (left_count == level_cap && right_count == level_cap) {
            int val = 0;
            while (pop_head(left_leaves, &val)) {
                push_tail(left_parents, val);
            }
            while (pop_head(right_leaves, &val)) {
                push_tail(right_parents, val);
            }
            level_cap *= 2;
            left_count = 0;
            right_count = 0;
        }

        // Количество элементов в деке parents для одного поддерева всегда равно 1 + 2 + ... + level_cap/2 = level_cap - 1
        int parents_size = level_cap - 1;

        // Заполняем уровень слева направо: сначала левое поддерево, затем правое
        if (left_count < level_cap) {
            push_tail(left_leaves, temp);
            left_count++;
            // Восстанавливаем свойство кучи только в левой ветке
            sift_up(&root, left_parents, parents_size, left_leaves, left_count, parametr);
        } else {
            push_tail(right_leaves, temp);
            right_count++;
            // Восстанавливаем свойство кучи только в правой ветке
            sift_up(&root, right_parents, parents_size, right_leaves, right_count, parametr);
        }
    }

    // --- БЛОК 3: Извлечение корня и рекурсивная перестройка кучи (спуск вниз) ---
    while (1) {
        // Выгружаем текущий минимум (или максимум) из root в конец отсортированного дека
        push_tail(deck, root);

        // Условие завершения: оба поддерева полностью пусты, последний элемент выгружен
        if (level_cap == 1 && left_count == 0 && right_count == 0) {
            break;
        }

        // Сжатие уровня: если текущий слой листьев опустел, поднимаем нижний слой из parents обратно в leaves.
        // Забираем с хвоста parents (pop_tail) и кладем в голову leaves (push_head), чтобы сохранить порядок слева направо.
        if (left_count == 0 && right_count == 0) {
            level_cap /= 2;
            int val = 0;
            for (int i = 0; i < level_cap; i++) {
                pop_tail(right_parents, &val);
                push_head(right_leaves, val);
            }
            for (int i = 0; i < level_cap; i++) {
                pop_tail(left_parents, &val);
                push_head(left_leaves, val);
            }
            left_count = level_cap;
            right_count = level_cap;
        }

        // Забираем самый последний лист пирамиды (справа налево) и ставим его на место root
        if (right_count > 0) {
            pop_tail(right_leaves, &root);
            right_count--;
        } else {
            pop_tail(left_leaves, &root);
            left_count--;
        }

        // Определяем вершины (корни) левого и правого поддеревьев, чтобы выбрать, по какой ветке спускать новый root
        int parents_size = level_cap - 1;
        int left_total = parents_size + left_count;
        int right_total = parents_size + right_count;

        int left_top = 0;
        int right_top = 0;
        // Если parents не пуст (parents_size > 0), вершина ветки лежит в head у parents; иначе — в head у leaves
        int has_left = (left_total > 0) && peek_head(parents_size > 0 ? left_parents : left_leaves, &left_top);
        int has_right = (right_total > 0) && peek_head(parents_size > 0 ? right_parents : right_leaves, &right_top);

        // Сравниваем детей главного корня и запускаем рекурсивное просеивание ТОЛЬКО по одной приоритетной ветке
        if (has_left && has_right) {
            if (need_swap(left_top, right_top, parametr)) {
                // Правый потомок приоритетнее левого
                if (need_swap(root, right_top, parametr)) {
                    sift_down_branch(&root, right_parents, parents_size, right_leaves, right_count, parametr);
                }
            } else {
                // Левый потомок приоритетнее (или равен) правому
                if (need_swap(root, left_top, parametr)) {
                    sift_down_branch(&root, left_parents, parents_size, left_leaves, left_count, parametr);
                }
            }
        } else if (has_left) {
            // Если есть только левый потомок
            if (need_swap(root, left_top, parametr)) {
                sift_down_branch(&root, left_parents, parents_size, left_leaves, left_count, parametr);
            }
        }
    }

    // --- БЛОК 4: Освобождение памяти вспомогательных деков ---
    free_deck(left_parents);
    free_deck(left_leaves);
    free_deck(right_parents);
    free_deck(right_leaves);

    return deck;
}

/*
 * Функция сравнения двух элементов в зависимости от направления сортировки:
 * parametr == 1  (по возрастанию): строим min-кучу, меняем если родитель > потомка
 * parametr == -1 (по убыванию):    строим max-кучу, меняем если родитель < потомка
 */
static int need_swap(int left_val, int right_val, int parametr) {
    if (parametr == 1) {
        return left_val > right_val;
    }
    if (parametr == -1) {
        return left_val < right_val;
    }
    return 0;
}

/*
 * Подсматривает первый элемент дека (head) без его удаления и нарушения порядка элементов.
 * Возвращает 1, если дек не пуст, и 0, если дек пуст.
 */
static int peek_head(Deck* deck, int* out_val) {
    if (!pop_head(deck, out_val)) {
        return 0;
    }
    push_head(deck, *out_val);
    return 1;
}

/*
 * Просеивание вверх (всплытие) только что добавленного листа внутри ОДНОГО поддерева.
 * Использует временный дек prefix для частичной прокрутки parents (трогаем элементы только от 1 до parent_idx,
 * не прокручивая весь дек до конца).
 */
static void sift_up(int* root, Deck* parents, int parents_size, Deck* leaves, int leaves_size, int parametr) {
    // Порядковый номер нового элемента внутри данного поддерева (нумерация с 1)
    int k = parents_size + leaves_size;
    int cur_val = 0;
    pop_tail(leaves, &cur_val);

    // Частный случай: в поддереве всего 1 элемент (k == 1), его единственный родитель — главный root
    if (k == 1) {
        if (need_swap(*root, cur_val, parametr)) {
            push_tail(leaves, *root);
            *root = cur_val;
        } else {
            push_tail(leaves, cur_val);
        }
        return;
    }

    // Индекс первого родителя в деке parents
    int parent_idx = k / 2;
    Deck* prefix = create_deck();
    int val = 0;

    // 1. Снимаем префикс дека parents ровно до позиции parent_idx включительно
    for (int i = 1; i <= parent_idx; i++) {
        pop_head(parents, &val);
        push_tail(prefix, val);
    }

    // Первый родитель теперь находится в самом хвосте prefix
    int par_val = 0;
    pop_tail(prefix, &par_val);

    // 2. Если обмен с первым родителем не нужен — возвращаем префикс и лист на место и выходим
    if (!need_swap(par_val, cur_val, parametr)) {
        push_tail(prefix, par_val);
        while (pop_tail(prefix, &val)) {
            push_head(parents, val);
        }
        push_tail(leaves, cur_val);
        free_deck(prefix);
        return;
    }

    // 3. Первый обмен: родитель опускается в хвост leaves, а cur_val поднимается на позицию k = parent_idx
    push_tail(leaves, par_val);
    k = parent_idx;

    // 4. Продолжаем всплытие по деку parents, постепенно разматывая prefix обратно в голову parents
    while (k > 1) {
        int next_parent = k / 2;
        // Возвращаем элементы между k и next_parent обратно в голову parents
        for (int i = k - 1; i > next_parent; i--) {
            pop_tail(prefix, &val);
            push_head(parents, val);
        }
        pop_tail(prefix, &par_val);

        if (need_swap(par_val, cur_val, parametr)) {
            // Родитель опускается на позицию k, продолжаем подниматься выше
            push_head(parents, par_val);
            k = next_parent;
        } else {
            // Нашли правильное место для cur_val: ставим его на позицию k и возвращаем остаток prefix
            push_head(parents, cur_val);
            push_tail(prefix, par_val);
            while (pop_tail(prefix, &val)) {
                push_head(parents, val);
            }
            free_deck(prefix);
            return;
        }
    }

    // 5. Дошли до вершины поддерева (k == 1): сравниваем всплывший элемент с главным *root
    if (need_swap(*root, cur_val, parametr)) {
        push_head(parents, *root);
        *root = cur_val;
    } else {
        push_head(parents, cur_val);
    }

    free_deck(prefix);
}

/*
 * Рекурсивное просеивание вниз внутри дека parents за один однонаправленный проход.
 *   cur_pos    — текущая позиция головы parents (начинается с 1)
 *   k          — индекс узла в поддереве, в который мы сейчас спускаем число moving_val
 *   moving_val — значение, которое спускается сверху вниз до своего итогового места в пирамиде
 *   prefix     — пройденный путь от начала parents (после рекурсии возвращается обратно в голову parents)
 */
static void sift_down_parents_rec(Deck* parents, int parents_size, Deck* leaves, int leaves_size,
                                  Deck* prefix, int cur_pos, int k, int moving_val, int parametr) {
    int total = parents_size + leaves_size;
    int val = 0;

    // 1. Докручиваем дек parents от текущей позиции cur_pos до узла k, складывая пройденное в prefix.
    // Сам узел k из parents не читаем: его старое значение уже поднято на уровень выше.
    while (cur_pos < k) {
        pop_head(parents, &val);
        push_tail(prefix, val);
        cur_pos++;
    }

    // Вычисляем индексы левого и правого потомков узла k в поддереве
    int left_child = 2 * k;
    int right_child = 2 * k + 1;

    // 2. Если потомков нет (дошли до дна ветки) — фиксируем moving_val на позиции k и завершаем рекурсию
    if (left_child > total) {
        push_tail(prefix, moving_val);
        return;
    }

    // 3. СЛУЧАЙ А: Потомки узла k находятся внутри самого дека parents
    if (left_child <= parents_size) {
        // Прокручиваем parents от позиции k + 1 до левого потомка (2*k)
        while (cur_pos + 1 < left_child) {
            pop_head(parents, &val);
            push_tail(prefix, val);
            cur_pos++;
        }
        // Левый и правый потомки (2*k и 2*k + 1) лежат в деке подряд — берем их двумя вызовами pop_head
        int l_val = 0;
        int r_val = 0;
        pop_head(parents, &l_val);
        pop_head(parents, &r_val);

        // Выбираем приоритетного потомка (меньшего при сортировке по возрастанию или большего при убывании)
        int target_child = left_child;
        int target_val = l_val;
        if (need_swap(l_val, r_val, parametr)) {
            target_child = right_child;
            target_val = r_val;
        }

        if (need_swap(moving_val, target_val, parametr)) {
            // Приоритетный потомок поднимается на позицию k (в prefix), нетронутый потомок возвращается
            // в голову parents (его позиция не равна target_child), а moving_val рекурсивно спускается дальше
            push_tail(prefix, target_val);
            if (target_child == left_child) {
                push_head(parents, r_val);
                sift_down_parents_rec(parents, parents_size, leaves, leaves_size, prefix, cur_pos + 2, target_child, moving_val, parametr);
            } else {
                push_head(parents, l_val);
                sift_down_parents_rec(parents, parents_size, leaves, leaves_size, prefix, cur_pos + 1, target_child, moving_val, parametr);
            }
        } else {
            // Спуск завершен: ставим moving_val на позицию k, обоих детей возвращаем обратно в голову parents
            push_tail(prefix, moving_val);
            push_head(parents, r_val);
            push_head(parents, l_val);
        }
        return;
    }

    // 4. СЛУЧАЙ Б: Потомки узла k находятся в деке листьев (leaves — последний уровень ветки)
    int leaf_left = left_child - parents_size;
    Deck* leaf_pref = create_deck();

    // Частично прокручиваем дек leaves до позиции левого потомка (leaf_left)
    for (int i = 1; i < leaf_left; i++) {
        pop_head(leaves, &val);
        push_tail(leaf_pref, val);
    }

    // Читаем левого листа и (если он существует) правого листа
    int l_val = 0;
    pop_head(leaves, &l_val);
    int target_child = left_child;
    int target_val = l_val;
    int r_val = 0;
    int has_r = (right_child <= total);

    if (has_r) {
        pop_head(leaves, &r_val);
        if (need_swap(l_val, r_val, parametr)) {
            target_child = right_child;
            target_val = r_val;
        }
    }

    // Если нужно обменять moving_val с выбранным листом — делаем обмен; иначе оставляем как есть
    if (need_swap(moving_val, target_val, parametr)) {
        push_tail(prefix, target_val);
        if (has_r) {
            if (target_child == left_child) {
                push_head(leaves, r_val);
                push_head(leaves, moving_val);
            } else {
                push_head(leaves, moving_val);
                push_head(leaves, l_val);
            }
        } else {
            push_head(leaves, moving_val);
        }
    } else {
        push_tail(prefix, moving_val);
        if (has_r) {
            push_head(leaves, r_val);
        }
        push_head(leaves, l_val);
    }

    // Возвращаем снятый префикс листьев обратно в голову leaves
    while (pop_tail(leaf_pref, &val)) {
        push_head(leaves, val);
    }
    free_deck(leaf_pref);
}

/*
 * Точка входа для просеивания нового root вниз по выбранному поддереву (левой или правой ветке).
 * Поднимает вершину поддерева на место *root и запускает рекурсивный спуск старого значения *root.
 */
static void sift_down_branch(int* root, Deck* parents, int parents_size, Deck* leaves, int leaves_size, int parametr) {
    int moving_val = *root;

    // Если родителей в ветке нет (в ней всего 1 лист на позиции k = 1), меняем его с *root напрямую
    if (parents_size == 0) {
        int leaf_val = 0;
        pop_head(leaves, &leaf_val);
        push_head(leaves, moving_val);
        *root = leaf_val;
        return;
    }

    // Поднимаем вершину поддерева (узел k = 1 из головы parents) на место главного *root,
    // а старое значение *root (moving_val) спускаем рекурсивно вниз начиная с позиции k = 1
    int top_val = 0;
    pop_head(parents, &top_val);
    *root = top_val;

    Deck* prefix = create_deck();
    sift_down_parents_rec(parents, parents_size, leaves, leaves_size, prefix, 1, 1, moving_val, parametr);

    int val = 0;
    while (pop_tail(prefix, &val)) {
        push_head(parents, val);
    }
    free_deck(prefix);
}
