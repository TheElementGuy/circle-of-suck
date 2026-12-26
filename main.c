#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <curl/curl.h>

#include "cosrunner.h"
#include "fetchresults.h"
#include "jsonparser.h"
#include "neocosrunner.h"

#ifdef _WIN32
#include <io.h>
#include <direct.h>
#elif defined(__unix__)
#include <unistd.h>
#include <sys/stat.h>
#endif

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

	rmdir("res");

#ifdef _WIN32
	_mkdir("rsc");
	_mkdir("rsc\\raw");
	_mkdir("rsc\\team");
	_mkdir("rsc\\raw\\dir");
	_mkdir("rsc\\raw\\team");
#elif defined(__unix__)
	mkdir("rsc", 0775);
	mkdir("rsc/raw", 0775);
	mkdir("rsc/team", 0775);
	mkdir("rsc/raw/dir", 0775);
	mkdir("rsc/raw/team", 0775);
#endif

	run_api(team_dict, results, true);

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
#ifdef _WIN32
		Sleep(1000);
#elif defined(__unix)
		sleep(1);
#endif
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
	fprintf(flg, "thread started\n");
	printf("thread started\n");
	while (more_to_do()) {
#ifdef _WIN32
		Sleep(1000);
#elif defined(__unix)
		sleep(1);
#endif
		int choice = find_newest();
		int init_path[JSON_MAX_TEAMS];
		for (int i = 0; i < 3; i++) {
			init_path[i] = catalogue[choice][i];
		}
		neo_add_trees(init_path, 3, team_dict, results, trees, &highscore, &counter, &write_counter);
		catalogue_completion[choice] = true;
		fprintf(flg, "thread finished cycle");
		printf("thread finished cycle\n");
	}
	fprintf(flg, "thread finished\n");
	printf("thread finished\n");
	return NULL;
}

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
	}

	parse_directory(to_pop);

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