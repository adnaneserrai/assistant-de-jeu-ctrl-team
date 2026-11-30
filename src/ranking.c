#include <stdbool.h>

#include <ranking.h>

static bool isAhead(const Game *p, int a, int b) {
    if (p->rule.higher_wins) {
        return p->players[a].score > p->players[b].score;
    }
    else {
        return p->players[a].score < p->players[b].score;
    }
}

void rankPlayers(const Game *p, int order[], int ranks[]) {
    int player_count = p->num_players;

    for (int i = 0; i < player_count; i++) {
        order[i] = i;
    }

    // insertion sort
    for (int i = 1; i < player_count; i++) {
        int key = order[i];
        int j = i-1;
        while (j >= 0 && isAhead(p, key, order[j])) {
            order[j+1] = order[j];
            j--;
        }
        order[j+1] = key;
    }
    // tie handling
    for (int i = 0; i < player_count; i++) {
        if (i > 0 && p->players[order[i]].score == p->players[order[i-1]].score) {
            ranks[i] = ranks[i-1];
        }
        else {
            ranks[i] = i+1;
        }
    }
}
