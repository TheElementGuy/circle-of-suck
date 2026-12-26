#include "cosrunner.h"

#ifdef _WIN32
#include <io.h>
#elifdef __unix
#include <sys/stat.h>
#endif

#include "jsonparser.h"

#include <stdio.h>

void add_trees(int depth, int curr_path[JSON_MAX_WINS], int write_to[][JSON_MAX_TEAMS], int* write_counter, unsigned long long int* t_checked_ptr, struct directory* dir, struct match_results* res[], int* hs) {

	int last_child = curr_path[depth - 1];
	int init_num_children = res[last_child]->wins_len;
	int children[JSON_MAX_WINS];
	for (int i = 0; i < init_num_children; i++) {
		children[i] = res[last_child]->wins[i];
	}

	int num_teams = dir->num_teams;

	int pruned_children[init_num_children];
	for (int i = 0; i < init_num_children; i++) {
		pruned_children[i] = children[i];
	}
	const int num_children = prune(pruned_children, init_num_children, curr_path, depth);

	if (num_children == 0) {
		(*t_checked_ptr)++;
		if (*t_checked_ptr % 10000000 == 0) {
			printf("%lliM trees checked\n", *t_checked_ptr / 1000000);
		}
		if (depth == num_teams) {
			if (verify_tree(curr_path, res, dir)) {
				//fprintf(file_pointer, "found valid circle of suck: %s\n", curr_path);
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
				for (int i = 0; i < depth; i++) {
					char top[JSON_MAX_TEAM_NAME_LENGTH];
					team_at(top, curr_path[i], dir);
					printf("%s\n", top);
				}
				FILE* log = fopen("log.txt", "a");
				fprintf(log, "!!!found valid circle of suck!\n");
				for (int i = 0; i < num_teams + 1; i++) {
					write_to[*write_counter][i] = curr_path[i];
					char teamn[70];
					team_at(teamn, curr_path[i], dir);
					if (i == 0) {
						fprintf(file_pointer, "%s beat\n", teamn);
					} else if (i == num_teams) {
						char ftn[70];
						team_at(ftn, curr_path[0], dir);
						fprintf(file_pointer, "%s, who beat...%s!\n", teamn, ftn);
					} else {
						fprintf(file_pointer, "%s, who beat\n", teamn);
					}
				}
				(*write_counter)++;
				fclose(file_pointer);
				fclose(log);
			} else {
				//printf("found invalid circle of suck\n");
			}
		}
		else {
			//fprintf(file_pointer, "final run: %s depth: %i\n", curr_path, depth);
			if (depth > *hs) {
				*hs = depth;
				FILE* fp = fopen("farthest.txt", "a");
				fprintf(fp, "found new farthest path: %i\n", depth);
				printf("found new farthest path: %i\n", depth);
				fclose(fp);
			}
		}
		return;
	}
	int (* to_add)[JSON_MAX_TEAMS] = write_to;
	for (int i = 0; i < num_children; i++) {
		int next_call[num_teams + 1];
		for (int j = 0; j < depth; j++) {
			next_call[j] = curr_path[j];
		}
		int next_child = pruned_children[i];
		next_call[depth] = next_child;
		next_call[depth + 1] = '\0';
		add_trees(depth + 1, next_call, to_add, write_counter, t_checked_ptr, dir, res, hs);
	}
}

int prune(int* children, int children_size, int* pool, int pool_size) {
	int new_children[children_size];
	int counter = 0;
	for (int i = 0; i < children_size; i++) {
		const int candidate = children[i];
		bool going_in = true;
		for (int j = 0; j < pool_size; j++) {
			if (pool[j] == candidate) {
				going_in = false;
			}
		}
		if (going_in) {
			new_children[counter] = candidate;
			counter++;
		}
	}
	for (int i = 0; i < counter; i++) {
		children[i] = new_children[i];
	}
	int sorted_children[counter];
	for (int i = 0; i < counter; i++) {
		sorted_children[i] = children[i];
	}
	bool switched = true;
	while (switched) {
		switched = false;
		for (int i = 0; i < counter - 1; i++) {
			if (sorted_children[i] > sorted_children[i + 1]) {
				int temp = sorted_children[i];
				sorted_children[i] = sorted_children[i + 1];
				sorted_children[i + 1] = temp;
				switched = true;
			}
		}
	}
	for (int i = 0; i < counter; i++) {
		children[i] = sorted_children[i];
	}
	return counter;
}

bool verify_tree(const int tree[], struct match_results* res[], struct directory* dir) {
	//check all teams should follow each other
	for (int i = 0; i < dir->num_teams - 1; i++) {
		int first_team = tree[i];
		int second_team = tree[i + 1];
		bool found = false;
		//search for second team in first team's win list
		for (int j = 0; j < res[first_team]->wins_len; j++) {
			if (res[first_team]->wins[j] == second_team) {
				found = true;
			}
		}
		if (!found) {
			return false;
		}
	}
	//check last -> first
	bool found_fl = false;
	for (int i = 0; i < res[dir->num_teams - 1]->wins_len; i++) {
		if (res[dir->num_teams - 1]->wins[i] == tree[0]) {
			found_fl = true;
		}
	}
	if (!found_fl) {
		return false;
	}
	return true;
}

