#include <player.h>
#include <stdio.h>
#include <string.h>

void initPlayer(Player *j, const char *name, int start_score){
    int size = NAME_SIZE - 1;

    strncpy(j->name, name, size);
    j->name[size] = '\0';
    j->score = start_score;
    j->eliminated = false;
}
