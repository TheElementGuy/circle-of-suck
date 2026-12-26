#ifndef CIRCLE_OF_SUCK_NEOCOSRUNNER_H
#define CIRCLE_OF_SUCK_NEOCOSRUNNER_H
#include "jsonparser.h"

#define COUNTER_INC 100000000

void neo_add_trees(int init_path[JSON_MAX_TEAMS], int depth, const struct directory* dir, struct match_results* res[JSON_MAX_TEAMS], int write_to[][JSON_MAX_TEAMS], int* hs, unsigned long long int* t_checked_ptr, int* write_counter);

#endif //CIRCLE_OF_SUCK_NEOCOSRUNNER_H