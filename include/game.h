#ifndef GAME_H
#define GAME_H

#include <stdbool.h>
#include <rule.h>
#include <player.h>
#include <history.h>

#define MAX_PLAYERS 16

typedef struct {
    Rule rule;
    int         num_players;
    History  history;
    Player      players[MAX_PLAYERS];
} Game;

bool createGame(Game *p, const Rule *r);
bool addPlayer(Game *p, const char *name);
bool enterPoints(Game *p, int player_index, int value);
bool undoLastEntry(Game *p);
bool isGameOver(const Game *p);
int winnerIndex(const Game *p);

#endif
