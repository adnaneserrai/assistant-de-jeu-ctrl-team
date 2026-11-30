#include <gtest/gtest.h>

extern "C"
{
#include <rule.h>
}

// first tests to check that the CMake + GoogleTest chain works
// (the other tests of rule.c come next)

TEST(ApplyEntry, SimpleSum)
{
    Rule r = {};
    int new_score = 0;
    EXPECT_TRUE(applyEntry(&r, 10, 5, &new_score));
    EXPECT_EQ(new_score, 15);
}

TEST(ApplyEntry, CapExceededRejected)
{
    Rule r = {};
    r.score_max = Bound{true, 21};
    r.on_overflow = OVERFLOW_REJECT;
    int new_score = 999;
    EXPECT_FALSE(applyEntry(&r, 18, 5, &new_score));
    EXPECT_EQ(new_score, 999);
}

TEST(ApplyEntry, NegativeValue)
{
    Rule r = {};
    int new_score = 0;
    EXPECT_TRUE(applyEntry(&r, 100, -30, &new_score));
    EXPECT_EQ(new_score, 70);
}


TEST(ApplyEntry, CapReached)
{
    Rule r = {};
    r.score_max = Bound{true, 21};
    int new_score = 0;
    EXPECT_TRUE(applyEntry(&r, 18, 3, &new_score));
    EXPECT_EQ(new_score, 21);
}


TEST(ApplyEntry, CapClamped)
{
    Rule r = {};
    r.score_max = Bound{true, 21};
    r.on_overflow = OVERFLOW_CLAMP;
    int new_score = 0;
    EXPECT_TRUE(applyEntry(&r, 18, 5, &new_score));
    EXPECT_EQ(new_score, 21);
}

TEST(ApplyEntry, OverflowAccepted)
{
    Rule r = {};
    r.score_max = Bound{true, 100};
    r.on_overflow = OVERFLOW_ACCEPT;
    int new_score = 0;
    EXPECT_TRUE(applyEntry(&r, 95, 10, &new_score));
    EXPECT_EQ(new_score, 105);
}

TEST(ApplyEntry, FloorRejected)
{
    Rule r = {};
    r.score_min = Bound{true, 0};
    int new_score = 999;
    EXPECT_FALSE(applyEntry(&r, 5, -10, &new_score));
    EXPECT_EQ(new_score, 999);
}

TEST(ApplyEntry, EntryBounds)
{
    Rule r = {};
    r.entry_min = Bound{true, 0};
    r.entry_max = Bound{true, 10};
    int new_score = 0;
    EXPECT_TRUE(applyEntry(&r, 0, 10, &new_score));    // 10 is within [0, 10]: accepted
    EXPECT_FALSE(applyEntry(&r, 0, 11, &new_score));   // 11 exceeds the maximum: rejected
    EXPECT_FALSE(applyEntry(&r, 0, -1, &new_score));   // -1 is below the minimum: rejected
}

TEST(IsEliminated, AtThreshold)
{
    Rule r = {};
    r.elimination_threshold = Bound{true, 0};
    EXPECT_TRUE(isEliminated(&r, 0));
    EXPECT_TRUE(isEliminated(&r, -5));
    EXPECT_FALSE(isEliminated(&r, 1));
}

TEST(TargetReached, Upward)
{
    Rule r = {};
    r.target = Bound{true, 500};
    EXPECT_FALSE(targetReached(&r, 499));
    EXPECT_TRUE(targetReached(&r, 500));
}

TEST(TargetReached, Downward)
{
    Rule r = {};
    r.start_score = 100;
    r.target = Bound{true, 0};
    EXPECT_FALSE(targetReached(&r, 1));
    EXPECT_TRUE(targetReached(&r, 0));
}

TEST(TargetReached, NoTarget)
{
    Rule r = {};
    EXPECT_FALSE(targetReached(&r, 1000));
}

TEST(RuleValid, EmptyRuleInvalid)
{
    Rule r = {};                  // num_categories is 0
    EXPECT_FALSE(isRuleValid(&r));
}

TEST(RuleValid, OneCategoryValid)
{
    Rule r = {};
    r.num_categories = 1;
    EXPECT_TRUE(isRuleValid(&r));
}

TEST(RuleValid, ZeroRoundInvalid)
{
    Rule r = {};
    r.num_categories = 1;           // so that it is not the cause of the failure
    r.num_rounds = Bound{true, 0};
    EXPECT_FALSE(isRuleValid(&r));
}

TEST(RuleValid, FloorAboveCapInvalid)
{
    Rule r = {};
    r.num_categories = 1;
    r.score_min = Bound{true, 10};
    r.score_max = Bound{true, 5};
    EXPECT_FALSE(isRuleValid(&r));
}

TEST(RuleValid, ExampleRules)
{
    EXPECT_TRUE(isRuleValid(&RULE_BLACKJACK));
    EXPECT_TRUE(isRuleValid(&RULE_WAR));
    EXPECT_TRUE(isRuleValid(&RULE_UNO));
    EXPECT_TRUE(isRuleValid(&RULE_MILLE_BORNES));
    EXPECT_TRUE(isRuleValid(&RULE_SEVEN_WONDERS));
    EXPECT_TRUE(isRuleValid(&RULE_DOMINOES));
    EXPECT_TRUE(isRuleValid(&RULE_DOBBLE));
}
