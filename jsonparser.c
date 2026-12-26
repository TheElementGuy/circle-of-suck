#include "jsonparser.h"

#ifdef _WIN32
#include <io.h>
#elif defined(__unix)
#include <sys/stat.h>
#endif
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <cjson/cJSON.h>

void generate_directory(struct directory* to_fill) {

	char leagues[40][40];
	int num_leagues = 0;
	int i = 0;

	char* buffer = NULL;
	size_t len = 0;

	char fip_fn[400] = "rsc/ldirectory.txt";

	FILE* fip = fopen(fip_fn, "rb");

	FILE* fout = fopen("rsc/directory.txt", "w");

	if (fip) {
		fseek(fip, 0, SEEK_END);
		len = ftell(fip);
		fseek(fip, 0, SEEK_SET);
		buffer = malloc(len);
		fread(buffer, 1, len, fip);
		fclose(fip);
	}

	char contents[len + 1];
	strncpy(contents, buffer, len);
	contents[len] = '\0';

	int l = 0; //line
	int m = 0; //name
	for (int k = 0; k < len; k++) {
		char read = contents[k];
		if (read == ';' && read) {
			leagues[l][m] = '\0';
			num_leagues++;
			l++;
			m = 0;
		} else {
			leagues[l][m] = read;
			m++;
		}
	}

	for (int j = 0; j < num_leagues; j++) {

		char league_n[40];

		strcpy(league_n, leagues[j]);

		char* abuf = NULL;
		size_t alen = 0;

		char fkp_fn[400] = "rsc/raw/dir/";
		strcat(fkp_fn, league_n);
		strcat(fkp_fn, ".txt");

		FILE* fkp = fopen(fkp_fn, "rb");

		if (fkp) {
			fseek(fkp, 0, SEEK_END);
			alen = ftell(fkp);
			fseek(fkp, 0, SEEK_SET);
			abuf = malloc(alen);
			fread(abuf, 1, alen, fkp);
			fclose(fkp);
		}

		char acontents[alen + 1];
		strncpy(acontents, abuf, alen);
		acontents[alen] = '\0';

		cJSON* teams = cJSON_Parse(acontents);
		cJSON* team = NULL;

		cJSON_ArrayForEach(team, teams) {
			cJSON* slug = cJSON_GetObjectItemCaseSensitive(team, "team_id");
			if (cJSON_IsString(slug)) {
				fprintf(fout, "%s;%s;\n", slug->valuestring, league_n);
			}
			i++;
		}
	}

	fclose(fout);

	parse_directory(to_fill);

}

void parse_directory(struct directory* to_fill) {

	char teams[JSON_MAX_TEAMS][JSON_MAX_TEAM_NAME_LENGTH];

	char* buffer = NULL;
	size_t len = 0;

	char fip_fn[JSON_MAX_TEAMS] = "rsc/directory.txt";

	FILE* fip = fopen(fip_fn, "rb");

	if (fip) {
		fseek(fip, 0, SEEK_END);
		len = ftell(fip);
		fseek(fip, 0, SEEK_SET);
		buffer = malloc(len);
		fread(buffer, 1, len, fip);
		fclose(fip);
	}

	char contents[len + 1];
	strncpy(contents, buffer, len);
	contents[len] = '\0';

	int j = 0;
	int l = 0;
	int n_teams = 0;
	char lineholder[40];
	for (int i = 0; i < len; i++) {
		char nextc = contents[i];
		if (nextc == '\r') {
			continue;
		}
		if (nextc == '\n') {
			lineholder[l] = '\0';
			fill_to(to_fill, lineholder, n_teams);
			n_teams++;
			l = 0;
		} else {
			lineholder[l] = nextc;
			l++;
		}
	}

	to_fill->num_teams = n_teams;

}

void team_at(char* write_to, int id, struct directory* dict) {
	strcpy(write_to, dict->teams[id]);
}

int id_of(char* name, struct directory* dict) {
	int id = -1;
	for (int i = 0; i < dict->num_teams; i++) {
		if (strcmp(name, dict->teams[i]) == 0) {
			id = i;
		}
	}
	return id;
}

void parse_results_for_team(struct match_results* to_fill, char* name, struct directory* dict) {

	char fn[400] = "rsc/team/";
	strcat(fn, name);
	strcat(fn, ".txt");

	FILE* fout = fopen(fn, "w");

	int id = id_of(name, dict);
	int wins = 0;
	int wins_arr[100];

	char team_n[40];

	strcpy(team_n, name);

	char* abuf = NULL;
	size_t alen = 0;

	char fkp_fn[400] = "rsc/raw/team/";
	strcat(fkp_fn, team_n);
	strcat(fkp_fn, ".txt");

	FILE* fkp = fopen(fkp_fn, "rb");

	if (fkp) {
		fseek(fkp, 0, SEEK_END);
		alen = ftell(fkp);
		fseek(fkp, 0, SEEK_SET);
		abuf = malloc(alen);
		fread(abuf, 1, alen, fkp);
		fclose(fkp);
	}

	char acontents[alen + 1];
	strncpy(acontents, abuf, alen);
	acontents[alen] = '\0';

	cJSON* matches = cJSON_Parse(acontents);
	cJSON* match = NULL;

	int i = 0;
	cJSON_ArrayForEach(match, matches) {
		cJSON* result = cJSON_GetObjectItemCaseSensitive(match, "winner");
		if (cJSON_IsString(result)) {
			if (strcmp(result->valuestring, name) == 0) {
				wins++;
				cJSON* h = cJSON_GetObjectItemCaseSensitive(match, "home_team");
				cJSON* a = cJSON_GetObjectItemCaseSensitive(match, "away_team");
				cJSON* hid = cJSON_GetObjectItemCaseSensitive(h, "team_id");
				cJSON* aid = cJSON_GetObjectItemCaseSensitive(a, "team_id");
				if (strcmp(result->valuestring, hid->valuestring) == 0) {
					fprintf(fout, "%s\n", aid->valuestring);
					to_fill->wins[i++] = id_of(aid->valuestring, dict);
				} else {
					fprintf(fout, "%s\n", hid->valuestring);
					to_fill->wins[i++] = id_of(hid->valuestring, dict);
				}
			}
		}
	}

	to_fill->team_id = id;
	to_fill->wins_len = wins;

}

