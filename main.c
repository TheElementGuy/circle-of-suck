#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <curl/curl.h>

#include "cosrunner.h"
#include "fetchresults.h"
#include "jsonparser.h"

#define THREADS 10

int trees[TREES_ALLOCATED][JSON_MAX_TEAMS];

struct directory* team_dict;
struct match_results* results[JSON_MAX_TEAMS];

int catalogue[JSON_MAX_WINS * JSON_MAX_WINS * JSON_MAX_WINS][3];
bool catalogue_completion[JSON_MAX_WINS * JSON_MAX_WINS * JSON_MAX_WINS];

int write_counter = 0;
unsigned long long int counter = 0;

int ccounter = 0;

int highscore = 0;

int total_edges = 0;

int run_api(struct directory* to_pop, struct match_results* to_pop2[JSON_MAX_TEAMS], bool call);

bool more_to_do();
int find_newest();

void* thread1(void* arg);
void* thread2(void* arg);
void* thread3(void* arg);
void* thread4(void* arg);
void* thread5(void* arg);
void* thread6(void* arg);
void* thread7(void* arg);
void* thread8(void* arg);
void* thread9(void* arg);
void* thread10(void* arg);

void* thread_start(void* arg);

int main(void) {

	printf("Circle of suck beginning...\n");

	team_dict = malloc(sizeof(*team_dict));

	for (int i = 0; i < JSON_MAX_TEAMS; i++) {
		team_dict->teams[i] = malloc(JSON_MAX_TEAM_NAME_LENGTH * sizeof(char));
		team_dict->leagues[i] = malloc(JSON_MAX_LEAGUE_NAME_LENGTH * sizeof(char));
		results[i] = malloc(sizeof(struct match_results));
	}

	printf("Locating latest data from API...\n");

	run_api(team_dict, results, false);

	printf("Loading complete.\n");

	FILE* ffarthest = fopen("farthest.txt", "w");
	fprintf(ffarthest, "");
	fclose(ffarthest);

	for (int i = 0; i < JSON_MAX_WINS * JSON_MAX_WINS * JSON_MAX_WINS; i++) {
		catalogue_completion[i] = false;
	}

	int first = 0;

	int nexts[JSON_MAX_WINS];

	for (int i = 0; i < results[first]->wins_len; i++) {
		nexts[i] = results[first]->wins[i];
	}

	for (int i = 0; i < results[first]->wins_len; i++) {
		for (int j = 0; j < results[nexts[i]]->wins_len; j++) {
			int second = nexts[i];
			int third = results[nexts[i]]->wins[j];
			catalogue[ccounter][0] = first;
			catalogue[ccounter][1] = second;
			catalogue[ccounter][2] = third;
			ccounter++;
		}
	}

	for (int i = 0; i < team_dict->num_teams; i++) {
		total_edges += results[i]->wins_len;
	}

	printf("Total nodes: %i Total edges: %i Total initial paths: %i\n", team_dict->num_teams, total_edges, ccounter);

	printf("Initializing search...\n");

	pthread_t threads[10];

	for (int i = 0; i < THREADS; i++) {
		pthread_create((threads + i), NULL, thread_start, NULL);
	}

	for (int i = 0; i < THREADS; i++) {
		pthread_join(threads[i], NULL);
	}

	printf("Search finished!\n");

	if (write_counter > 0) {
		printf("!!!Found: %i trees.", write_counter);
	} else {
		printf("No circle of suck found. :( Try again next week.");
	}

	for (int i = 0; i < JSON_MAX_TEAMS; i++) {
		free(team_dict->teams[i]);
		free(team_dict->leagues[i]);
	}

	free(team_dict);

}

bool more_to_do() {
	for (int i = 0; i < ccounter; i++) {
		if (!catalogue_completion[i]) {
			return true;
		};
	}
	return false;
}

