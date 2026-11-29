#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include <conio.h>
#include <zip.h>

#define TREES_ALLOCATED 5000
#define COUNTER_INCREMENT 10000000

#define TOT 84
#define ARS 82
#define BHA 66
#define MCI 67
#define LIV 76
#define BOU 79
#define BRE 90
#define LEE 69
#define CHE 85
#define EVE 68
#define HUL 72
#define AVL 65
#define NEW 87
#define COV 86
#define FUL 70
#define IPS 73
#define NFO 78
#define SUN 83
#define MUN 77
#define CRY 89

#define BIR 90
#define BBR 91
#define BOL 92
#define BRI 93
#define BUR 94
#define CAR 95
#define CHL 96
#define DER 97
#define LIN 98
#define MID 99
#define MIL 100
#define NOR 101
#define PTS 102
#define PNE 103
#define QPR 104
#define SHU 105
#define SOU 106
#define STO 107
#define SWA 108
#define WAT 109
#define WBA 110
#define WHU 111
#define WOL 112
#define WRE 113

#define NUM_TEAMS 44

static unsigned char tot_wins[] = {CHE, COV, IPS, CRY, CHL};
static unsigned char ars_wins[] = {COV, AVL, CHE, SUN, LEE, NFO, EVE, LIV, HUL, IPS};
static unsigned char bha_wins[] = {AVL, COV, ARS, SUN, CRY, MCI, BRE};
static unsigned char mci_wins[] = {BOU, CRY, COV, MUN, SUN, LIV, IPS, BHA};
static unsigned char liv_wins[] = {IPS, BOU, BRE, BHA, CRY, MUN, CHE};
static unsigned char bou_wins[] = {SUN, MUN, LEE, IPS, NFO, AVL, LIN};
static unsigned char bre_wins[] = {TOT, CHE, NFO, EVE, BIR};
static unsigned char lee_wins[] = {NFO, NEW, TOT, CHE};
static unsigned char che_wins[] = {FUL, BHA, BOU, EVE, MUN, LEE};
static unsigned char eve_wins[] = {CRY, IPS, NEW, COV, WOL, PNE};
static unsigned char hul_wins[] = {MUN, COV, BHA, STO};
static unsigned char avl_wins[] = {TOT, NEW, MCI, COV};
static unsigned char new_wins[] = {TOT, HUL, CRY, MIL, WBA};
static unsigned char cov_wins[] = {NFO, NEW, SUN, CRY};
static unsigned char ful_wins[] = {HUL, COV, WHU};
static unsigned char ips_wins[] = {SUN, CRY, FUL};
static unsigned char nfo_wins[] = {AVL, MCI};
static unsigned char sun_wins[] = {FUL, CHE, BRE, HUL};
static unsigned char mun_wins[] = {IPS};
static unsigned char cry_wins[] = {NFO, FUL, MID};

