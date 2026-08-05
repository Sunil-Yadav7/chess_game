#ifndef CHESS_H
#define CHESS_H

#include <iostream>
#include <string>
#include <cmath>

enum PieceType { KING, QUEEN, BISHOP, KNIGHT, ROOK, PAWN, EMPTY };
enum Color { WHITE, BLACK, NONE };

class Square {
private:
    PieceType piece;
    Color color;
    int x, y;

public:
    Square();
    void setSpace(Square* space);
    void setEmpty();
    void setPieceAndColor(PieceType p, Color c);
    PieceType getPiece() const;
    Color getColor() const;
    void setX(int ex) { x = ex; }
    void setY(int why) { y = why; }
    int getX() const { return x; }
    int getY() const { return y; }
};

class Board {
private:
    Square square[8][8];
    Color turn;

    bool moveKing(Square* src, Square* dest);
    bool moveQueen(Square* src, Square* dest);
    bool moveBishop(Square* src, Square* dest);
    bool moveKnight(Square* src, Square* dest);
    bool moveRook(Square* src, Square* dest);
    bool movePawn(Square* src, Square* dest);
    bool makeMove(int x1, int y1, int x2, int y2);

public:
    Board();
    Square* getSquare(int x, int y);
    void printBoard() const;
    void setBoard();
    bool doMove();
    bool playGame();
};

#endif