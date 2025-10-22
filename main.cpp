#include "code.h"
#include <iostream>

int main() {
    Team chiefs("Chiefs", {
        Player("Mahomes", PlayerPosition::QB, "Chiefs", 15, 99),
        Player("Kelce", PlayerPosition::TE, "Chiefs", 87, 99),
        Player("Pacheco", PlayerPosition::RB, "Chiefs", 10, 87),
        Player("Rice", PlayerPosition::WR, "Chiefs", 4, 88)
    });

    Scoreboard sb;
    sb.yards_to_go = 10;
    simulatePossession(chiefs, sb, 42);

    std::cout << "Home Score: " << sb.home_score << "\n";
    return 0;
}
