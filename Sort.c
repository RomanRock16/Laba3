#include "Sort.h"

static int need_swap(int left_val, int right_val, int parametr);
static int peek_head(Deck* deck, int* out_val);
static void sift_up(int* root, Deck* parents, int parents_size, Deck* leaves, int leaves_size, int parametr);
static void sift_down_branch(int* root, Deck* parents, int parents_size, Deck* leaves, int leaves_size, int k, int parametr);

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
            } 
            else {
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

Deck* heap_sort(Deck* deck, int parametr) {
    if (is_empty(deck)) {
        return deck;
    }

    int root = 0;
    Deck* left_parents = create_deck();
    Deck* left_leaves = create_deck();
    Deck* right_parents = create_deck();
    Deck* right_leaves = create_deck();

    int level_cap = 1;
    int left_count = 0;
    int right_count = 0;
    int temp = 0;

    pop_head(deck, &root);

    while (pop_head(deck, &temp)) {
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

        int parents_size = level_cap - 1;
        if (left_count < level_cap) {
            push_tail(left_leaves, temp);
            left_count++;
            sift_up(&root, left_parents, parents_size, left_leaves, left_count, parametr);
        } 
        else {
            push_tail(right_leaves, temp);
            right_count++;
            sift_up(&root, right_parents, parents_size, right_leaves, right_count, parametr);
        }
    }

    while (1) {
        push_tail(deck, root);

        if (level_cap == 1 && left_count == 0 && right_count == 0) {
            break;
        }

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

        if (right_count > 0) {
            pop_tail(right_leaves, &root);
            right_count--;
        } 
        else {
            pop_tail(left_leaves, &root);
            left_count--;
        }

        int parents_size = level_cap - 1;
        int left_total = parents_size + left_count;
        int right_total = parents_size + right_count;

        int left_top = 0;
        int right_top = 0;
        int has_left = (left_total > 0) && peek_head(left_total > parents_size ? left_leaves : left_parents, &left_top);
        int has_right = (right_total > 0) && peek_head(right_total > parents_size ? right_leaves : right_parents, &right_top);

        if (has_left && has_right) {
            if (need_swap(left_top, right_top, parametr)) {
                if (need_swap(root, right_top, parametr)) {
                    sift_down_branch(&root, right_parents, parents_size, right_leaves, right_count, 1, parametr);
                }
            } 
            else {
                if (need_swap(root, left_top, parametr)) {
                    sift_down_branch(&root, left_parents, parents_size, left_leaves, left_count, 1, parametr);
                }
            }
        } 
        else if (has_left) {
            if (need_swap(root, left_top, parametr)) {
                sift_down_branch(&root, left_parents, parents_size, left_leaves, left_count, 1, parametr);
            }
        }
    }

    free_deck(left_parents);
    free_deck(left_leaves);
    free_deck(right_parents);
    free_deck(right_leaves);

    return deck;
}

static int need_swap(int left_val, int right_val, int parametr) {
    if (parametr == 1) {
        return left_val > right_val;
    }
    if (parametr == -1) {
        return left_val < right_val;
    }
    return 0;
}

static int peek_head(Deck* deck, int* out_val) {
    if (!pop_head(deck, out_val)) {
        return 0;
    }
    push_head(deck, *out_val);
    return 1;
}

static void sift_up(int* root, Deck* parents, int parents_size, Deck* leaves, int leaves_size, int parametr) {
    int k = parents_size + leaves_size;
    int cur_val = 0;
    pop_tail(leaves, &cur_val);

    if (k == 1) {
        if (need_swap(*root, cur_val, parametr)) {
            push_tail(leaves, *root);
            *root = cur_val;
        } 
        else {
            push_tail(leaves, cur_val);
        }
        return;
    }

    int parent_idx = k / 2;
    Deck* prefix = create_deck();
    int val = 0;

    for (int i = 1; i <= parent_idx; i++) {
        pop_head(parents, &val);
        push_tail(prefix, val);
    }

    int par_val = 0;
    pop_tail(prefix, &par_val);

    if (!need_swap(par_val, cur_val, parametr)) {
        push_tail(prefix, par_val);
        while (pop_tail(prefix, &val)) {
            push_head(parents, val);
        }
        push_tail(leaves, cur_val);
        free_deck(prefix);
        return;
    }

    push_tail(leaves, par_val);
    k = parent_idx;

    while (k > 1) {
        int next_parent = k / 2;
        for (int i = k - 1; i > next_parent; i--) {
            pop_tail(prefix, &val);
            push_head(parents, val);
        }
        pop_tail(prefix, &par_val);

        if (need_swap(par_val, cur_val, parametr)) {
            push_head(parents, par_val);
            k = next_parent;
        } 
        else {
            push_head(parents, cur_val);
            push_tail(prefix, par_val);
            while (pop_tail(prefix, &val)) {
                push_head(parents, val);
            }
            free_deck(prefix);
            return;
        }
    }

    if (need_swap(*root, cur_val, parametr)) {
        push_head(parents, *root);
        *root = cur_val;
    } 
    else {
        push_head(parents, cur_val);
    }

    free_deck(prefix);
}

static void sift_down_parents_rec(int* root, Deck* parents, int parents_size, Deck* leaves, int leaves_size,
                                  Deck* prefix, int cur_pos, int k, int parametr) {
    int total = parents_size + leaves_size;
    int val = 0;

    while (cur_pos < k) {
        pop_head(parents, &val);
        push_tail(prefix, val);
        cur_pos++;
    }

    int k_val = 0;
    pop_head(parents, &k_val);
    int placed_val = *root;
    *root = k_val;

    int left_child = 2 * k;
    int right_child = 2 * k + 1;

    if (left_child > total) {
        push_tail(prefix, placed_val);
        return;
    }

    if (left_child <= parents_size) {
        while (cur_pos + 1 < left_child) {
            pop_head(parents, &val);
            push_tail(prefix, val);
            cur_pos++;
        }

        int l_val = 0;
        int r_val = 0;
        pop_head(parents, &l_val);
        pop_head(parents, &r_val);

        int target_child = left_child;
        int target_val = l_val;
        if (need_swap(l_val, r_val, parametr)) {
            target_child = right_child;
            target_val = r_val;
        }

        if (need_swap(placed_val, target_val, parametr)) {
            push_tail(prefix, target_val);
            if (target_child == left_child) {
                push_head(parents, r_val);
                push_head(parents, placed_val);
            } else {
                push_head(parents, placed_val);
                push_head(parents, l_val);
            }
            sift_down_parents_rec(root, parents, parents_size, leaves, leaves_size, prefix, cur_pos + 1, target_child, parametr);
        } 
        else {
            push_tail(prefix, placed_val);
            push_head(parents, r_val);
            push_head(parents, l_val);
        }
        return;
    }

    int leaf_left = left_child - parents_size;
    Deck* leaf_pref = create_deck();

    for (int i = 1; i < leaf_left; i++) {
        pop_head(leaves, &val);
        push_tail(leaf_pref, val);
    }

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

    if (need_swap(placed_val, target_val, parametr)) {
        push_tail(prefix, target_val);
        if (has_r) {
            if (target_child == left_child) {
                push_head(leaves, r_val);
                push_head(leaves, placed_val);
            } 
            else {
                push_head(leaves, placed_val);
                push_head(leaves, l_val);
            }
        } 
        else {
            push_head(leaves, placed_val);
        }
    } 
    else {
        push_tail(prefix, placed_val);
        if (has_r) {
            push_head(leaves, r_val);
        }
        push_head(leaves, l_val);
    }

    while (pop_tail(leaf_pref, &val)) {
        push_head(leaves, val);
    }
    free_deck(leaf_pref);
}

static void sift_down_branch(int* root, Deck* parents, int parents_size, Deck* leaves, int leaves_size, int k, int parametr) {
    if (parents_size == 0) {
        int leaf_val = 0;
        pop_head(leaves, &leaf_val);
        push_head(leaves, *root);
        *root = leaf_val;
        return;
    }

    Deck* prefix = create_deck();
    sift_down_parents_rec(root, parents, parents_size, leaves, leaves_size, prefix, 1, k, parametr);

    int val = 0;
    while (pop_tail(prefix, &val)) {
        push_head(parents, val);
    }
    free_deck(prefix);
}
