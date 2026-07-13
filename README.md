# Console Chess Game in C++

<img width="462" height="290" alt="image" src="https://github.com/user-attachments/assets/843119ee-7536-4630-9063-cc8a1a014fa8" />


A two-player console-based chess game developed in C++ using object-oriented programming. Each chess piece is represented by its own class and implements its movement rules using inheritance and polymorphism.

## Features

- Two-player local gameplay
- Turn-based movement for White and Black
- Movement validation for every chess piece
- Piece capture
- Path obstruction detection
- Check and checkmate detection
- Prevention of moves that leave the king in check
- Colored pieces in supported terminals
- Chess coordinates such as `a2`, `e4`, and `h8`

## OOP Concepts Used

- Classes and objects
- Inheritance
- Polymorphism
- Encapsulation
- Virtual functions
- Constructors and destructors
- Dynamic memory allocation

## Class Structure

- `Piece` — base class for all chess pieces
- `Pawn`
- `Rook`
- `Knight`
- `Bishop`
- `Queen`
- `King`
- `Board` — manages the board and piece movement
- `Game` — controls the gameplay loop

## How to Compile

Using GCC:

    g++ main.cpp -o chess

## How to Run

On Windows:

    chess.exe

On Linux or macOS:

    ./chess

> The current code uses `system("cls")`, which is intended for Windows. Replace it with `system("clear")` when running on Linux or macOS.

## How to Play

1. White moves first.
2. Enter the coordinate of the piece you want to move.
3. Enter the destination coordinate.
4. Continue taking turns until checkmate.

Example:

    Enter the piece position (eg. b3): e2
    Enter the move position: e4

The columns range from `a` to `h`, while the rows range from `1` to `8`.

## Current Limitations

The following special chess rules are not currently implemented:

- Castling
- Pawn promotion
- En passant
- Stalemate and draw detection
- Move history and undo
- Saving and loading games

## Technologies

- C++
- C++ Standard Library
- ANSI terminal colors

## Future Improvements

- Add special chess rules
- Improve input validation
- Add stalemate and draw detection
- Display captured pieces
- Add move history and undo
- Create a graphical user interface
- Add a computer opponent

## Author

Developed as an object-oriented programming project in C++.
