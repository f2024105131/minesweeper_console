# minesweeper_console
Minesweeper game with user authentication (signup/signin), difficulty levels, save/load functionality, and colorful console UI, written in C++.
# 💣 Minesweeper Console Game

A feature-rich console-based Minesweeper game with user authentication, multiple difficulty levels, and colorful ASCII art interface.

## ✨ Features

- **User Authentication System**
  - Sign up with username and password
  - Sign in with existing credentials
  - Input validation for names (alphabets only) and passwords (numbers only)

- **Game Features**
  - 3 Difficulty Levels (Beginner: 9x9, Intermediate: 16x16, Advanced: 24x24)
  - Real-time move counter
  - Adjacent mine detection
  - Auto-reveal of empty cells
  - Win/Loss tracking
  - Move count tracking

- **Additional Features**
  - Game instructions
  - Hint system
  - Save game board to file
  - Sound effects (bomb blast on Windows)
  - Color-coded console output
  - ASCII art headers

## 🎮 How to Play

1. **Sign Up**: Create a new account with a valid name (letters only) and numeric password
2. **Sign In**: Login with your credentials
3. **Select Difficulty**: Choose from Beginner, Intermediate, or Advanced
4. **Play**: Enter row and column numbers to reveal cells
5. **Win**: Reveal all safe cells without hitting any mines
6. **Save**: Game board automatically saves to file after game over

## 🚀 Installation & Compilation

### Prerequisites
- C++ compiler (g++ or Visual Studio)
- Windows (for full sound support) or Linux/Mac (basic functionality)

### Windows Compilation (with sound)
```bash
g++ minesweeper.cpp -o minesweeper.exe -lwinmm
