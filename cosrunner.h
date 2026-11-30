#ifndef CIRCLE_OF_SUCK_COSRUNNER_H
#define CIRCLE_OF_SUCK_COSRUNNER_H

#define TREES_ALLOCATED 1000

#include "jsonparser.h"
#include <stdbool.h>

#include "cosrunner.h"
#include "jsonparser.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void add_trees(const int children[JSON_MAX_WINS], int init_num_children, int depth, int curr_path[JSON_MAX_WINS], int write_to[][JSON_MAX_TEAMS], int* write_counter, unsigned long long int* t_checked_ptr, struct directory* dir, struct match_results* res[], int* hs);

int prune(int* children, int children_size, int* pool, int pool_size);

bool verify_tree(const int tree[], struct match_results* res[], struct directory* dir);

#endif //CIRCLE_OF_SUCK_COSRUNNER_H
