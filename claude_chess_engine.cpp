#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <climits>

enum PieceType { PAWN = 1, KNIGHT = 2, BISHOP = 3, ROOK = 4, QUEEN = 5, KING = 6 };
enum Color { WHITE = 8, BLACK = 16 };

class ChessEngine {
private:
    int board[8][8];
    bool whiteToMove;
    
    // Piece values for evaluation
    int pieceValues[7] = {0, 100, 320, 330, 500, 900, 20000}; // PAWN, KNIGHT, BISHOP, ROOK, QUEEN, KING
    
public:
    ChessEngine() {
        initializeBoard();
        whiteToMove = true;
    }
    
    void initializeBoard() {
        // Initialize empty board
        for (int i = 0; i < 8; i++) {
            for (int j = 0; j < 8; j++) {
                board[i][j] = 0;
            }
        }
        
        // Set up white pieces
        board[7][0] = WHITE | ROOK;   board[7][7] = WHITE | ROOK;
        board[7][1] = WHITE | KNIGHT; board[7][6] = WHITE | KNIGHT;
        board[7][2] = WHITE | BISHOP; board[7][5] = WHITE | BISHOP;
        board[7][3] = WHITE | QUEEN;
        board[7][4] = WHITE | KING;
        
        for (int i = 0; i < 8; i++) {
            board[6][i] = WHITE | PAWN;
        }
        
        // Set up black pieces
        board[0][0] = BLACK | ROOK;   board[0][7] = BLACK | ROOK;
        board[0][1] = BLACK | KNIGHT; board[0][6] = BLACK | KNIGHT;
        board[0][2] = BLACK | BISHOP; board[0][5] = BLACK | BISHOP;
        board[0][3] = BLACK | QUEEN;
        board[0][4] = BLACK | KING;
        
        for (int i = 0; i < 8; i++) {
            board[1][i] = BLACK | PAWN;
        }
    }
    
    void printBoard() {
        std::cout << "  a b c d e f g h\n";
        for (int i = 0; i < 8; i++) {
            std::cout << (8 - i) << " ";
            for (int j = 0; j < 8; j++) {
                char piece = getPieceChar(board[i][j]);
                std::cout << piece << " ";
            }
            std::cout << (8 - i) << "\n";
        }
        std::cout << "  a b c d e f g h\n\n";
    }
    
private:
    char getPieceChar(int piece) {
        if (piece == 0) return '.';
        
        int type = piece & 7;
        bool isWhite = (piece & WHITE) != 0;
        
        char chars[] = {'.', 'P', 'N', 'B', 'R', 'Q', 'K'};
        char c = chars[type];
        
        return isWhite ? c : (c + 32); // lowercase for black
    }
    
    bool isValidSquare(int row, int col) {
        return row >= 0 && row < 8 && col >= 0 && col < 8;
    }
    
    bool isPieceColor(int piece, int color) {
        return (piece & color) != 0;
    }
    
public:
    struct Move {
        int fromRow, fromCol, toRow, toCol;
        int capturedPiece;
        
        Move(int fr, int fc, int tr, int tc, int cap = 0) 
            : fromRow(fr), fromCol(fc), toRow(tr), toCol(tc), capturedPiece(cap) {}
    };
    
    std::vector<Move> generateMoves() {
        std::vector<Move> moves;
        int playerColor = whiteToMove ? WHITE : BLACK;
        
        for (int i = 0; i < 8; i++) {
            for (int j = 0; j < 8; j++) {
                if (board[i][j] != 0 && isPieceColor(board[i][j], playerColor)) {
                    generatePieceMoves(i, j, moves);
                }
            }
        }
        
        return moves;
    }
    
private:
    void generatePieceMoves(int row, int col, std::vector<Move>& moves) {
        int piece = board[row][col];
        int type = piece & 7;
        int color = piece & 24;
        
        switch (type) {
            case PAWN:
                generatePawnMoves(row, col, moves, color);
                break;
            case KNIGHT:
                generateKnightMoves(row, col, moves, color);
                break;
            case BISHOP:
                generateBishopMoves(row, col, moves, color);
                break;
            case ROOK:
                generateRookMoves(row, col, moves, color);
                break;
            case QUEEN:
                generateQueenMoves(row, col, moves, color);
                break;
            case KING:
                generateKingMoves(row, col, moves, color);
                break;
        }
    }
    
    void generatePawnMoves(int row, int col, std::vector<Move>& moves, int color) {
        int direction = (color == WHITE) ? -1 : 1;
        int startRow = (color == WHITE) ? 6 : 1;
        
        // Forward move
        if (isValidSquare(row + direction, col) && board[row + direction][col] == 0) {
            moves.push_back(Move(row, col, row + direction, col));
            
            // Double forward from starting position
            if (row == startRow && board[row + 2 * direction][col] == 0) {
                moves.push_back(Move(row, col, row + 2 * direction, col));
            }
        }
        
        // Captures
        for (int dc = -1; dc <= 1; dc += 2) {
            int newRow = row + direction;
            int newCol = col + dc;
            
            if (isValidSquare(newRow, newCol) && board[newRow][newCol] != 0 && 
                !isPieceColor(board[newRow][newCol], color)) {
                moves.push_back(Move(row, col, newRow, newCol, board[newRow][newCol]));
            }
        }
    }
    
    void generateKnightMoves(int row, int col, std::vector<Move>& moves, int color) {
        int knightMoves[8][2] = {{-2,-1}, {-2,1}, {-1,-2}, {-1,2}, {1,-2}, {1,2}, {2,-1}, {2,1}};
        
        for (int i = 0; i < 8; i++) {
            int newRow = row + knightMoves[i][0];
            int newCol = col + knightMoves[i][1];
            
            if (isValidSquare(newRow, newCol) && 
                (board[newRow][newCol] == 0 || !isPieceColor(board[newRow][newCol], color))) {
                moves.push_back(Move(row, col, newRow, newCol, board[newRow][newCol]));
            }
        }
    }
    
