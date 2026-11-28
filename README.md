# Super Tic Tac Toe

A simple console-based **Super Tic Tac Toe** game written in C, created for fun as a small programming project.

The game is played on a 3×3 grid of smaller Tic Tac Toe boards, creating a larger 3×3 game.

## Features

- Play against the computer.
- Randomly decides who starts first.
- Two symbols: X and O.
- The computer makes random moves.
- Tracks winners of individual boards.
- Determines the overall winner or a draw.
- Displays the game directly in the console.

## How to Play

1. The game starts with either you or the computer, chosen randomly.
2. Each turn, you play in a small 3×3 board.
3. The cell you choose determines which small board the next player must play in.
4. If that board has already been won or completed, the next player can choose any available board.
5. Win three small boards in a row, column, or diagonal to win the entire game!

## Built With

- C
- Standard C libraries
- Windows API (`windows.h`)

## Running the Project

This project was developed for Windows.

Compile the Super Tic Tac Toe version using GCC:

```bash
gcc super_tic_tac_toe.c -o super_tic_tac_toe
```

Run it:

```bash
./super_tic_tac_toe
```

## Project Structure

The repository contains two implementations:

- **Tic Tac Toe:** A basic 3×3 Tic Tac Toe game against the computer.
- **Super Tic Tac Toe:** An extended version featuring nine interconnected boards.

## What I Practiced

- Working with structures (`struct`) in C.
- Using arrays to represent game boards.
- Passing structures to functions using pointers.
- Implementing game logic and winner detection.
- Using loops and conditional statements.
- Generating random numbers with `rand()` and `srand()`.

---

*A small project made for fun and practice.*
a small tic tac toe game, coded in C lang. has both the simple and super vesions
