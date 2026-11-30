#include <errno.h>
#include <limits.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <rule.h>
#include <game.h>
#include <ranking.h>
#include <history.h>
#include <storage.h>
#include <input.h>
#include <custom.h>
#include <assistant.h>


typedef enum {
    STATE_MENU,
    STATE_RULE_CHOICE,
    STATE_ADD_PLAYERS,
    STATE_PLAYING,
    STATE_GAME_END,
    STATE_QUIT
} State;


static void readName(char *name, int size) {
    if (fgets(name, size, stdin) == NULL) { name[0] = '\0'; return; }
    name[strcspn(name, "\n")] = '\0';
}

void showRanking(const Game *p) {
    int order[MAX_PLAYERS], ranks[MAX_PLAYERS];
    rankPlayers(p, order, ranks);
    printf("\nRanking:\n");
    int player_count = p->num_players;
    for (int i = 0; i < player_count; i++) {
        const Player *j = &p->players[order[i]];
        printf("%d. %-30s %6d %s\n", ranks[i], j->name, j->score, j->eliminated ? "  (eliminated)" : "");
    }
}


static State stateMenu(Game *p, int *round) {
    printf("\n-- Game assistant --\n");
    printf("1. New game\n2. Resume a game\n3. Quit\n");
    switch (readChoice("Your choice: ", 1, 3)) {
        case 1:
            return STATE_RULE_CHOICE;
        case 2:
            if (menuResume(p)) {
                *round = 1;   // the round is not saved: we resume at round 1
                return STATE_PLAYING;
            }
            return STATE_MENU;
        default:
            return STATE_QUIT;
    }
}


static State stateRuleChoice(Game *p) {
    const char *names[] = {"Blackjack", "War", "Uno", "Mille Bornes",
                           "Dominoes", "7 Wonders", "Dobble"};
    const Rule *rules[] = {&RULE_BLACKJACK, &RULE_WAR, &RULE_UNO,
                           &RULE_MILLE_BORNES, &RULE_DOMINOES,
                           &RULE_SEVEN_WONDERS, &RULE_DOBBLE};

    printf("\nChoose a game:\n");
    for (int i = 0; i < 7; i++)
        printf("%d. %s\n", i + 1, names[i]);
    printf("8. Custom\n9. Back to menu\n");

    int choice = readChoice("Your game: ", 1, 9);
    if (choice == 9)
        return STATE_MENU;

    Rule r;
    if (choice == 8) {
        if (!customRuleQuestionnaire(&r)) {
            printf("Invalid settings, no game created.\n");
            return STATE_RULE_CHOICE;
        }
    } else {
        r = *rules[choice - 1];
        if (readYesNo("Change the settings of this game? (y/n): ")) {
            if (!customRuleQuestionnaire(&r)) {
                printf("Invalid settings, no game created.\n");
                return STATE_RULE_CHOICE;
            }
        }
    }

    if (!createGame(p, &r)) {
        printf("Could not create the game.\n");
        return STATE_MENU;
    }
    return STATE_ADD_PLAYERS;
}

static State stateAddPlayers(Game *p) {
    int n = readChoice("Number of players: ", 2, MAX_PLAYERS);
    char name[NAME_SIZE];
    int i = 0;
    while (i < n) {
        printf("Name of player %d: ", i + 1);
        readName(name, NAME_SIZE);
        if (name[0] == '\0' || !addPlayer(p, name))
            printf("Empty or already taken name, try again.\n");
        else
            i++;
    }
    return STATE_PLAYING;
}

static State statePlaying(Game *p, int *round) {
    printf("\n- Round %d -\n", *round);
    playTurn(p);

    // check for the end of the game after the turn
    (*round)++;
    if (isGameOver(p) ||
        (p->rule.num_rounds.active && *round > p->rule.num_rounds.value))
        return STATE_GAME_END;

    while (1) {
        printf("\n1. Next round\n2. Undo the last entry\n");
        printf("3. Save\n4. Ranking\n5. Save and go back to the menu\n");
        switch (readChoice("Your choice: ", 1, 5)) {
            case 1: return STATE_PLAYING;
            case 2: menuUndo(p); break;
            case 3: menuSave(p); break;
            case 4: showRanking(p); break;
            case 5: menuSave(p); return STATE_MENU;
        }
    }
}