static unsigned char bir_wins[] = {WRE, DER, WBA, PNE, QPR, LIN, MIL, SWA, BUR};
static unsigned char bbr_wins[] = {MID, MIL, CAR, BRI, WRE, WHU, WAT};
static unsigned char bol_wins[] = {PNE, CAR, NOR, WOL, CHL};
static unsigned char bri_wins[] = {PTS, PNE, BUR, WAT, BOL};
static unsigned char bur_wins[] = {WAT};
static unsigned char car_wins[] = {CHL, WAT, BIR, BUR};
static unsigned char chl_wins[] = {DER, WHU, PNE, SHU, LIN};
static unsigned char der_wins[] = {PTS, BOL};
static unsigned char lin_wins[] = {DER, BOL, PNE, BRI, BUR};
static unsigned char mid_wins[] = {WRE, LIN, WBA, QPR, NOR, WOL, STO, BOL, CHL, BRI, SWA};
static unsigned char mil_wins[] = {QPR, BRI, NOR, BOL, PNE, DER};
static unsigned char nor_wins[] = {CAR, BUR, SHU, BIR, CHL, WAT, DER, BRI};
static unsigned char pts_wins[] = {LIN, CAR, SHU, NOR, MIL, SWA, WHU};
static unsigned char pne_wins[] = {BBR, SOU, CAR, ARS};
static unsigned char qpr_wins[] = {PTS, BBR, CAR, DER, SWA, LIN, MIL};
static unsigned char shu_wins[] = {BBR, BOL, LIN, BRI, WRE, PNE, WAT};
static unsigned char sou_wins[] = {STO, MIL, SWA, BRI, PTS, NOR, WHU, QPR, DER};
static unsigned char sto_wins[] = {NOR, CHL, WAT, SHU, BOL, DER, PNE, BBR, PTS, BIR, MIL};
static unsigned char swa_wins[] = {STO, DER, WAT, BUR, LIN, NOR, MIL, BBR};
static unsigned char wat_wins[] = {SOU, PNE, CHL, LIN};
static unsigned char wba_wins[] = {NOR, BUR, WAT, DER, WRE, BBR, WHU, MIL, BOL};
static unsigned char whu_wins[] = {PTS, SOU, WOL, DER, BOL, WRE, LIN, SWA};
static unsigned char wol_wins[] = {PNE, STO, SHU, WBA, BUR, WAT, CAR, BRI, CHL, DER};
static unsigned char wre_wins[] = {MIL, SOU, PNE, MID, LIN};

static unsigned char teams[] = {TOT, ARS, BHA, MCI, LIV, BOU, BRE, LEE, CHE, EVE, HUL, AVL, NEW, COV, FUL, IPS, NFO, SUN, MUN, CRY, BIR, BBR, BOL, BRI, BUR, CAR, CHL, DER, LIN, MID, MIL, NOR, PTS, PNE, QPR, SHU, SOU, STO, SWA, WAT, WBA, WHU, WOL, WRE};

static unsigned char* win_lists[] = {tot_wins, ars_wins, bha_wins, mci_wins, liv_wins, bou_wins, bre_wins, lee_wins, che_wins, eve_wins, hul_wins, avl_wins, new_wins, cov_wins, ful_wins, ips_wins, nfo_wins, sun_wins, mun_wins, cry_wins, bir_wins, bbr_wins, bol_wins, bri_wins, bur_wins, car_wins, chl_wins, der_wins, lin_wins, mid_wins, mil_wins, nor_wins, pts_wins, pne_wins, qpr_wins, shu_wins, sou_wins, sto_wins, swa_wins, wat_wins, wba_wins, whu_wins, wol_wins, wre_wins};

static unsigned char team_names[][50] = {"Tottenham", "Arsenal", "Brighton", "Man City", "Liverpool", "Bournemouth", "Brentford", "Leeds United", "Chelsea", "Everton", "Hull City", "Aston Villa", "Newcastle", "Coventry", "Fulham", "Ipswich Town", "Nottingham Forest", "Sunderland", "Man United", "Crystal Palace", "Birmingham City", "Blackburn Rovers", "Bolton", "Bristol City", "Burnley", "Cardiff City", "Charlton", "Derby County", "Lincoln City", "Middlesbrough", "Millwall", "Norwich City", "Portsmouth", "Preston", "QPR", "Sheffield United", "Southampton", "Stoke City", "Swansea", "Watford", "West Brom", "West Ham", "Wolves", "Wrexham"};

