# Chess Game in C++

A console-based chess game implemented in C++ with full rules, including check, checkmate, stalemate, and move validation.  
Play using algebraic notation (e.g., `e2e4`) with a classic coordinate-based board display.

## Features
- Complete chess rules:
  - Pawn, Rook, Knight, Bishop, Queen, King moves
  - Check, checkmate, stalemate detection
  - Prevents moves that leave your king in check
- Turn-based play for White and Black
- Simple text-based UI for the terminal

## How to Play
1. **Compile the program**:
   ```bash
   g++ chess.cpp -o chess

2. Run the game
   ./chess

3. Enter moves in this format
   e2e4
where e2 is the starting square and e4 is the destination.
4. Quit anytime by typing
   quit
5. Example Gameplay
     a b c d e f g h
8 r n b q k b n r 8
7 p p p p p p p p 7
6 . . . . . . . . 6
5 . . . . . . . . 5
4 . . . . . . . . 4
3 . . . . . . . . 3
2 P P P P P P P P 2
1 R N B Q K B N R 1
  a b c d e f g h

White's turn. Enter move: e2e4

Requirements
C++ compiler supporting C++11 or later

Works on Linux, macOS, and Windows (with MinGW or similar)

License
This project is open source and available under the MIT License.
