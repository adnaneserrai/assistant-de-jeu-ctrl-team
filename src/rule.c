#include <stdbool.h>
#include <rule.h>

bool applyEntry(const Rule *r, int current_score, int value, int *new_score) {
    // the entered value must be within the entry bounds
    if (r->entry_min.active && value < r->entry_min.value) {
        return false;
    }
    if (r->entry_max.active && value > r->entry_max.value) {
        return false;
    }

    int candidate = current_score + value;

    // cap
    if (r->score_max.active && candidate > r->score_max.value) {
        if (r->on_overflow == OVERFLOW_REJECT) {
            return false;
        }
        if (r->on_overflow == OVERFLOW_CLAMP) {
            candidate = r->score_max.value;
        }
    }

    // floor
    if (r->score_min.active && candidate < r->score_min.value) {
        if (r->on_overflow == OVERFLOW_REJECT) {
            return false;
        }
        if (r->on_overflow == OVERFLOW_CLAMP) {
            candidate = r->score_min.value;
        }
    }

    *new_score = candidate;
    return true;
}

bool isEliminated(const Rule *r, int score) {
    return r->elimination_threshold.active && score <= r->elimination_threshold.value;
}

bool targetReached(const Rule *r, int score) {
    if (!r->target.active) {
        return false;
    }
    // if the target is above the starting score the score goes up toward it, otherwise down
    if (r->target.value >= r->start_score) {
        return score >= r->target.value;
    }
    return score <= r->target.value;
}

bool isRuleValid(const Rule *r) {
    if (r->num_categories < 1) {
        return false;
    }
    if (r->num_rounds.active && r->num_rounds.value < 1) {
        return false;
    }
    if (r->entry_min.active && r->entry_max.active
            && r->entry_min.value > r->entry_max.value) {
        return false;
    }
    if (r->score_min.active && r->score_max.active
            && r->score_min.value > r->score_max.value) {
        return false;
    }
    return true;
}

// example settings: unspecified fields are 0, so unbounded
const Rule RULE_BLACKJACK = {
    .score_max = {true, 21}, .on_overflow = OVERFLOW_REJECT,
    .target = {true, 21}, .higher_wins = true, .num_categories = 1
};
const Rule RULE_WAR = {
    .start_score = 26, .elimination_threshold = {true, 0},
    .higher_wins = true, .num_categories = 1
};
const Rule RULE_UNO = {
    .target = {true, 500}, .higher_wins = true, .num_categories = 1
};
const Rule RULE_MILLE_BORNES = {
    .score_max = {true, 1000}, .on_overflow = OVERFLOW_REJECT,
    .target = {true, 1000}, .higher_wins = true, .num_categories = 1
};
const Rule RULE_DOMINOES = {
    .target = {true, 100}, .higher_wins = false, .num_categories = 1
};
const Rule RULE_SEVEN_WONDERS = {
    .num_rounds = {true, 3}, .higher_wins = true, .num_categories = 7
};
const Rule RULE_DOBBLE = {
    .num_rounds = {true, 5}, .higher_wins = true, .num_categories = 1
};