void* thread_start(void* arg) {
	FILE* flg = fopen("log.txt", "a");
	Sleep(1000);
	fprintf(flg, "thread started\n");
	printf("thread started\n");
	while (more_to_do()) {
		Sleep(1000);
		int choice = find_newest();
		int init_path[JSON_MAX_TEAMS];
		for (int i = 0; i < 3; i++) {
			init_path[i] = catalogue[choice][i];
		}
		add_trees(results[init_path[1]]->wins, results[init_path[1]]->wins_len, 3, init_path, trees, &write_counter, &counter, team_dict, results, &highscore);
		catalogue_completion[choice] = true;
		fprintf(flg, "thread finished cycle");
		printf("thread finished cycle\n");
	}
	fprintf(flg, "thread finished\n");
	printf("thread finished\n");
	return NULL;
}

/*
void* thread(void* arg) {
	add_trees(results[init_path1[1]]->wins, results[init_path1[1]]->wins_len, 1, init_path1, trees, &write_counter, &counter, team_dict, results, &highscore);
	return NULL;
}

void* thread2(void* arg) {
	add_trees(results[init_path2[1]]->wins, results[init_path2[1]]->wins_len, 1, init_path2, trees, &write_counter, &counter, team_dict, results, &highscore);
	return NULL;
}

void* thread3(void* arg) {
	add_trees(results[init_path3[1]]->wins, results[init_path3[1]]->wins_len, 1, init_path3, trees, &write_counter, &counter, team_dict, results, &highscore);
	return NULL;
}

void* thread4(void* arg) {
	add_trees(results[init_path4[1]]->wins, results[init_path4[1]]->wins_len, 1, init_path4, trees, &write_counter, &counter, team_dict, results, &highscore);
	return NULL;
}

void* thread5(void* arg) {
	add_trees(results[init_path5[1]]->wins, results[init_path5[1]]->wins_len, 1, init_path5, trees, &write_counter, &counter, team_dict, results, &highscore);
	return NULL;
}

void* thread6(void* arg) {
	add_trees(results[init_path6[1]]->wins, results[init_path6[1]]->wins_len, 1, init_path6, trees, &write_counter, &counter, team_dict, results, &highscore);
	return NULL;
}

void* thread7(void* arg) {
	add_trees(results[init_path7[1]]->wins, results[init_path7[1]]->wins_len, 1, init_path7, trees, &write_counter, &counter, team_dict, results, &highscore);
	return NULL;
}

void* thread8(void* arg) {
	add_trees(results[init_path8[1]]->wins, results[init_path8[1]]->wins_len, 1, init_path8, trees, &write_counter, &counter, team_dict, results, &highscore);
	return NULL;
}

void* thread9(void* arg) {
	add_trees(results[init_path9[1]]->wins, results[init_path9[1]]->wins_len, 1, init_path9, trees, &write_counter, &counter, team_dict, results, &highscore);
	return NULL;
}

void* thread10(void* arg) {
	add_trees(results[init_path10[1]]->wins, results[init_path10[1]]->wins_len, 1, init_path10, trees, &write_counter, &counter, team_dict, results, &highscore);
	return NULL;
}
*/

int find_newest() {
	int i = 0;
	for (int j = 0; j < ccounter; j++) {
		if (!catalogue_completion[j]) {
			return i;
		}
		i++;
	}
	return -1;
}

int run_api(struct directory* to_pop, struct match_results* to_pop2[JSON_MAX_TEAMS], bool call) {
	if (call) {
		populate_directory(PREM);
		populate_directory(EFL_CHMP);
		populate_directory(EFL_L1);
		populate_directory(EFL_L2);

		populate_directory_cup(EFL_CUP);
		populate_directory_cup(FA_CUP);

		generate_directory(to_pop);
	} else {
		parse_directory(to_pop);
	}

	for (int i = 0; i < to_pop->num_teams; i++) {
		if (call) {
			fetch_results_for_team(to_pop->teams[i], to_pop->leagues[i]);
			fetch_cup_results_for_team(to_pop->teams[i], EFL_CUP);
			fetch_cup_results_for_team(to_pop->teams[i], FA_CUP);
		}
		parse_results_for_team(to_pop2[i], to_pop->teams[i], to_pop);
		parse_cup_results_for_team(to_pop2[i], to_pop->teams[i], to_pop, EFL_CUP);
		parse_cup_results_for_team(to_pop2[i], to_pop->teams[i], to_pop, FA_CUP);
	}

	return 0;
}