static int win_list_sizes[] = {sizeof(tot_wins) / sizeof(unsigned char), sizeof(ars_wins) / sizeof(unsigned char), sizeof(bha_wins) / sizeof(unsigned char), sizeof(mci_wins) / sizeof(unsigned char), sizeof(liv_wins) / sizeof(unsigned char), sizeof(bou_wins) / sizeof(unsigned char), sizeof(bre_wins) / sizeof(unsigned char), sizeof(lee_wins) / sizeof(unsigned char), sizeof(che_wins) / sizeof(unsigned char), sizeof(eve_wins) / sizeof(unsigned char), sizeof(hul_wins) / sizeof(unsigned char), sizeof(avl_wins) / sizeof(unsigned char), sizeof(new_wins) / sizeof(unsigned char), sizeof(cov_wins) / sizeof(unsigned char), sizeof(ful_wins) / sizeof(unsigned char), sizeof(ips_wins) / sizeof(unsigned char), sizeof(nfo_wins) / sizeof(unsigned char), sizeof(sun_wins) / sizeof(unsigned char), sizeof(mun_wins) / sizeof(unsigned char), sizeof(cry_wins) / sizeof(unsigned char), sizeof(bir_wins) / sizeof(unsigned char), sizeof(bbr_wins) / sizeof(unsigned char), sizeof(bol_wins) / sizeof(unsigned char), sizeof(bri_wins) / sizeof(unsigned char), sizeof(bur_wins) / sizeof(unsigned char), sizeof(car_wins) / sizeof(unsigned char), sizeof(chl_wins) / sizeof(unsigned char), sizeof(der_wins) / sizeof(unsigned char), sizeof(lin_wins) / sizeof(unsigned char), sizeof(mid_wins) / sizeof(unsigned char), sizeof(mil_wins) / sizeof(unsigned char), sizeof(nor_wins) / sizeof(unsigned char), sizeof(pts_wins) / sizeof(unsigned char), sizeof(pne_wins) / sizeof(unsigned char), sizeof(qpr_wins) / sizeof(unsigned char), sizeof(shu_wins) / sizeof(unsigned char), sizeof(sou_wins) / sizeof(unsigned char), sizeof(sto_wins) / sizeof(unsigned char), sizeof(swa_wins) / sizeof(unsigned char), sizeof(wat_wins) / sizeof(unsigned char), sizeof(wba_wins) / sizeof(unsigned char), sizeof(whu_wins) / sizeof(unsigned char), sizeof(wol_wins) / sizeof(unsigned char), sizeof(wre_wins) / sizeof(unsigned char)};

static unsigned char liked_teams[] = {TOT};
static unsigned char disliked_teams[] = {ARS, CHE, LEE};
static unsigned char good_teams[] = {ARS, MCI, LIV, BHA, BOU};
static unsigned char bad_teams[] = {CRY, MUN, SUN, NFO, IPS};

/*
//TEST DATA: there should be three trees: ABDECHGF, ABDFCHGE, ABFCHGDE
#define A 65
#define B 66
#define C 67
#define D 68
#define E 69
#define F 70
#define G 71
#define H 72

#define NUM_TEAMS 8

const static char a_wins[] = {B, C};
const static char b_wins[] = {C, D, F, G};
const static char c_wins[] = {H};
const static char d_wins[] = {C, E, F, H};
const static char e_wins[] = {A, C, H};
const static char f_wins[] = {A, C};
const static char g_wins[] = {D, E, F};
const static char h_wins[] = {A, G};

const static char teams[] = {A, B, C, D, E, F, G, H};

const static char* win_lists[] = {a_wins, b_wins, c_wins, d_wins, e_wins, f_wins, g_wins, h_wins};
static int win_list_sizes[] = {sizeof(a_wins) / sizeof(char), sizeof(b_wins) / sizeof(char), sizeof(c_wins) / sizeof(char), sizeof(d_wins) / sizeof(char), sizeof(e_wins) / sizeof(char), sizeof(f_wins) / sizeof(char), sizeof(g_wins) / sizeof(char), sizeof(h_wins) / sizeof(char)};
*/

static unsigned long long int calc_trees(int depth, unsigned char* curr_path);

static void add_trees(const unsigned char* children, int init_num_children, int depth, unsigned char* curr_path, unsigned char write_to[][NUM_TEAMS + 1], int* write_counter, FILE* file_pointer, int* t_checked_ptr);

static int prune(unsigned char* children, int children_size, const unsigned char* pool, int pool_size);

static int index_of(unsigned char team);

static bool validate(const unsigned char* circle);

