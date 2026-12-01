#include <stdlib.h>

#include "game.h"

/* Reduce health without allowing it to go below zero. */
void applyDamage(struct Player *player) {
    player->health -= DAMAGE_PER_MISTAKE;

    if (player->health < 0) {
        player->health = 0;
    }
}

/* Restore both players' starting health. */
void resetPlayers(struct Player *human, struct Player *computer) {
    human->health = STARTING_HEALTH;
    computer->health = STARTING_HEALTH;
}

/* Check guesses and update health for one round. */
struct RoundResult evaluateRound(
    struct Player *human,
    struct Player *computer,
    int humanGuess,
    int computerGuess,
    int target
) {
    struct RoundResult result;

    result.humanCorrect = (humanGuess == target);
    result.computerCorrect = (computerGuess == target);

    if (!result.humanCorrect) {
        applyDamage(human);
    }

    if (!result.computerCorrect) {
        applyDamage(computer);
    }

    return result;
}

/* Return 1 for the human, 2 for the computer, or 0 for a tie. */
int getWinner(const struct Player *human, const struct Player *computer) {
    if (human->health > computer->health) {
        return 1;
    }

    if (computer->health > human->health) {
        return 2;
    }

    return 0;
}

/* The guess closest to the target wins Sudden Death. */
int determineSuddenDeathWinner(int humanGuess, int computerGuess, int target) {
    int humanDistance = abs(humanGuess - target);
    int computerDistance = abs(computerGuess - target);

    if (humanDistance < computerDistance) {
        return 1;
    }

    if (computerDistance < humanDistance) {
        return 2;
    }

    return 0;
}
