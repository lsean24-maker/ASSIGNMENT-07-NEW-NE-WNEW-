#include "code.h"
#include <iostream>

// ===========================
// RANDOM HELPERS
// ===========================
bool observeBernoulli(double p, int seed) {
    if (p < 0.0 || p > 1.0) return false;  // invalid
    if (p == 0.0) return false;
    if (p == 1.0) return true;

    std::mt19937 gen(seed);
    std::uniform_real_distribution<> dist(0.0, 1.0);
    return dist(gen) < p;
}

int observeUniformInt(int min, int max, int seed) {
    if (min > max) return -1;  // invalid
    if (min == max) return min;

    std::mt19937 gen(seed);
    std::uniform_int_distribution<> dist(min, max);
    return dist(gen);
}

// ===========================
// TEAM UTILITIES
// ===========================
double calcPlayProb(Team& team) {
    if (team.roster.empty()) return 0.0;
    double total = 0.0;
    for (auto& p : team.roster) total += p.rating;
    double avg = total / team.roster.size();
    double prob = avg / 100.0;
    if (prob > 1.0) prob = 1.0;
    return prob;
}

Player getQB(Team& team) {
    for (auto& p : team.roster)
        if (p.position == PlayerPosition::QB)
            return p;
    return Player();
}

Player getPlayer(Team& team, Play play) {
    for (auto& p : team.roster) {
        if (play == Play::PASS && (p.position == PlayerPosition::WR || p.position == PlayerPosition::TE))
            return p;
        if (play == Play::RUSH && (p.position == PlayerPosition::RB || p.position == PlayerPosition::QB))
            return p;
    }
    return Player();
}

// ===========================
// PLAY SIMULATION
// ===========================
bool execPassingPlay(Player& qb, Player& receiverOrTE, Scoreboard& sb, int seed) {
    double p_pass = (qb.rating + receiverOrTE.rating) / 200.0;
    bool success = observeBernoulli(p_pass, seed);

    qb.game_stats.num_pass_attempts++;
    receiverOrTE.game_stats.num_pass_attempts++;

    if (success) {
        qb.game_stats.num_pass_completions++;
        receiverOrTE.game_stats.num_pass_completions++;

        int yards = observeUniformInt(5, 30, seed);
        qb.game_stats.yards_passing += yards;
        receiverOrTE.game_stats.yards_passing += yards;
        sb.yards_to_go -= yards;

        if (sb.yards_to_go <= 0) {
            qb.game_stats.num_touchdowns++;
            receiverOrTE.game_stats.num_touchdowns++;
            sb.home_score += 6;
        }
    }
    return success;
}

bool execRushingPlay(Player& qb, Player& rusher, Scoreboard& sb, int seed) {
    double p_rush = (qb.rating + rusher.rating) / 200.0;
    bool success = observeBernoulli(p_rush, seed);

    if (success) {
        int yards = observeUniformInt(2, 20, seed);
        rusher.game_stats.yards_rushing += yards;
        sb.yards_to_go -= yards;

        if (sb.yards_to_go <= 0) {
            rusher.game_stats.num_touchdowns++;
            sb.home_score += 6;
        }
    }
    return success;
}

// ===========================
// SIMULATE POSSESSION
// ===========================
void simulatePossession(Team& team, Scoreboard& sb, int seed) {
    Player qb = getQB(team);
    Play play = observeBernoulli(0.5, seed) ? Play::PASS : Play::RUSH;
    Player p = getPlayer(team, play);
    if (play == Play::PASS)
        execPassingPlay(qb, p, sb, seed);
    else
        execRushingPlay(qb, p, sb, seed);
}
