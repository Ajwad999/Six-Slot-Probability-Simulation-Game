#include <stdio.h>
#include <stdlib.h>

#include "cmd_ui.h"

/* Select one number from the six-number array. */
int generateRandomSlot(const int slots[]) {
    int randomIndex = rand() % TOTAL_SLOTS;
    return slots[randomIndex];
}

/* Read an integer. Return 1 if valid, 0 if invalid, and -1 at end of input. */
int readInteger(const char message[], int *number) {
    char input[100];
    char extra;

    printf("%s", message);

    if (fgets(input, sizeof(input), stdin) == NULL) {
        return -1;
    }

    if (sscanf(input, " %d %c", number, &extra) != 1) {
        return 0;
    }

    return 1;
}

/* Keep asking until the player enters a number from 1 to 6. */
int getPlayerGuess(void) {
    int guess;
    int status;

    while (1) {
        status = readInteger("Enter your guess (1-6): ", &guess);

        if (status == -1) {
            return 0;
        }

        if (status == 0) {
            printf("Invalid input. Enter a whole number.\n");
        } else if (guess >= 1 && guess <= TOTAL_SLOTS) {
            return guess;
        } else {
            printf("Please enter a number between 1 and 6.\n");
        }
    }
}

/* Show one player's health as a simple bar. */
void displayHealthBar(struct Player player) {
    int i;
    int filledBlocks = player.health / 20;

    printf("%s HP: [", player.name);

    for (i = 0; i < 5; i++) {
        if (i < filledBlocks) {
            printf("#");
        } else {
            printf("-");
        }
    }

    printf("] %d/%d\n", player.health, STARTING_HEALTH);
}

void displayHealthStatus(struct Player human, struct Player computer) {
    printf("\n---------- HEALTH STATUS ----------\n");
    displayHealthBar(human);
    displayHealthBar(computer);
    printf("-----------------------------------\n");
}

void displayRules(void) {
    printf("\n============= GAME RULES =============\n");
    printf("1. There are six possible numbers: 1-6.\n");
    printf("2. Each match has five regular rounds.\n");
    printf("3. Both players start with 100 HP.\n");
    printf("4. A correct guess causes no damage.\n");
    printf("5. An incorrect guess costs 20 HP.\n");
    printf("6. Health cannot go below zero.\n");
    printf("7. The player with more HP wins.\n");
    printf("8. Equal HP leads to Sudden Death.\n");
    printf("======================================\n");
}

void displayPlayerInformation(struct Player human, struct Player computer) {
    printf("\n========= PLAYER INFORMATION =========\n");
    printf("Human Player: %s\n", human.name);
    printf("Human HP: %d\n", human.health);
    printf("Computer HP: %d\n", computer.health);
    printf("======================================\n");
}

/* Resolve a tie by comparing how close each guess is to the target. */
int suddenDeath(const int slots[]) {
    int humanGuess;
    int computerGuess;
    int target;
    int winner;

    printf("\n============= SUDDEN DEATH =============\n");
    printf("The closest guess to the target wins.\n");

    humanGuess = getPlayerGuess();

    if (humanGuess == 0) {
        return 0;
    }

    computerGuess = generateRandomSlot(slots);
    target = generateRandomSlot(slots);

    printf("\nYour guess: %d\n", humanGuess);
    printf("Computer's guess: %d\n", computerGuess);
    printf("Target number: %d\n", target);

    winner = determineSuddenDeathWinner(humanGuess, computerGuess, target);

    if (winner == 0) {
        printf("Both guesses are equally close. Random tie-break!\n");
        winner = rand() % 2 + 1;
    }

    return winner;
}

/* Run the regular rounds and display the final result. */
void startGame(struct Player *human, struct Player *computer, const int slots[]) {
    int round;
    int humanGuess;
    int computerGuess;
    int target;
    int winner;
    struct RoundResult result;

    resetPlayers(human, computer);

    printf("\n========== GAME STARTED ==========\n");
    displayHealthStatus(*human, *computer);

    for (round = 1; round <= TOTAL_ROUNDS; round++) {
        printf("\n========== ROUND %d ==========\n", round);

        humanGuess = getPlayerGuess();

        if (humanGuess == 0) {
            printf("Game cancelled because input ended.\n");
            return;
        }

        computerGuess = generateRandomSlot(slots);
        target = generateRandomSlot(slots);

        printf("\nYour guess: %d\n", humanGuess);
        printf("Computer's guess: %d\n", computerGuess);
        printf("Target number: %d\n", target);

        result = evaluateRound(
            human, computer, humanGuess, computerGuess, target
        );

        if (result.humanCorrect) {
            printf("%s guessed correctly!\n", human->name);
        } else {
            printf("%s guessed incorrectly and lost %d HP.\n",
                   human->name, DAMAGE_PER_MISTAKE);
        }

        if (result.computerCorrect) {
            printf("Computer guessed correctly!\n");
        } else {
            printf("Computer guessed incorrectly and lost %d HP.\n",
                   DAMAGE_PER_MISTAKE);
        }

        displayHealthStatus(*human, *computer);

        if (human->health == 0 || computer->health == 0) {
            printf("A player has reached zero HP. Regular rounds ended.\n");
            break;
        }
    }

    winner = getWinner(human, computer);

    if (winner == 0) {
        winner = suddenDeath(slots);

        if (winner == 0) {
            printf("Match cancelled because input ended.\n");
            return;
        }
    } else if (human->health > 0 && computer->health > 0) {
        printf("\nAll five regular rounds are complete.\n");
    }

    printf("\n========== MATCH FINISHED ==========\n");
    displayHealthStatus(*human, *computer);

    if (winner == 1) {
        printf("Winner: %s\n", human->name);
    } else {
        printf("Winner: Computer\n");
    }

    printf("====================================\n");
}
