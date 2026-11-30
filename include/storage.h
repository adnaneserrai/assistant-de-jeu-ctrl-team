#ifndef STORAGE_H
#define STORAGE_H

#include <stdbool.h>
#include <game.h>

typedef struct{
    int id;
    char date[20];
    int num_players;
} GameSummary;

bool saveGame(const char *db_file, const Game *p);
bool loadGame(const char *db_file, int game_id, Game *p);
int listGames(const char *db_file, GameSummary games[], int max);

#endif