static int score(const unsigned char* path);

static int score_two(unsigned char a, unsigned char b);

static void sort_trees(unsigned char to_sort[][NUM_TEAMS + 1], int trees);

bool sorted(unsigned char to_sort[][NUM_TEAMS + 1], int trees);

bool good(unsigned char t);
bool bad(unsigned char t);
bool liked(unsigned char t);
bool disliked(unsigned char t);

int main(void) {

	const char log[] = "log.txt";

	int counter = 0;

	FILE* fp = fopen(log, "w");

	static unsigned char trees[TREES_ALLOCATED][NUM_TEAMS + 1];

	unsigned char init_path[NUM_TEAMS + 1];
	init_path[0] = TOT;
	init_path[1] = '\0';

	int write_counter = 0;

	add_trees(tot_wins, win_list_sizes[0], 1, init_path, trees, &write_counter, fp, &counter);

	printf("found %i trees\n", write_counter);

	if (write_counter > 3) {
		sort_trees(trees, write_counter);
		printf("best 3:\n");
		for (int i = 0; i < 3; i++) {
			printf("%s\n", trees[i]);
		}
	} else {
		for (int i = 0; i < write_counter; i++) {
			printf("%s\n", trees[i]);
		}
	}

	fclose(fp);

	FILE* treef = fopen("tree.txt", "w");

	unsigned char best_tree[NUM_TEAMS + 1];

	for (int i = 0; i < NUM_TEAMS + 1; i++) {
		best_tree[i] = trees[0][i];
	}

	fprintf(treef, "Circle of suck:\n");

	for (int i = 0; i < NUM_TEAMS; i++) {
		unsigned char team_name[50];
		strcpy(team_name, team_names[index_of(best_tree[i])]);
		if (i == 0) {
			fprintf(treef, "%s beat\n", team_name);
		} else {
			fprintf(treef, "%s, who beat\n", team_name);
		}
	}

	fprintf(treef, "%s!", team_names[index_of((best_tree[0]))]);

	fclose(treef);

	_getch();

	return 0;
}

unsigned long long int calc_trees(int depth, unsigned char* curr_path) {
	unsigned char last = curr_path[NUM_TEAMS - 2];
	int children_num = win_list_sizes[index_of(last)];
	if (depth == NUM_TEAMS - 1) {
		return children_num;
	}
	unsigned long long int to_return = 1;
	for (int i = 0; i < children_num; i++) {
		unsigned char newest = win_lists[index_of(last)][i];
		unsigned char new_path[NUM_TEAMS];
		for (int j = 0; j < depth; j++) {
			new_path[i] = curr_path[i];
		}
		new_path[depth] = newest;
		to_return *= calc_trees(depth + 1, new_path);
	}
	return to_return;
}

void add_trees(const unsigned char* children, const int init_num_children, const int depth, unsigned char* curr_path, unsigned char write_to[][NUM_TEAMS + 1], int* write_counter, FILE* file_pointer, int* t_checked_ptr) {
	if (depth == 1) {
		unsigned char calc_path[NUM_TEAMS];
		calc_path[0] = curr_path[0];
		calc_path[1] = '\0';
		printf("about %lli trees to check\n", calc_trees(1, calc_path));
	}

	unsigned char pruned_children[init_num_children];
	for (int i = 0; i < init_num_children; i++) {
		pruned_children[i] = children[i];
	}
	const int num_children = prune(pruned_children, init_num_children, curr_path, depth);
	if (num_children == 0) {
		(*t_checked_ptr)++;
		if (*t_checked_ptr % COUNTER_INCREMENT == 0) {
			printf("%iM trees checked\n", *t_checked_ptr / 1000000);
		}
		if (depth == NUM_TEAMS) {
			if (validate(curr_path)) {
				curr_path[NUM_TEAMS] = '\0';
				fprintf(file_pointer, "found valid circle of suck: %s\n", curr_path);
				printf("found valid circle of suck: %s\n", curr_path);
				for (int i = 0; i < NUM_TEAMS + 1; i++) {
					write_to[*write_counter][i] = curr_path[i];
				}
				(*write_counter)++;
			} else {
				fprintf(file_pointer, "found invalid circle of suck: %s\n", curr_path);
			}
		}
		else {
			fprintf(file_pointer, "final run: %s depth: %i\n", curr_path, depth);
		}
		return;
	}
	unsigned char (* to_add)[NUM_TEAMS + 1] = write_to;
	for (int i = 0; i < num_children; i++) {
		unsigned char next_call[NUM_TEAMS + 1];
		strcpy(next_call, curr_path);
		const unsigned char next_child = pruned_children[i];
		next_call[depth] = next_child;
		next_call[depth + 1] = '\0';
		add_trees(win_lists[index_of(next_child)], win_list_sizes[index_of(next_child)], depth + 1, next_call, to_add, write_counter, file_pointer, t_checked_ptr);
	}
}

