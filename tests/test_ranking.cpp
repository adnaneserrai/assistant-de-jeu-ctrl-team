#include <gtest/gtest.h>
extern "C" {
#include <ranking.h>
}

static void fill(Game *p, const int scores[], int player_count, bool higher) {
    *p = Game{};                      // everything set to zero
    p->rule.higher_wins = higher;
    p->num_players = player_count;
    for (int i = 0; i < player_count; i++)
        p->players[i].score = scores[i];
}


TEST(Ranking, HigherWins) {
    Game p;
    int s[] = {10, 30, 20};
    fill(&p, s, 3, true);
    int order[MAX_PLAYERS], ranks[MAX_PLAYERS];
    rankPlayers(&p, order, ranks);
    EXPECT_EQ(order[0], 1);
    EXPECT_EQ(order[1], 2);
    EXPECT_EQ(order[2], 0);
    EXPECT_EQ(ranks[0], 1);
    EXPECT_EQ(ranks[1], 2);
    EXPECT_EQ(ranks[2], 3);
}

TEST(Ranking, LowerWins) {
    Game p;
    int s[] = {10, 30, 20};
    fill(&p, s, 3, false);
    int order[MAX_PLAYERS], ranks[MAX_PLAYERS];
    rankPlayers(&p, order, ranks);
    EXPECT_EQ(order[0], 0);
    EXPECT_EQ(order[1], 2);
    EXPECT_EQ(order[2], 1);
}


TEST(Ranking, SinglePlayer) {
    Game p;
    int s[] = {42};
    fill(&p, s, 1, true);
    int order[MAX_PLAYERS], ranks[MAX_PLAYERS];
    rankPlayers(&p, order, ranks);
    EXPECT_EQ(order[0], 0);
    EXPECT_EQ(ranks[0], 1);
}

TEST(Ranking, TieSameRankAndSkip) {
    Game p;
    int s[] = {30, 20, 20, 10};
    fill(&p, s, 4, true);
    int order[MAX_PLAYERS], ranks[MAX_PLAYERS];
    rankPlayers(&p, order, ranks);
    EXPECT_EQ(ranks[0], 1);
    EXPECT_EQ(ranks[1], 2);
    EXPECT_EQ(ranks[2], 2);
    EXPECT_EQ(ranks[3], 4);
}

TEST(Ranking, EliminatedPlayerIsRanked) {
    Game p;
    int s[] = {0, 50, 20};
    fill(&p, s, 3, true);
    p.players[0].eliminated = true;
    int order[MAX_PLAYERS], ranks[MAX_PLAYERS];
    rankPlayers(&p, order, ranks);
    EXPECT_EQ(order[2], 0);   // the eliminated player is there, in last place
    EXPECT_EQ(ranks[2], 3);
}
