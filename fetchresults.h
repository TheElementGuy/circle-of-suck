#ifndef CIRCLE_OF_SUCK_FETCHRESULTS_H
#define CIRCLE_OF_SUCK_FETCHRESULTS_H

#define PREM "epl"
#define EFL_CHMP "championship"
#define EFL_L1 "leagueone"
#define EFL_L2 "leaguetwo"

#define EFL_CUP "eflcup"
#define FA_CUP "facup"

#define API_HEADER "X-Api-Key: "

int fetch_results_for_team(const char* team, const char* league);

int fetch_cup_results_for_team(const char* team, const char* cup);

int fetch_results_for_team_by_index(int team_indx);

int populate_directory(const char* league);

int populate_directory_cup(const char* cup);

#endif //CIRCLE_OF_SUCK_FETCHRESULTS_H
