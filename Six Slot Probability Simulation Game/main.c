#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "game.h"
#include "cmd_ui.h"

/* Ask the human player for a name. */
int registerPlayer(struct Player *player) {
    int ch;

    printf("========== PLAYER REGISTRATION ==========\n");
    printf("Enter your name: ");

    if (fgets(player->name, sizeof(player->name), stdin) == NULL) {
        return 0;
    }

    /* Remove the newline and clear any extra characters. */
    if (strchr(player->name, '\n') == NULL) {
        while ((ch = getchar()) != '\n' && ch != EOF) {
            /* Clear the rest of the line. */
        }
    }

    player->name[strcspn(player->name, "\n")] = '\0';

    if (player->name[0] == '\0') {
        strcpy(player->name, "Player");
    }

    printf("Player registered!\n");
    return 1;
}

int main(void) {
    struct Player humanPlayer;
    struct Player computerPlayer;
    int slots[TOTAL_SLOTS] = {1, 2, 3, 4, 5, 6};
    int choice = -1;
    int inputStatus;

    srand((unsigned int)time(NULL));

    if (!registerPlayer(&humanPlayer)) {
        printf("Registration cancelled.\n");
        return 0;
    }

    strcpy(computerPlayer.name, "Computer");
    humanPlayer.health = STARTING_HEALTH;
    computerPlayer.health = STARTING_HEALTH;

    do {
        printf("\n====================================\n");
        printf("          SIX-SLOT SURVIVAL\n");
        printf("====================================\n");
        printf("1. Start Game\n");
        printf("2. Game Rules\n");
        printf("3. View Player Information\n");
        printf("4. View Health Status\n");
        printf("0. Exit\n");
        printf("------------------------------------\n");

        inputStatus = readInteger("Enter your choice: ", &choice);

        if (inputStatus == -1) {
            printf("\nInput ended. Exiting the game.\n");
            break;
        }

        if (inputStatus == 0) {
            printf("Invalid input. Enter a menu number.\n");
            continue;
        }

        switch (choice) {
            case 1:
                startGame(&humanPlayer, &computerPlayer, slots);
                break;

            case 2:
                displayRules();
                break;

            case 3:
                displayPlayerInformation(humanPlayer, computerPlayer);
                break;

            case 4:
                displayHealthStatus(humanPlayer, computerPlayer);
                break;

            case 0:
                printf("Thank you for playing!\n");
                break;

            default:
                printf("Invalid choice. Try again.\n");
        }

    } while (choice != 0);

    return 0;
}
