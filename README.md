# C++ Command-Line Chess Game

A terminal-based 2-player chess game written in modern C++17. This project demonstrates clean software design, transitioning from procedural matrix manipulation to an object-oriented architecture utilizing modern C++ memory management and dynamic polymorphism.

---

## Features

- **Algebraic Move Notation:** Input moves naturally using standard coordinates (for example, `e2e4`, `g1f3`).
- **Object-Oriented Design:** Polymorphic piece representation using abstract base classes and standard smart pointers (`std::unique_ptr`).
- **Safety & Validation:**
  - Move validation per piece rule set for pawns, rooks, knights, bishops, queens, and kings.
  - Detection of path obstructions, with knights able to jump over pieces.
  - Validation against self-captures and out-of-bounds moves.
- **Check Detection & Pin Enforcement:** Prevents players from making illegal moves that leave or put their king in check.
- **Cross-Platform Visuals:** Clear board rendering using UTF-8 Unicode chess symbols (`♔`, `♕`, `♖`, `♗`, `♘`, `♙`).

---

## Project Structure

```text
.
├── chess.h       # Class declarations, interfaces, and piece inheritance hierarchy
├── chess.cpp     # Implementation of movement rules, board state, and game controller logic
├── main.cpp      # Entry point for execution
└── README.md     # Documentation
```

## Build & Compilation Instructions

### Prerequisites

- A modern C++ compiler supporting C++17 or higher, such as g++, clang++, or MSVC.
- Optional: CMake 3.12+ for cross-platform building.

### Method 1: Command Line (g++ / clang++)

#### Linux / macOS

```bash
# Compile
g++ -std=c++17 main.cpp chess.cpp -o chess_game

# Run
./chess_game
```

#### Windows (MinGW)

```dos
:: Compile
g++ -std=c++17 main.cpp chess.cpp -o chess_game.exe

:: Run
chess_game.exe
```

### Method 2: Using CMake

```bash
# Create build directory
mkdir build && cd build

# Generate build files and compile
cmake ..
cmake --build .

# Run application
./chess_game        # On Linux/macOS
.\chess_game.exe    # On Windows
```

## How to Play

- **Board Display:** The board prints with row ranks 1-8 and column files a-h.
- **Move Input:** Enter source and target coordinates combined as a 4-character string. For example, `e2e4` moves the piece from e2 to e4.
- **Turn Progression:** Players alternate between White and Black.
- **Special Notices:** The controller alerts players when a king is in CHECK. Moves that leave the king exposed are disallowed.
- **Exit:** Type `quit` during any turn to end the match.

```text
    a   b   c   d   e   f  g   h
  +------------------------------+
8 | ♜  ♞  ♝  ♛  ♚  ♝  ♞  ♜ | 8
7 | ♟  ♟  ♟  ♟  ♟  ♟  ♟  ♟ | 7
6 | .   .   .   .   .   .   .  .  | 6
5 | .   .   .   .   .   .   .  .  | 5
4 | .   .   .   .   .   .   .  .  | 4
3 | .   .   .   .   .   .   .  .  | 3
2 | ♙  ♙  ♙  ♙  ♙  ♙  ♙  ♙ | 2
1 | ♖  ♘  ♗  ♕  ♔  ♗  ♘  ♖ | 1
  +-------------------------------+
     a   b   c   d   e   f  g   h

White's move (for example, e2e4 or 'quit'):
```

## Development Roadmap

- [x] Basic move validation and board rendering.
- [x] Refactor architecture using dynamic polymorphism (Piece base class).
- [x] Check detection and pinned piece logic.
- [ ] Special moves support:
  - [ ] Castling (O-O / O-O-O)
  - [ ] En passant
  - [ ] Pawn promotion (selecting queen, rook, bishop, or knight)
- [ ] Checkmate / stalemate evaluation engine.
- [ ] PGN (Portable Game Notation) export/import.
