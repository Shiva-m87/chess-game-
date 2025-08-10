#include <iostream>
#include <vector>
#include <string>
#include <cctype>
#include <algorithm>

enum PieceType { EMPTY, PAWN, ROOK, KNIGHT, BISHOP, QUEEN, KING };
enum Color { NONE, WHITE, BLACK };

struct Piece {
    PieceType type;
    Color color;
    
    Piece(PieceType t = EMPTY, Color c = NONE) : type(t), color(c) {}
};

struct Move {
    int fromRow, fromCol, toRow, toCol;
    Move(int fr, int fc, int tr, int tc) : fromRow(fr), fromCol(fc), toRow(tr), toCol(tc) {}
};

class Chess {
private:
    Piece board[8][8];
    Color currentPlayer;
    bool gameOver;
    
public:
    Chess() : currentPlayer(WHITE), gameOver(false) {
        initializeBoard();
    }
    
    void initializeBoard() {
        // Clear board
        for (int i = 0; i < 8; i++) {
            for (int j = 0; j < 8; j++) {
                board[i][j] = Piece();
            }
        }
        
        // Place white pieces
        board[7][0] = Piece(ROOK, WHITE);
        board[7][1] = Piece(KNIGHT, WHITE);
        board[7][2] = Piece(BISHOP, WHITE);
        board[7][3] = Piece(QUEEN, WHITE);
        board[7][4] = Piece(KING, WHITE);
        board[7][5] = Piece(BISHOP, WHITE);
        board[7][6] = Piece(KNIGHT, WHITE);
        board[7][7] = Piece(ROOK, WHITE);
        
        for (int i = 0; i < 8; i++) {
            board[6][i] = Piece(PAWN, WHITE);
        }
        
        // Place black pieces
        board[0][0] = Piece(ROOK, BLACK);
        board[0][1] = Piece(KNIGHT, BLACK);
        board[0][2] = Piece(BISHOP, BLACK);
        board[0][3] = Piece(QUEEN, BLACK);
        board[0][4] = Piece(KING, BLACK);
        board[0][5] = Piece(BISHOP, BLACK);
        board[0][6] = Piece(KNIGHT, BLACK);
        board[0][7] = Piece(ROOK, BLACK);
        
        for (int i = 0; i < 8; i++) {
            board[1][i] = Piece(PAWN, BLACK);
        }
    }
    
    void displayBoard() {
        std::cout << "\n  a b c d e f g h\n";
        for (int i = 0; i < 8; i++) {
            std::cout << 8 - i << " ";
            for (int j = 0; j < 8; j++) {
                char piece = getPieceChar(board[i][j]);
                std::cout << piece << " ";
            }
            std::cout << 8 - i << "\n";
        }
        std::cout << "  a b c d e f g h\n";
    }
    
    char getPieceChar(const Piece& p) {
        if (p.type == EMPTY) return '.';
        
        char base;
        switch (p.type) {
            case PAWN: base = 'P'; break;
            case ROOK: base = 'R'; break;
            case KNIGHT: base = 'N'; break;
            case BISHOP: base = 'B'; break;
            case QUEEN: base = 'Q'; break;
            case KING: base = 'K'; break;
            default: base = '.'; break;
        }
        
        return (p.color == WHITE) ? base : tolower(base);
    }
    
    bool isValidPosition(int row, int col) {
        return row >= 0 && row < 8 && col >= 0 && col < 8;
    }
    
    bool isValidMove(const Move& move) {
        // Check bounds
        if (!isValidPosition(move.fromRow, move.fromCol) || 
            !isValidPosition(move.toRow, move.toCol)) {
            return false;
        }
        
        Piece& fromPiece = board[move.fromRow][move.fromCol];
        Piece& toPiece = board[move.toRow][move.toCol];
        
        // Check if there's a piece to move
        if (fromPiece.type == EMPTY) return false;
        
        // Check if it's the right player's turn
        if (fromPiece.color != currentPlayer) return false;
        
        // Can't capture own piece
        if (toPiece.color == currentPlayer) return false;
        
        // Check piece-specific movement rules
        return isValidPieceMove(move);
    }
    
    bool isValidPieceMove(const Move& move) {
        Piece& piece = board[move.fromRow][move.fromCol];
        int dr = move.toRow - move.fromRow;
        int dc = move.toCol - move.fromCol;
        
        switch (piece.type) {
            case PAWN:
                return isValidPawnMove(move);
            case ROOK:
                return (dr == 0 || dc == 0) && isPathClear(move);
            case KNIGHT:
                return (abs(dr) == 2 && abs(dc) == 1) || (abs(dr) == 1 && abs(dc) == 2);
            case BISHOP:
                return abs(dr) == abs(dc) && isPathClear(move);
            case QUEEN:
                return (dr == 0 || dc == 0 || abs(dr) == abs(dc)) && isPathClear(move);
            case KING:
                return abs(dr) <= 1 && abs(dc) <= 1;
            default:
                return false;
        }
    }
    
