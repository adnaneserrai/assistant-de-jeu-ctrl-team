#ifndef HISTORY_H
#define HISTORY_H

#include <stdbool.h>

#define MAX_ENTRIES 500

typedef struct{
    int player_index;
    int value;
    int previous_score;
    bool previous_eliminated;
}Entry;

typedef struct{
    Entry entries[MAX_ENTRIES];
    int count;
}History;

void initHistory(History *h);
bool addEntry(History *h, Entry S);
bool lastEntry(const History *h, Entry *s);
bool removeLastEntry(History *h);

#endif
