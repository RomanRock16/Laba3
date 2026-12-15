#ifndef GRAPH_H
#define GRAPH_H
#include "Deck.h"
#include "Sort.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int generate_test_files(int* sizes, int count);
int run_benchmarks(int* sizes, int count, char* csv_filename);

#endif