int prune(unsigned char* children, const int children_size, const unsigned char* pool, const int pool_size) {
	unsigned char new_children[children_size];
	int counter = 0;
	for (int i = 0; i < children_size; i++) {
		const unsigned char candidate = children[i];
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
	return counter;
}

int index_of(const unsigned char team) {
	for (int i = 0; i < NUM_TEAMS; i++) {
		if (teams[i] == team) {
			return i;
		}
	}
	return -1;
}

bool validate(const unsigned char* circle) {
	bool to_return = false;
	const unsigned char search_for = circle[0];
	const int final_index = index_of(circle[NUM_TEAMS - 1]);
	for (int i = 0; i < win_list_sizes[final_index]; i++) {
		if (win_lists[final_index][i] == search_for) {
			to_return = true;
		}
	}
	return to_return;
}

int score(const unsigned char* path) {
	int sum = 0;
	for (int i = 0; i < NUM_TEAMS; i++) {
		int j = (i + 1) % NUM_TEAMS;
		sum += score_two(path[i], path[j]);
	}
	return sum;
}

int score_two(unsigned char a, unsigned char b) {
	if (liked(a) && disliked(b)) {
		return 4;
	}
	if (liked(a) && good(b)) {
		return 1;
	}
	if (liked(a) && bad(b)) {
		return -1;
	}
	if (bad(a) && good(b)) {
		return 1;
	}
	if (disliked(a) && good(b)) {
		return -2;
	}
	if (disliked(a) && bad(b)) {
		return 3;
	}
	if (disliked(a) && liked(b)) {
		return -4;
	}
	return 0;
}

bool liked(unsigned char t) {
	for (int i = 0; i < sizeof(liked_teams) / sizeof(unsigned char); i++) {
		if (liked_teams[i] == t) {
			return true;
		}
	}
	return false;
}

bool disliked(unsigned char t) {
	for (int i = 0; i < sizeof(disliked_teams) / sizeof(unsigned char); i++) {
		if (disliked_teams[i] == t) {
			return true;
		}
	}
	return false;
}

bool good(unsigned char t) {
	for (int i = 0; i < sizeof(good_teams) / sizeof(unsigned char); i++) {
		if (good_teams[i] == t) {
			return true;
		}
	}
	return false;
}

bool bad(unsigned char t) {
	for (int i = 0; i < sizeof(bad_teams) / sizeof(unsigned char); i++) {
		if (bad_teams[i] == t) {
			return true;
		}
	}
	return false;
}

void sort_trees(unsigned char to_sort[][NUM_TEAMS + 1], int trees) {
	bool swapped = true;
	while (swapped) {
		swapped = false;
		for (int i = 0; i < trees - 1; i++) {
			if (score(to_sort[i]) < score(to_sort[i + 1])) {
				swapped = true;
				unsigned char temp[NUM_TEAMS + 1];
				strcpy(temp, to_sort[i]);
				strcpy(to_sort[i], to_sort[i + 1]);
				strcpy(to_sort[i + 1], temp);
			}
		}
	}
}