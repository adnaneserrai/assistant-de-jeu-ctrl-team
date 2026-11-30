#include <stdio.h>
#include <stddef.h>
#include <string.h>
#include <stdbool.h>

#include <game.h>
#include <player.h>
#include <rule.h>

bool createGame(Game *p, const Rule *r) {
    if (!isRuleValid(r)) {
        return false;
    }
    p->rule = *r;
    p->num_players = 0;
    initHistory(&p->history);
    return true;
}

bool addPlayer(Game *p, const char *name) {
    if (p->num_players >= MAX_PLAYERS) {
        return false;                       // the game is full
    }
    for (int i = 0; i < p->num_players; i++) {
        if (strcmp(p->players[i].name, name) == 0) {
            return false;                   // name already taken
        }
    }
    initPlayer(&p->players[p->num_players], name, p->rule.start_score);
    p->num_players++;
    return true;
}

bool enterPoints(Game *p, int player_index, int value) {
    if (player_index < 0 || player_index >= p->num_players) {
        return false;
    }

    Player *j = &p->players[player_index];
    if (j->eliminated) {
        return false;
    }

    int new_score;
    if (!applyEntry(&p->rule, j->score, value, &new_score)) {
        return false;
    }

    Entry s = {player_index, value, j->score, j->eliminated};
    if (!addEntry(&p->history, s)) {
        return false;                       // history full
    }

    j->score = new_score;
    if (isEliminated(&p->rule, j->score)) {
        j->eliminated = true;
    }

    return true;
}

bool isGameOver(const Game *p) {
    if (p == NULL) {
        return true;
    }

    int active_players = 0;

    for (int i = 0; i < p->num_players; i++) {
        const Player *j = &p->players[i];

        if (j->eliminated) {
            continue;
        }

        active_players++;

        if (p->rule.target.active && j->score >= p->rule.target.value) {
            return true;
        }
    }

    if (p->rule.elimination_threshold.active && active_players <= 1) {
        return true;
    }

    return false;
}

int winnerIndex(const Game *p) {
    int best = -1;

    for (int i = 0; i < p->num_players; i++) {
        if (p->players[i].eliminated) {
            continue;
        }
        if (best == -1) {
            best = i;
        } else if (p->rule.higher_wins
                && p->players[i].score > p->players[best].score) {
            best = i;
        } else if (!p->rule.higher_wins
                && p->players[i].score < p->players[best].score) {
            best = i;
        }
    }
    return best;
}

bool undoLastEntry(Game *p) {
    Entry last;

    if (p == NULL) {
        return false;
    }

    if (!lastEntry(&p->history, &last)) {
        return false;
    }

    if (last.player_index < 0 || last.player_index >= p->num_players) {
        return false;
    }

    p->players[last.player_index].score = last.previous_score;
    p->players[last.player_index].eliminated = last.previous_eliminated;

    return removeLastEntry(&p->history);
}
