#include <stdbool.h>
#include <stdio.h>
#include <rule.h>
#include <input.h>
#include <custom.h>

bool customRuleQuestionnaire(Rule *r)
{
    *r = (Rule){0};   // start from an empty rule, without any bound

    r->start_score = readInt("Starting score: ");

    int choice = readChoice("Who wins? 1 = highest score, 2 = lowest score: ", 1, 2);
    r->higher_wins = (choice == 1);

    r->num_categories = readChoice("Number of point categories (1 = simple score): ", 1, 20);

    int direction = readChoice("The score: 1 = goes up, 2 = goes down: ", 1, 2);
    bool descending = (direction == 2);
    bool ascending = (direction == 1);

    if (readYesNo("Is there a limit? (y/n): "))
    {
        int limit = readInt("Limit value: ");

        if (descending && limit >= r->start_score)
        {
            printf("The limit must be below the starting score.\n");
            return false;
        }

        if (ascending && limit <= r->start_score)
        {
            printf("The limit must be above the starting score.\n");
            return false;
        }

        // what happens when a player reaches the limit?
        bool hasEffect = false;

        if (readYesNo("Does the game end when a player reaches it? (y/n): "))
        {
            r->target = (Bound){true, limit};
            hasEffect = true;
        }

        // elimination only makes sense if the score goes down
        if (descending && readYesNo("Is the player who reaches it eliminated? (y/n): "))
        {
            r->elimination_threshold = (Bound){true, limit};
            hasEffect = true;
        }

        if (readYesNo("Is it impossible to go past the limit? (y/n): "))
        {
            if (descending)
            {
                r->score_min = (Bound){true, limit};
            }
            else
            {
                r->score_max = (Bound){true, limit};
            }
            r->on_overflow = OVERFLOW_REJECT;
            hasEffect = true;
        }

        if (!hasEffect)
        {
            printf("The limit must have at least one effect.\n");
            return false;
        }
    }

    int rounds = readChoice("Number of rounds (0 = no rounds): ", 0, 100);
    if (rounds > 0)
    {
        r->num_rounds = (Bound){true, rounds};
    }

    return isRuleValid(r);
}
