#include "neocosrunner.h"

#ifdef _WIN32
#include <io.h>
#elifdef __unix
#include <sys/stat.h>
#endif
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void neo_add_trees(int init_path[JSON_MAX_TEAMS], const int depth, const struct directory* dir, struct match_results* res[JSON_MAX_TEAMS], int write_to[][JSON_MAX_TEAMS], int* hs, unsigned long long int* t_checked_ptr, int* write_counter) {
	const int num_teams = dir->num_teams;
	//ex. for PL, if we have the full 20 teams
	if (num_teams == depth) {
		const int first = init_path[0];
		const int last = init_path[depth - 1];
		//loop through last teams wins
		for (int i = 0; i < res[last]->wins_len; i++) {
			//if we find first, the chain is complete!
			if (first == res[last]->wins[i]) {
#ifdef _WIN32
				mkdir("res");
#elifdef __unix
				mkdir("res", 0775);
#endif
				char fname[400] = "res/result";
				char num[20];
#ifdef _WIN32
				itoa(*write_counter, num, 10);
#elifdef __unix
				snprintf(num, sizeof(num), "%d", *write_counter);
#endif
				strcat(fname, num);
				strcat(fname, ".txt");
				FILE* file_pointer = fopen(fname, "w");
				printf("found valid circle of suck\n");
				FILE* log = fopen("log.txt", "a");
				fprintf(log, "!!!found valid circle of suck!\n");
				for (int j = 0; j < num_teams; j++) {
					write_to[*write_counter][j] = init_path[j];
					char teamn[70];
					team_at(teamn, init_path[j], dir);
					if (j == 0) {
						fprintf(file_pointer, "%s beat\n", teamn);
					} else if (j == num_teams - 1) {
						char ftn[70];
						team_at(ftn, init_path[0], dir);
						fprintf(file_pointer, "%s, who beat...%s!\n", teamn, ftn);
					} else {
						fprintf(file_pointer, "%s, who beat\n", teamn);
					}
				}
				fclose(file_pointer);
				fclose(log);
				(*write_counter)++;
				(*t_checked_ptr)++;
				for (int j = 0; j < depth; j++) {
					write_to[*write_counter][j] = init_path[j];
				}
				if (*t_checked_ptr % COUNTER_INC == 0) {
					printf("%lliM paths checked\n", (*t_checked_ptr) / 1000000);
				}
				return;
			}
		}
		//at this point, we found a chain but not circle, but this counts for depth 20 in above ex.
		if (depth > *hs) {
			*hs = depth;
			FILE* fp = fopen("farthest.txt", "a");
			fprintf(fp, "found new farthest path: %i\n", depth);
			printf("found new farthest path: %i\n", depth);
			fclose(fp);
		}
	} else {
		const int last_child = init_path[depth - 1];
		const int num_children = res[last_child]->wins_len;
		//nowhere to go
		if (num_children == 0) {
			(*t_checked_ptr)++;
			if (depth > *hs) {
				*hs = depth;
				FILE* fp = fopen("farthest.txt", "a");
				fprintf(fp, "found new farthest path: %i\n", depth);
				printf("found new farthest path: %i\n", depth);
				fclose(fp);
			}
			if (*t_checked_ptr % COUNTER_INC == 0) {
				printf("%lliM paths checked\n", (*t_checked_ptr) / 1000000);
			}
			return;
		}
		int children[num_children];
		int k = 0;
		for (int i = 0; i < num_children; i++) {
			const int searching_for = res[last_child]->wins[i];
			bool found = false;
			//check for our next number in the path so far
			for (int j = 0; j < depth; j++) {
				if (init_path[j] == searching_for) {
					found = true;
					break;
				}
			}
			//only add if not found
			if (!found) {
				children[k] = searching_for;
				k++;
			}
		}
		//k counted up for each child added to ctemp2
		const int new_num_children = k;
		if (new_num_children == 0) {
			(*t_checked_ptr)++;
			if (depth > *hs) {
				*hs = depth;
				FILE* fp = fopen("farthest.txt", "a");
				fprintf(fp, "found new farthest path: %i\n", depth);
				printf("found new farthest path: %i\n", depth);
				fclose(fp);
			}
			if (*t_checked_ptr % COUNTER_INC == 0) {
				printf("%lliM paths checked\n", (*t_checked_ptr) / 1000000);
			}
			return;
		}
		//selection sort for ctemp2
		bool switched = true;
		while (switched) {
			switched = false;
			for (int i = 0; i < new_num_children - 1; i++) {
				if (children[i] < children[i + 1]) {
					int ctemp2temp = children[i];
					children[i] = children[i + 1];
					children[i + 1] = ctemp2temp;
					switched = true;
				}
			}
		}
		//for each child, make a tree and run that
		for (int i = 0; i < new_num_children; i++) {
			const int next_child = children[i];
			int next_path[JSON_MAX_TEAMS];
			for (int j = 0; j < depth; j++) {
				next_path[j] = init_path[j];
			}
			next_path[depth] = next_child;
			neo_add_trees(next_path, depth + 1, dir, res, write_to, hs, t_checked_ptr, write_counter);
		}
	}
}
