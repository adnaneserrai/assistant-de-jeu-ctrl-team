#ifndef GAME_ASSISTANT_CTRL_TEAM_ASSISTANT_H
#define GAME_ASSISTANT_CTRL_TEAM_ASSISTANT_H

#include <stdbool.h>
#include <rule.h>
#include <game.h>


void runAssistant(void);
void showRanking(const Game *p);

void playTurn(Game *p);             // Samuel
bool menuResume(Game *p);           // Khaled
void menuUndo(Game *p);             // Khaled
void menuSave(const Game *p);       // Khaled

#endif //GAME_ASSISTANT_CTRL_TEAM_ASSISTANT_H
