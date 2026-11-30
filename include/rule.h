#ifndef GAME_ASSISTANT_CTRL_TEAM_RULE_H
#define GAME_ASSISTANT_CTRL_TEAM_RULE_H
#include <stdbool.h>

// an optional bound: if active is false, there is no bound
// (0 stays a real value; it no longer means "no limit")
typedef struct {
    bool active;
    int  value;
} Bound;

// what happens when the score goes out of its bounds (floor / cap)
typedef enum {
    OVERFLOW_REJECT,   // the entry is rejected, the score does not change
    OVERFLOW_CLAMP,    // the score is clamped to the bound
    OVERFLOW_ACCEPT    // the score goes past the bound, no problem
} Overflow;

// a single counting rule: everything is a parameter
typedef struct {
    int      start_score;           // score of each player at the start
    Bound    entry_min;             // smallest value accepted for an entry
    Bound    entry_max;             // largest value accepted for an entry
    Bound    score_min;             // floor of the score
    Bound    score_max;             // cap of the score
    Overflow on_overflow;           // what to do if the score leaves [score_min, score_max]
    Bound    target;                // the game ends when a player reaches it
    Bound    elimination_threshold; // a player is eliminated when their score <= this value
    Bound    num_rounds;            // number of rounds in the game
    bool     higher_wins;           // true: the highest score wins, false: the lowest
    int      num_categories;        // number of point categories (1 = simple score)
} Rule;

// adds value to the score following the rule; false if the entry is rejected
bool applyEntry(const Rule *r, int current_score, int value, int *new_score);

// true if the score is at or below the rule's elimination threshold
bool isEliminated(const Rule *r, int score);

// true if the target is reached (upward or downward depending on the starting score)
bool targetReached(const Rule *r, int score);

// true if the settings make sense (useful for the Custom mode)
bool isRuleValid(const Rule *r);

// example settings: just default parameters
extern const Rule RULE_BLACKJACK;
extern const Rule RULE_WAR;
extern const Rule RULE_UNO;
extern const Rule RULE_MILLE_BORNES;
extern const Rule RULE_DOMINOES;
extern const Rule RULE_SEVEN_WONDERS;
extern const Rule RULE_DOBBLE;

#endif
