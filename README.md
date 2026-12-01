
# Six-Slot Probability Simulation Game

**Game Name:** Six-Slot Survival  
**Programming Language:** C  
**Course:** CSE103 — Structured Programming  
**Interface:** Command-Line Interface (CMD)

## 1. Project Description

Six-Slot Survival is a beginner-level C programming project based on random number generation and probability.

The game allows a human player to compete against a computer opponent in a six-number guessing game. Both players make guesses between 1 and 6, while the program generates a random target number.

The project demonstrates structured programming concepts through a modular design that separates the game logic from the command-line interface.

## 2. Game Rules

- Each match has up to five regular rounds.
- Both players start with 100 health points (HP).
- A correct guess causes no damage.
- An incorrect guess reduces the player's HP by 20.
- Health cannot fall below zero.
- A player reaching zero HP is eliminated.
- The player with more remaining HP wins.
- If both players have equal HP, Sudden Death begins.
- In Sudden Death, the closest guess to the target wins.
- If both guesses are equally close, a random tie-break determines the winner.

## 3. Main Features

- Player registration
- Main menu
- Random number generation
- Six-number array
- Input validation
- Five-round gameplay
- Health management
- Health bar display
- Player information display
- Game rules display
- Winner determination
- Sudden Death
- Random tie-break
- Separate game engine and CMD interface

## 4. Project Files

| File | Purpose |
|---|---|
| `main.c` | Starts the program, registers the player, and displays the menu |
| `game.c` | Handles game rules, health updates, and winner decisions |
| `game.h` | Contains shared constants, structures, and function declarations |
| `cmd_ui.c` | Handles CMD input, output, and gameplay flow |
| `cmd_ui.h` | Contains CMD interface function declarations |

## 5. Requirements

- GCC C compiler
- Windows operating system
- Windows Command Prompt or compatible terminal
- VS Code or Code::Blocks (development environments)

## 6. How to Compile and Run

Open Command Prompt inside the `CMD_Version` folder.

Compile the program using:

```cmd
gcc -std=c11 -Wall -Wextra main.c game.c cmd_ui.c -o SixSlotGame.exe
```

Run the game using:

```cmd
SixSlotGame.exe
```

## 7. C Programming Concepts Used

- Variables and data types
- Conditional statements
- Loops
- Arrays
- Structures (`struct`)
- Functions
- Pointers
- Random number generation
- String handling
- Header files
- Modular programming
- Input validation

## 8. Project Status

The Command-Line Interface (CMD) version of Six-Slot Survival is the completed project version.

The program is organized into separate C source and header files to make the code easier to understand, maintain, and test.

**Course:** CSE103 — Structured Programming
