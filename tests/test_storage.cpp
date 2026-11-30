#include <gtest/gtest.h>
#include <cstdio>
#include <cstring>

extern "C" {
#include <storage.h>
}

namespace {

const char *DB_TEST = "/tmp/test_game_assistant.db";

Game makeExampleGame() {
    Game p;
    std::memset(&p, 0, sizeof(p));

    p.rule = RULE_UNO;
    p.num_players = 2;

    std::snprintf(p.players[0].name, NAME_SIZE, "Alice");
    p.players[0].score = 45;
    p.players[0].eliminated = false;

    std::snprintf(p.players[1].name, NAME_SIZE, "Bob");
    p.players[1].score = 120;
    p.players[1].eliminated = true;

    p.history.count = 2;
    p.history.entries[0] = {0, 25, 20, false};
    p.history.entries[1] = {1, 50, 70, false};

    return p;
}

} // namespace

class StorageTest : public ::testing::Test {
protected:
    void SetUp() override { std::remove(DB_TEST); }
    void TearDown() override { std::remove(DB_TEST); }
};

TEST_F(StorageTest, SaveAndLoadComplete) {
    Game original = makeExampleGame();
    ASSERT_TRUE(saveGame(DB_TEST, &original));

    Game loaded;
    ASSERT_TRUE(loadGame(DB_TEST, 1, &loaded));

    EXPECT_EQ(loaded.num_players, 2);
    EXPECT_EQ(loaded.rule.start_score, original.rule.start_score);
    EXPECT_EQ(loaded.rule.target.active, original.rule.target.active);
    EXPECT_EQ(loaded.rule.target.value, original.rule.target.value);
    EXPECT_EQ(loaded.rule.higher_wins, original.rule.higher_wins);

    EXPECT_STREQ(loaded.players[0].name, "Alice");
    EXPECT_EQ(loaded.players[0].score, 45);
    EXPECT_FALSE(loaded.players[0].eliminated);

    EXPECT_STREQ(loaded.players[1].name, "Bob");
    EXPECT_EQ(loaded.players[1].score, 120);
    EXPECT_TRUE(loaded.players[1].eliminated);

    ASSERT_EQ(loaded.history.count, 2);
    EXPECT_EQ(loaded.history.entries[0].player_index, 0);
    EXPECT_EQ(loaded.history.entries[0].value, 25);
    EXPECT_EQ(loaded.history.entries[1].player_index, 1);
    EXPECT_EQ(loaded.history.entries[1].previous_score, 70);
}

TEST_F(StorageTest, LoadMissingGameReturnsFalse) {
    Game p;
    EXPECT_FALSE(loadGame(DB_TEST, 1, &p));

    Game original = makeExampleGame();
    ASSERT_TRUE(saveGame(DB_TEST, &original));
    EXPECT_FALSE(loadGame(DB_TEST, 99, &p));
}

TEST_F(StorageTest, ListSeveralGames) {
    Game p = makeExampleGame();
    ASSERT_TRUE(saveGame(DB_TEST, &p));
    p.num_players = 3;
    ASSERT_TRUE(saveGame(DB_TEST, &p));
    ASSERT_TRUE(saveGame(DB_TEST, &p));

    GameSummary summaries[10];
    int n = listGames(DB_TEST, summaries, 10);
    ASSERT_EQ(n, 3);
    EXPECT_EQ(summaries[0].id, 1);
    EXPECT_EQ(summaries[0].num_players, 2);
    EXPECT_GT(std::strlen(summaries[0].date), 0u);
    EXPECT_EQ(summaries[1].id, 2);
    EXPECT_EQ(summaries[1].num_players, 3);

    EXPECT_EQ(listGames(DB_TEST, summaries, 2), 2);
}

TEST_F(StorageTest, InvalidParameters) {
    Game p = makeExampleGame();
    GameSummary summaries[5];

    EXPECT_FALSE(saveGame(NULL, &p));
    EXPECT_FALSE(saveGame(DB_TEST, NULL));
    EXPECT_FALSE(loadGame(DB_TEST, 1, NULL));
    EXPECT_EQ(listGames(NULL, summaries, 5), -1);
}