    void generateSlidingMoves(int row, int col, std::vector<Move>& moves, int color, 
                             const std::vector<std::pair<int,int>>& directions) {
        for (auto& dir : directions) {
            for (int i = 1; i < 8; i++) {
                int newRow = row + i * dir.first;
                int newCol = col + i * dir.second;
                
                if (!isValidSquare(newRow, newCol)) break;
                
                if (board[newRow][newCol] == 0) {
                    moves.push_back(Move(row, col, newRow, newCol));
                } else {
                    if (!isPieceColor(board[newRow][newCol], color)) {
                        moves.push_back(Move(row, col, newRow, newCol, board[newRow][newCol]));
                    }
                    break;
                }
            }
        }
    }
    
    void generateBishopMoves(int row, int col, std::vector<Move>& moves, int color) {
        std::vector<std::pair<int,int>> directions = {{-1,-1}, {-1,1}, {1,-1}, {1,1}};
        generateSlidingMoves(row, col, moves, color, directions);
    }
    
    void generateRookMoves(int row, int col, std::vector<Move>& moves, int color) {
        std::vector<std::pair<int,int>> directions = {{-1,0}, {1,0}, {0,-1}, {0,1}};
        generateSlidingMoves(row, col, moves, color, directions);
    }
    
    void generateQueenMoves(int row, int col, std::vector<Move>& moves, int color) {
        std::vector<std::pair<int,int>> directions = {{-1,-1}, {-1,0}, {-1,1}, {0,-1}, {0,1}, {1,-1}, {1,0}, {1,1}};
        generateSlidingMoves(row, col, moves, color, directions);
    }
    
    void generateKingMoves(int row, int col, std::vector<Move>& moves, int color) {
        for (int dr = -1; dr <= 1; dr++) {
            for (int dc = -1; dc <= 1; dc++) {
                if (dr == 0 && dc == 0) continue;
                
                int newRow = row + dr;
                int newCol = col + dc;
                
                if (isValidSquare(newRow, newCol) && 
                    (board[newRow][newCol] == 0 || !isPieceColor(board[newRow][newCol], color))) {
                    moves.push_back(Move(row, col, newRow, newCol, board[newRow][newCol]));
                }
            }
        }
    }
    
public:
    bool makeMove(const Move& move) {
        // Simple move execution (no validation for now)
        board[move.toRow][move.toCol] = board[move.fromRow][move.fromCol];
        board[move.fromRow][move.fromCol] = 0;
        whiteToMove = !whiteToMove;
        return true;
    }
    
    void undoMove(const Move& move) {
        board[move.fromRow][move.fromCol] = board[move.toRow][move.toCol];
        board[move.toRow][move.toCol] = move.capturedPiece;
        whiteToMove = !whiteToMove;
    }
    
    int evaluate() {
        int score = 0;
        
        for (int i = 0; i < 8; i++) {
            for (int j = 0; j < 8; j++) {
                if (board[i][j] != 0) {
                    int type = board[i][j] & 7;
                    int value = pieceValues[type];
                    
                    if (isPieceColor(board[i][j], WHITE)) {
                        score += value;
                    } else {
                        score -= value;
                    }
                }
            }
        }
        
        return whiteToMove ? score : -score;
    }
    
    int minimax(int depth, int alpha, int beta, bool maximizing) {
        if (depth == 0) {
            return evaluate();
        }
        
        std::vector<Move> moves = generateMoves();
        
        if (maximizing) {
            int maxEval = INT_MIN;
            for (const Move& move : moves) {
                makeMove(move);
                int eval = minimax(depth - 1, alpha, beta, false);
                undoMove(move);
                
                maxEval = std::max(maxEval, eval);
                alpha = std::max(alpha, eval);
                
                if (beta <= alpha) break; // Alpha-beta pruning
            }
            return maxEval;
        } else {
            int minEval = INT_MAX;
            for (const Move& move : moves) {
                makeMove(move);
                int eval = minimax(depth - 1, alpha, beta, true);
                undoMove(move);
                
                minEval = std::min(minEval, eval);
                beta = std::min(beta, eval);
                
                if (beta <= alpha) break; // Alpha-beta pruning
            }
            return minEval;
        }
    }
    
    Move findBestMove(int depth = 4) {
        std::vector<Move> moves = generateMoves();
        Move bestMove = moves[0];
        int bestValue = INT_MIN;
        
        for (const Move& move : moves) {
            makeMove(move);
            int value = minimax(depth - 1, INT_MIN, INT_MAX, false);
            undoMove(move);
            
            if (value > bestValue) {
                bestValue = value;
                bestMove = move;
            }
        }
        
        return bestMove;
    }
    
    std::string moveToString(const Move& move) {
        char files[] = "abcdefgh";
        return std::string(1, files[move.fromCol]) + std::to_string(8 - move.fromRow) + 
               std::string(1, files[move.toCol]) + std::to_string(8 - move.toRow);
    }
};

int main() {
    ChessEngine engine;
    
    std::cout << "Basic Chess Engine\n";
    std::cout << "==================\n\n";
    
    engine.printBoard();
    
    // Example: Find and make best move
    ChessEngine::Move bestMove = engine.findBestMove(3);
    std::cout << "Best move: " << engine.moveToString(bestMove) << "\n\n";
    
    engine.makeMove(bestMove);
    engine.printBoard();
    
    return 0;
}