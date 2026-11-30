#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#include "cosrunner.h"
#include "fetchresults.h"
#include "jsonparser.h"

int init_path1[JSON_MAX_TEAMS];
int init_path2[JSON_MAX_TEAMS];
int init_path3[JSON_MAX_TEAMS];
int init_path4[JSON_MAX_TEAMS];
int init_path5[JSON_MAX_TEAMS];
int init_path6[JSON_MAX_TEAMS];
int init_path7[JSON_MAX_TEAMS];
int init_path8[JSON_MAX_TEAMS];
int init_path9[JSON_MAX_TEAMS];
int init_path10[JSON_MAX_TEAMS];

int trees[TREES_ALLOCATED][JSON_MAX_TEAMS];

struct directory* team_dict;
struct match_results* results[JSON_MAX_TEAMS];

int write_counter = 0;
unsigned long long int counter = 0;

int highscore = 0;

int total_edges = 0;

int run_api(struct directory* to_pop, struct match_results* to_pop2[JSON_MAX_TEAMS], bool call);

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

	init_path1[0] = 1;
	init_path1[1] = 6;
	init_path2[0] = 1;
	init_path2[1] = 2;
	init_path3[0] = 1;
	init_path3[1] = 5;
	init_path4[0] = 1;
	init_path4[1] = 18;
	init_path5[0] = 1;
	init_path5[1] = 12;
	init_path6[0] = 1;
	init_path6[1] = 17;
	init_path7[0] = 1;
	init_path7[1] = 8;
	init_path8[0] = 1;
	init_path8[1] = 13;
	init_path9[0] = 1;
	init_path9[1] = 10;
	init_path10[0] = 1;
	init_path10[1] = 11;

	for (int i = 0; i < team_dict->num_teams; i++) {
		total_edges += results[i]->wins_len;
	}

	printf("Total nodes: %i Total edges: %i\n", team_dict->num_teams, total_edges);

	printf("Initializing search...\n");

	pthread_t pthread1;
	pthread_t pthread2;
	pthread_t pthread3;
	pthread_t pthread4;
	pthread_t pthread5;
	pthread_t pthread6;
	pthread_t pthread7;
	pthread_t pthread8;
	pthread_t pthread9;
	pthread_t pthread10;

	pthread_create(&pthread1, NULL, thread1, NULL);
	pthread_join(pthread1, NULL);

	pthread_create(&pthread2, NULL, thread2, NULL);
	pthread_join(pthread2, NULL);

	pthread_create(&pthread3, NULL, thread3, NULL);
	pthread_join(pthread3, NULL);

	pthread_create(&pthread4, NULL, thread4, NULL);
	pthread_join(pthread4, NULL);

	pthread_create(&pthread5, NULL, thread5, NULL);
	pthread_join(pthread5, NULL);

	pthread_create(&pthread6, NULL, thread6, NULL);
	pthread_join(pthread6, NULL);

	pthread_create(&pthread7, NULL, thread7, NULL);
	pthread_join(pthread7, NULL);

	pthread_create(&pthread8, NULL, thread8, NULL);
	pthread_join(pthread8, NULL);

	pthread_create(&pthread9, NULL, thread9, NULL);
	pthread_join(pthread9, NULL);

	pthread_create(&pthread10, NULL, thread10, NULL);
	pthread_join(pthread10, NULL);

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

void* thread1(void* arg) {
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