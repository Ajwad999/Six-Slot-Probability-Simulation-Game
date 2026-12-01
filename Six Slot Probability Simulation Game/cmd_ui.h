#ifndef CMD_UI_H
#define CMD_UI_H

#include "game.h"

int generateRandomSlot(const int slots[]);
int readInteger(const char message[], int *number);
int getPlayerGuess(void);

void displayHealthBar(struct Player player);
void displayHealthStatus(struct Player human, struct Player computer);
void displayRules(void);
void displayPlayerInformation(struct Player human, struct Player computer);

void startGame(struct Player *human, struct Player *computer, const int slots[]);
int suddenDeath(const int slots[]);

#endif