    bool isValidPawnMove(const Move& move) {
        Piece& piece = board[move.fromRow][move.fromCol];
        int dr = move.toRow - move.fromRow;
        int dc = move.toCol - move.fromCol;
        
        int direction = (piece.color == WHITE) ? -1 : 1;
        
        // Forward move
        if (dc == 0) {
            if (dr == direction && board[move.toRow][move.toCol].type == EMPTY) {
                return true;
            }
            // Initial two-square move
            if (dr == 2 * direction && 
                ((piece.color == WHITE && move.fromRow == 6) || 
                 (piece.color == BLACK && move.fromRow == 1)) &&
                board[move.toRow][move.toCol].type == EMPTY &&
                board[move.fromRow + direction][move.fromCol].type == EMPTY) {
                return true;
            }
        }
        // Diagonal capture
        else if (abs(dc) == 1 && dr == direction) {
            return board[move.toRow][move.toCol].type != EMPTY;
        }
        
        return false;
    }
    
    bool isPathClear(const Move& move) {
        int dr = (move.toRow > move.fromRow) ? 1 : (move.toRow < move.fromRow) ? -1 : 0;
        int dc = (move.toCol > move.fromCol) ? 1 : (move.toCol < move.fromCol) ? -1 : 0;
        
        int r = move.fromRow + dr;
        int c = move.fromCol + dc;
        
        while (r != move.toRow || c != move.toCol) {
            if (board[r][c].type != EMPTY) return false;
            r += dr;
            c += dc;
        }
        
        return true;
    }
    
    bool isInCheck(Color color) {
        // Find the king
        int kingRow = -1, kingCol = -1;
        for (int i = 0; i < 8; i++) {
            for (int j = 0; j < 8; j++) {
                if (board[i][j].type == KING && board[i][j].color == color) {
                    kingRow = i;
                    kingCol = j;
                    break;
                }
            }
            if (kingRow != -1) break;
        }
        
        // Check if any opponent piece can attack the king
        Color opponent = (color == WHITE) ? BLACK : WHITE;
        for (int i = 0; i < 8; i++) {
            for (int j = 0; j < 8; j++) {
                if (board[i][j].color == opponent) {
                    Move attackMove(i, j, kingRow, kingCol);
                    if (isValidPieceMove(attackMove)) {
                        return true;
                    }
                }
            }
        }
        
        return false;
    }
    
    bool wouldBeInCheck(const Move& move) {
        // Make temporary move
        Piece tempPiece = board[move.toRow][move.toCol];
        board[move.toRow][move.toCol] = board[move.fromRow][move.fromCol];
        board[move.fromRow][move.fromCol] = Piece();
        
        bool inCheck = isInCheck(currentPlayer);
        
        // Restore board
        board[move.fromRow][move.fromCol] = board[move.toRow][move.toCol];
        board[move.toRow][move.toCol] = tempPiece;
        
        return inCheck;
    }
    
    void makeMove(const Move& move) {
        board[move.toRow][move.toCol] = board[move.fromRow][move.fromCol];
        board[move.fromRow][move.fromCol] = Piece();
        
        // Switch players
        currentPlayer = (currentPlayer == WHITE) ? BLACK : WHITE;
    }
    
    Move parseMove(const std::string& input) {
        if (input.length() != 4) {
            return Move(-1, -1, -1, -1);
        }
        
        int fromCol = input[0] - 'a';
        int fromRow = 8 - (input[1] - '0');
        int toCol = input[2] - 'a';
        int toRow = 8 - (input[3] - '0');
        
        return Move(fromRow, fromCol, toRow, toCol);
    }
    
    bool hasValidMoves(Color color) {
        for (int i = 0; i < 8; i++) {
            for (int j = 0; j < 8; j++) {
                if (board[i][j].color == color) {
                    for (int ti = 0; ti < 8; ti++) {
                        for (int tj = 0; tj < 8; tj++) {
                            Move move(i, j, ti, tj);
                            if (isValidMove(move) && !wouldBeInCheck(move)) {
                                return true;
                            }
                        }
                    }
                }
            }
        }
        return false;
    }
    
    void play() {
        std::cout << "Welcome to Chess!\n";
        std::cout << "Enter moves in format: e2e4 (from e2 to e4)\n";
        std::cout << "Type 'quit' to exit\n\n";
        
        while (!gameOver) {
            displayBoard();
            
            std::string playerName = (currentPlayer == WHITE) ? "White" : "Black";
            std::cout << "\n" << playerName << "'s turn. ";
            
            if (isInCheck(currentPlayer)) {
                std::cout << "You are in check! ";
            }
            
            std::cout << "Enter move: ";
            
            std::string input;
            std::cin >> input;
            
            if (input == "quit") {
                gameOver = true;
                break;
            }
            
            Move move = parseMove(input);
            
            if (move.fromRow == -1) {
                std::cout << "Invalid input format. Use format like 'e2e4'\n";
                continue;
            }
            
            if (!isValidMove(move)) {
                std::cout << "Invalid move. Try again.\n";
                continue;
            }
            
            if (wouldBeInCheck(move)) {
                std::cout << "Move would leave you in check. Try again.\n";
                continue;
            }
            
            makeMove(move);
            
            // Check for checkmate or stalemate
            if (!hasValidMoves(currentPlayer)) {
                displayBoard();
                if (isInCheck(currentPlayer)) {
                    std::string winner = (currentPlayer == WHITE) ? "Black" : "White";
                    std::cout << "\nCheckmate! " << winner << " wins!\n";
                } else {
                    std::cout << "\nStalemate! It's a draw!\n";
                }
                gameOver = true;
            }
        }
        
        std::cout << "Thanks for playing!\n";
    }
};

int main() {
    Chess game;
    game.play();
    return 0;
}