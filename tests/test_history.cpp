#include <gtest/gtest.h>

#include <cstring>

extern "C" {
#include <history.h>
//#include <game.h>
}
/*
namespace {

// Test rule: start at 10, eliminated when the score drops to 0 or less.
Rule eliminationRule()
{
    Rule r;
    std::memset(&r, 0, sizeof r);
    r.start_score = 10;
    r.elimination_threshold.active = true;
    r.elimination_threshold.value = 0;
    r.on_overflow = OVERFLOW_ACCEPT;
    r.higher_wins = true;
    r.num_categories = 1;
    return r;
}

// Test rule: cap at 100, an overflow is clamped to 100.
Rule capRule()
{
    Rule r;
    std::memset(&r, 0, sizeof r);
    r.start_score = 95;
    r.score_max.active = true;
    r.score_max.value = 100;
    r.on_overflow = OVERFLOW_CLAMP;
    r.higher_wins = true;
    r.num_categories = 1;
    return r;
}

}
*/
// ---------- the stack alone ----------

TEST(History, EmptyStack)
{
    History h;
    Entry s;
    initHistory(&h);

    EXPECT_FALSE(lastEntry(&h, &s));
    EXPECT_FALSE(removeLastEntry(&h));
    EXPECT_EQ(h.count, 0);
}

TEST(History, PushReadPop)
{
    History h;
    Entry s;
    Entry a = {0, 1, 10, false};
    Entry b = {1, 2, 20, false};
    Entry c = {0, 3, 11, false};
    initHistory(&h);

    ASSERT_TRUE(addEntry(&h, a));
    ASSERT_TRUE(addEntry(&h, b));
    ASSERT_TRUE(addEntry(&h, c));

    ASSERT_TRUE(lastEntry(&h, &s));
    EXPECT_EQ(s.value, 3);    // the top is the last one added
    EXPECT_EQ(h.count, 3);    // reading removes nothing

    ASSERT_TRUE(removeLastEntry(&h));
    ASSERT_TRUE(lastEntry(&h, &s));
    EXPECT_EQ(s.value, 2);    // the previous one became the top
    EXPECT_EQ(h.count, 2);
}

TEST(History, FullStackRejectsNextEntry)
{
    History h;
    Entry a = {0, 1, 10, false};
    initHistory(&h);

    for (int i = 0; i < MAX_ENTRIES; i++) {
        ASSERT_TRUE(addEntry(&h, a));
    }
    EXPECT_FALSE(addEntry(&h, a));
    EXPECT_EQ(h.count, MAX_ENTRIES);
}
/*
// ---------- undo on a real Game ----------

TEST(Undo, ScoreRevertsToPreviousScore)
{
    Game p;
    Rule r = eliminationRule();
    ASSERT_TRUE(createGame(&p, &r));   // if false: isRuleValid rejects my test rule, see rule.c
    ASSERT_TRUE(addPlayer(&p, "Alice"));

    ASSERT_TRUE(enterPoints(&p, 0, 4));
    EXPECT_EQ(p.players[0].score, 14);

    ASSERT_TRUE(undoLastEntry(&p));
    EXPECT_EQ(p.players[0].score, 10);
    EXPECT_EQ(p.history.count, 0);
}

TEST(Undo, NothingToUndoReturnsFalse)
{
    Game p;
    Rule r = eliminationRule();
    ASSERT_TRUE(createGame(&p, &r));
    ASSERT_TRUE(addPlayer(&p, "Alice"));

    EXPECT_FALSE(undoLastEntry(&p));
}

TEST(Undo, EliminatedPlayerComesBack)
{
    Game p;
    Rule r = eliminationRule();
    ASSERT_TRUE(createGame(&p, &r));
    ASSERT_TRUE(addPlayer(&p, "Alice"));
    ASSERT_TRUE(addPlayer(&p, "Bob"));

    ASSERT_TRUE(enterPoints(&p, 1, -10));   // 10 - 10 = 0: Bob is eliminated
    EXPECT_TRUE(p.players[1].eliminated);

    ASSERT_TRUE(undoLastEntry(&p));
    EXPECT_FALSE(p.players[1].eliminated);
    EXPECT_EQ(p.players[1].score, 10);
}

TEST(Undo, UndoTwiceUndoesLastTwo)
{
    Game p;
    Rule r = eliminationRule();
    ASSERT_TRUE(createGame(&p, &r));
    ASSERT_TRUE(addPlayer(&p, "Alice"));

    ASSERT_TRUE(enterPoints(&p, 0, 1));
    ASSERT_TRUE(enterPoints(&p, 0, 2));
    EXPECT_EQ(p.players[0].score, 13);

    ASSERT_TRUE(undoLastEntry(&p));
    EXPECT_EQ(p.players[0].score, 11);       // entry "2" is undone first
    ASSERT_TRUE(undoLastEntry(&p));
    EXPECT_EQ(p.players[0].score, 10);       // then entry "1"
}

TEST(Undo, ClampedScoreIsRestoredNotSubtracted)
{
    Game p;
    Rule r = capRule();
    ASSERT_TRUE(createGame(&p, &r));
    ASSERT_TRUE(addPlayer(&p, "Zoe"));

    ASSERT_TRUE(enterPoints(&p, 0, 20));    // 95 + 20 = 115, clamped to 100
    EXPECT_EQ(p.players[0].score, 100);

    ASSERT_TRUE(undoLastEntry(&p));
    EXPECT_EQ(p.players[0].score, 95);       // and not 100 - 20 = 80
}*/