void parse_cup_results_for_team(struct match_results* to_fill, char* name, struct directory* dict, char* cup) {

	char fn[400] = "rsc/team/";
	strcat(fn, name);
	strcat(fn, ".txt");

	FILE* fout = fopen(fn, "w");

	int id = id_of(name, dict);
	int wins = to_fill->wins_len;
	int wins_arr[100];

	char team_n[40];

	strcpy(team_n, name);

	char* abuf = NULL;
	size_t alen = 0;

#ifdef _WIN32
	char foln[400] = "rsc\\raw_";
#elifdef __unix
	char foln[400] = "rsc/raw_";
#endif
	strcat(foln, cup);

#ifdef _WIN32
	mkdir(foln);
#elif defined(__unix)
	mkdir(foln, 0775);
#endif

	char sfoln[400];
	strcpy(sfoln, foln);
#ifdef _WIN32
	strcat(sfoln, "\\dir");
	mkdir(sfoln);
#elif defined(__unix)
	strcat(sfoln, "/dir");
	mkdir(sfoln, 0775);
#endif
	strcpy(sfoln, foln);
#ifdef _WIN32
	strcat(sfoln, "\\team");
	mkdir(sfoln);
#elif defined(__unix)
	strcat(sfoln, "/team");
	mkdir(sfoln, 0775);
#endif

	char fkp_fn[400] = "rsc/raw_";
	strcat(fkp_fn, cup);
	strcat(fkp_fn, "/team/");
	strcat(fkp_fn, team_n);
	strcat(fkp_fn, ".txt");

	FILE* fkp = fopen(fkp_fn, "rb");

	if (fkp) {
		fseek(fkp, 0, SEEK_END);
		alen = ftell(fkp);
		fseek(fkp, 0, SEEK_SET);
		abuf = malloc(alen);
		fread(abuf, 1, alen, fkp);
		fclose(fkp);
	}

	char acontents[alen + 1];
	strncpy(acontents, abuf, alen);
	acontents[alen] = '\0';

	cJSON* matches = cJSON_Parse(acontents);
	cJSON* match = NULL;

	int i = wins;
	cJSON_ArrayForEach(match, matches) {
		cJSON* result = cJSON_GetObjectItemCaseSensitive(match, "winner");
		if (cJSON_IsString(result)) {
			if (strcmp(result->valuestring, name) == 0) {
				wins++;
				cJSON* h = cJSON_GetObjectItemCaseSensitive(match, "home_team");
				cJSON* a = cJSON_GetObjectItemCaseSensitive(match, "away_team");
				cJSON* hid = cJSON_GetObjectItemCaseSensitive(h, "team_id");
				cJSON* aid = cJSON_GetObjectItemCaseSensitive(a, "team_id");
				int to_add = 0;
				bool will_add = true;
				if (strcmp(result->valuestring, hid->valuestring) == 0) {
					to_add = id_of(aid->valuestring, dict);
				} else {
					to_add = id_of(hid->valuestring, dict);
				}
				for (int j = 0; j < wins - 1; j++) {
					if (to_add == to_fill->wins[j]) {
						will_add = false;
					}
				}
				if (will_add && to_add >= 0) {
					to_fill->wins[i++] = to_add;
				} else {
					wins--;
				}
			}
		}
	}

	to_fill->wins_len = wins;

	for (int j = 0; j < wins; j++) {
		char writes[JSON_MAX_TEAM_NAME_LENGTH];
		team_at(writes, to_fill->wins[j], dict);
		fprintf(fout, "%s\n", writes);
	}

}

void parse_results_for_team_id(struct match_results* to_fill, const int id, struct directory* dict) {
	char team_name[40];
	team_at(team_name, id, dict);
	return parse_results_for_team(to_fill, team_name, dict);
}

void fill_to(struct directory* to_fill, const char* line, int index) {
	char* sc = strchr(line, ';');
	int fidx = (int) (sc - line);
	strncpy(to_fill->teams[index], line, fidx);
	to_fill->teams[index][fidx] = '\0';
	char* fin = strrchr(line, ';');
	int ffidx = (int) (fin - sc);
	strncpy(to_fill->leagues[index], sc, ffidx);
	to_fill->leagues[index][ffidx] = '\0';
}

void pretty_team_at(char* write_to, int id, struct directory* dict) {
	team_at(write_to, id, dict);
}