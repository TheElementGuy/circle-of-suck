#ifndef CIRCLE_OF_SUCK_JSONPARSER_H
#define CIRCLE_OF_SUCK_JSONPARSER_H

#define JSON_MAX_TEAMS 400
#define JSON_MAX_TEAM_NAME_LENGTH 40
#define JSON_MAX_WINS 100
#define JSON_MAX_LEAGUE_NAME_LENGTH 10

struct match_results {
	int team_id;
	int wins_len;
	int wins[JSON_MAX_WINS];
};

struct directory {
	int num_teams;
	char* teams[JSON_MAX_TEAMS];
	char* leagues[JSON_MAX_TEAMS];
};

void team_at(char* write_to, int id, struct directory* dict);

void pretty_team_at(char* write_to, int id, struct directory* dict);

int id_of(char* name, struct directory* dict);

void generate_directory(struct directory* to_fill);

void parse_directory(struct directory* to_fill);

void parse_results_for_team(struct match_results* to_fill, char* name, struct directory* dict);

void parse_cup_results_for_team(struct match_results* to_fill, char* name, struct directory* dict, char* cup);

void parse_results_for_team_id(struct match_results* to_fill, int id, struct directory* dict);

void fill_to(struct directory* to_fill, const char* line, int index);

#endif //CIRCLE_OF_SUCK_JSONPARSER_H