static State stateGameEnd(const Game *p) {
    printf("\n Game over!\n");
    showRanking(p);
    return STATE_MENU;
}

void runAssistant(void) {
    printf("Hello, I am your game assistant.\n");
    printf("I will keep the scores of your game.\n");

    State state  = STATE_MENU;
    Game p ;
    int round = 1;
    while (state != STATE_QUIT) {
        switch (state) {
            case STATE_MENU:         state = stateMenu(&p, &round); break;
            case STATE_RULE_CHOICE:  state = stateRuleChoice(&p); break;
            case STATE_ADD_PLAYERS:  round = 1;
                                     state = stateAddPlayers(&p); break;
            case STATE_PLAYING:      state = statePlaying(&p, &round); break;
            case STATE_GAME_END:     state = stateGameEnd(&p); break;
            default:                 state = STATE_QUIT; break;
        }
    }
    printf("See you soon for a new game!\n");
}


#define DEFAULT_DB_FILE "game_assistant.db"
#define MAX_LISTED_GAMES 50

static bool readIntLocal(int *result) {
    char buffer[64];
    if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
        return false;
    }

    char *end = NULL;
    errno = 0;
    long val = strtol(buffer, &end, 10);
    if (end == buffer || errno == ERANGE || val < INT_MIN || val > INT_MAX) {
        return false;
    }
    while (*end == ' ' || *end == '\t' || *end == '\r' || *end == '\n') {
        end++;
    }
    if (*end != '\0') {
        return false;
    }

    *result = (int)val;
    return true;
}

void menuUndo(Game *p) {
    if (p == NULL) {
        return;
    }

    Entry last;
    if (!lastEntry(&p->history, &last)) {
        printf("Nothing to undo.\n");
        return;
    }

    const char *name = "unknown player";
    if (last.player_index >= 0 && last.player_index < p->num_players) {
        name = p->players[last.player_index].name;
    }

    /* Uncomment once Samuel has added src/game.c to CMakeLists.txt:
    if (undoLastEntry(p)) {
        printf("Entry undone for %s (%+d pts -> score restored to %d).\n",
            name, last.value, last.previous_score);
    } else {
        printf("Could not undo the last entry.\n");
    }
    */
    (void)name;
}

void menuSave(const Game *p) {
    if (p == NULL) {
        return;
    }

    if (saveGame(DEFAULT_DB_FILE, p)) {
        printf("Game saved successfully in '%s'.\n", DEFAULT_DB_FILE);
    } else {
        printf("Error while saving the game.\n");
    }
}

bool menuResume(Game *p) {
    if (p == NULL) {
        return false;
    }

    GameSummary summaries[MAX_LISTED_GAMES];
    int count = listGames(DEFAULT_DB_FILE, summaries, MAX_LISTED_GAMES);
    if (count <= 0) {
        printf("No saved game available.\n");
        return false;
    }

    printf("\n--- Saved games ---\n");
    for (int i = 0; i < count; i++) {
        printf("  [%d] %s (%d player%s)\n",
            summaries[i].id,
            summaries[i].date,
            summaries[i].num_players,
            summaries[i].num_players > 1 ? "s" : "");
    }
    printf("Enter the ID of the game to resume (0 to cancel): ");

    int chosen_id = 0;
    if (!readIntLocal(&chosen_id) || chosen_id <= 0) {
        printf("Resume cancelled.\n");
        return false;
    }

    if (loadGame(DEFAULT_DB_FILE, chosen_id, p)) {
        printf("Game #%d loaded (%d player%s).\n", chosen_id, p->num_players, p->num_players > 1 ? "s" : "");
        return true;
    }

    printf("Could not load game #%d.\n", chosen_id);
    return false;
}

void playTurn(Game *p) {
    for (int i = 0; i < p->num_players; i++) {
        if (p->players[i].eliminated) {
            continue;                       // an eliminated player no longer plays
        }
        printf("%s, enter your score:\n", p->players[i].name);
        int answer = readInt("Points: ");
        if (enterPoints(p, i, answer)) {
            printf("Next!\n");
        } else {
            printf("Invalid entry.\n");
            i--;                            // ask the same player again
        }
    }
}
