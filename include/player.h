#ifndef PLAYER_H
#define PLAYER_H

#include <stdbool.h>

#define NAME_SIZE 30

typedef struct {
    char name[NAME_SIZE];
    int score;
    bool eliminated;
} Player;

void initPlayer(Player *j, const char *name, int start_score);

#endif