/*
int find_result(struct directory* dir, struct match_results* res[], bool find_all) {

	printf("Looking for trees...");

	long long int trees_checked = 0;

	int num_found = 0;
	int num_teams = dir->num_teams;

	int last_choice[num_teams] = {};
	int curr_depth = num_teams - 1;
	int curr_tree[num_teams];

	//set last choice to zero for all "last choices"
	for (int i = 0; i < num_teams; i++) {
		last_choice[i] = 0;
		curr_tree[i] = 0;
	}

	//check boundary condition
	while (last_choice[0] <= res[0]->wins_len) {
		for (int i = 0; i < num_teams; i++) {
			//make copy of wins so we can prune
			int orig_wins_n = res[curr_tree[i]]->wins_len;
			int rem_wins[orig_wins_n];
			for (int j = 0; j < orig_wins_n; j++) {
				rem_wins[j] = res[curr_tree[i]]->wins[j];
			}
			//prune
			int fin_wins_n = orig_wins_n;
			for (int j = 0; j < i; j++) {
				for (int k = 0; k < orig_wins_n; k++) {
					if (curr_tree[j] == rem_wins[k]) {
						//if found, set that element to the last one and lower final wins
						rem_wins[k] = rem_wins[--fin_wins_n];
					}
				}
			}
			if (fin_wins_n > 0) {
				//set as "last choice" child of prev team
				curr_tree[i] = rem_wins[last_choice[i]];
			}
			if (verify_tree(curr_tree, res, dir)) {
				printf("FOUND VALID CIRCLE OF SUCK!\n");
				num_found++;
				char fname[40] = "cos-";
				char num_name[10];
				itoa(num_found, num_name, 10);
				strcat(fname, num_name);
				strcat(fname, ".txt");

				FILE* fout_fin = fopen(fname, "w");
				for (int i = 0; i < num_teams; i++) {
					char teamname[JSON_MAX_TEAM_NAME_LENGTH];
					team_at(teamname, curr_tree[i], dir);
					fprintf(fout_fin, "%s ->\n", teamname);
				}
				if (!find_all) {
					return 1;
				}
			}
		}
		for (int ind = curr_depth; ind >= 0; ind--) {
			int orig_wins_n = res[curr_tree[ind]]->wins_len;
			int rem_wins[orig_wins_n];
			for (int j = 0; j < orig_wins_n; j++) {
				rem_wins[j] = res[curr_tree[ind]]->wins[j];
			}
			//prune
			int fin_wins_n = orig_wins_n;
			for (int j = 0; j < ind + 1; j++) {
				for (int k = 0; k < orig_wins_n; k++) {
					if (curr_tree[j] == rem_wins[k]) {
						//if found, set that element to the last one and lower final wins
						rem_wins[k] = rem_wins[--fin_wins_n];
					}
				}
			}
			last_choice[ind]++;
			if (last_choice[ind] < fin_wins_n) {
				break;
			}
			//now check for down below
			do {
				ind--;
				if (ind < 0) {
					break;
				}
				orig_wins_n = res[curr_tree[ind]]->wins_len;
				rem_wins[orig_wins_n];
				for (int j = 0; j < orig_wins_n; j++) {
					rem_wins[j] = res[curr_tree[ind]]->wins[j];
				}
				//prune
				fin_wins_n = orig_wins_n;
				for (int j = 0; j < ind + 1; j++) {
					for (int k = 0; k < orig_wins_n; k++) {
						if (curr_tree[j] == rem_wins[k]) {
							//if found, set that element to the last one and lower final wins
							rem_wins[k] = rem_wins[--fin_wins_n];
						}
					}
				}
			} while (last_choice[ind] < fin_wins_n);
			ind++;
			//we just overflowed on ind, now must zero this and all above
			for (int i = curr_depth - ind; i < curr_depth; i++) {
				last_choice[i] = 0;
			}
		}
		trees_checked++;
		if (trees_checked % 1000000 == 0) {
			printf("%lliM trees checked", trees_checked / 1000000);
		}
	}

	return num_found;
}

bool verify_tree(const int tree[], struct match_results* res[], struct directory* dir) {
	bool verified = true;
	//check all teams should follow each other
	for (int i = 0; i < dir->num_teams - 1; i++) {
		int first_team = tree[i];
		int second_team = tree[i + 1];
		bool found = false;
		for (int j = 0; j < res[first_team]->wins_len; j++) {
			if (res[first_team]->wins[j] == second_team) {
				found = true;
			}
		}
		verified = found;
	}
	//check last -> first
	bool found_fl = false;
	for (int i = 0; i < res[dir->num_teams]->wins_len; i++) {
		if (res[dir->num_teams]->wins[i] == tree[0]) {
			found_fl = true;
		}
	}
	verified = found_fl;
	//verify all teams are in it
	for (int searching_for = 0; searching_for < dir->num_teams; searching_for++) {
		bool found = false;
		for (int i = 0; i < dir->num_teams; i++) {
			if (tree[i] == searching_for) {
				found = true;
			}
		}
		verified = found;
	}
	return verified;
}*/