#pragma once
#include <string>
#include <vector>
#include <random>

// ===========================
// ENUM CLASSES
// ===========================
enum class PlayerPosition {
    QB,
    RB,
    WR,
    TE
};

enum class Play {
    PASS,
    RUSH
};

// ===========================
// STRUCTS
// ===========================
struct PlayerStats {
    int num_pass_attempts;
    int num_pass_completions;
    int num_touchdowns;
    int yards_passing;
    int yards_rushing;

    PlayerStats()
        : num_pass_attempts(0), num_pass_completions(0),
          num_touchdowns(0), yards_passing(0), yards_rushing(0) {}
};

struct Player {
    std::string name;
    PlayerPosition position;
    std::string team_name;
    int jersey_number;
    int rating;
    PlayerStats game_stats;

    Player()
        : name("missing"), position(PlayerPosition::QB),
          team_name("missing"), jersey_number(-1),
          rating(0), game_stats() {}

    Player(std::string n, PlayerPosition pos, std::string team,
           int num, int rate, PlayerStats stats = PlayerStats())
        : name(n), position(pos), team_name(team),
          jersey_number(num), rating(rate), game_stats(stats) {}
};

struct Team {
    std::string name;
    std::vector<Player> roster;

    Team() : name("missing"), roster() {}
    Team(std::string team_name, std::vector<Player> players)
        : name(team_name), roster(players) {}
};

struct Scoreboard {
    int current_down;
    int yards_to_go;
    int ball_on;
    int quarter;
    int home_score;
    int away_score;

    Scoreboard()
        : current_down(1), yards_to_go(10),
          ball_on(25), quarter(1),
          home_score(0), away_score(0) {}
};

// ===========================
// FUNCTION DECLARATIONS
// ===========================
bool observeBernoulli(double p, int seed = 42);
int observeUniformInt(int min, int max, int seed = 42);

double calcPlayProb(Team& team);
Player getQB(Team& team);
Player getPlayer(Team& team, Play play);

bool execPassingPlay(Player& qb, Player& receiverOrTE, Scoreboard& scoreboard, int seed);
bool execRushingPlay(Player& qb, Player& rusher, Scoreboard& scoreboard, int seed);
void simulatePossession(Team& team, Scoreboard& scoreboard, int seed);
