#ifndef GAME_H
#define GAME_H

#define TOTAL_ROUNDS 5
#define STARTING_HEALTH 100
#define DAMAGE_PER_MISTAKE 20
#define TOTAL_SLOTS 6

struct Player {
    char name[50];
    int health;
};

struct RoundResult {
    int humanCorrect;
    int computerCorrect;
};

void applyDamage(struct Player *player);
void resetPlayers(struct Player *human, struct Player *computer);

struct RoundResult evaluateRound(
    struct Player *human,
    struct Player *computer,
    int humanGuess,
    int computerGuess,
    int target
);

int getWinner(const struct Player *human, const struct Player *computer);
int determineSuddenDeathWinner(int humanGuess, int computerGuess, int target);

#endif
