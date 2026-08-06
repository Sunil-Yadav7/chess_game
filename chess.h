#ifndef CHESS_V2_H
#define CHESS_V2_H

#include <iostream>
#include <vector>
#include <memory>
#include <string>
#include <cmath>
#include <optional>

enum class Color { WHITE, BLACK, NONE };

struct Position {
    int row;
    int col;

    bool isValid() const {
        return row >= 0 && row < 8 && col >= 0 && col < 8;
    }

    bool operator==(const Position& other) const {
        return row == other.row && col == other.col;
    }
};

class Board;

class Piece {
protected:
    Color color;

public:
    Piece(Color c) : color(c) {}
    virtual ~Piece() = default;

    Color getColor() const { return color; }
    virtual std::string getSymbol() const = 0;
    virtual bool isValidMove(Position src, Position dest, const Board& board) const = 0;
};

class Board {
private:
    std::unique_ptr<Piece> grid[8][8];
    std::optional<Position> enPassantTarget; // square where en-passant capture lands
    std::optional<Position> enPassantCapturedPawnPos; // location of pawn to remove on en-passant

    // Castling rights tracking
    bool whiteKingMoved = false;
    bool blackKingMoved = false;
    bool whiteRookAMoved = false; // a1
    bool whiteRookHMoved = false; // h1
    bool blackRookAMoved = false; // a8
    bool blackRookHMoved = false; // h8

public:
    Board();
    void reset();
    Piece* getPiece(Position pos) const;
    void setPiece(Position pos, std::unique_ptr<Piece> piece);
    bool movePiece(Position src, Position dest);
    Position findKing(Color color) const;
    bool isSquareUnderAttack(Position pos, Color attackerColor) const;
    bool isInCheck(Color color) const;
    void display() const;
};

class Pawn : public Piece {
public:
    Pawn(Color c) : Piece(c) {}
    std::string getSymbol() const override { return color == Color::WHITE ? "♙" : "♟"; }
    bool isValidMove(Position src, Position dest, const Board& board) const override;
};

class Knight : public Piece {
public:
    Knight(Color c) : Piece(c) {}
    std::string getSymbol() const override { return color == Color::WHITE ? "♘" : "♞"; }
    bool isValidMove(Position src, Position dest, const Board& board) const override;
};

class Bishop : public Piece {
public:
    Bishop(Color c) : Piece(c) {}
    std::string getSymbol() const override { return color == Color::WHITE ? "♗" : "♝"; }
    bool isValidMove(Position src, Position dest, const Board& board) const override;
};

class Rook : public Piece {
public:
    Rook(Color c) : Piece(c) {}
    std::string getSymbol() const override { return color == Color::WHITE ? "♖" : "♜"; }
    bool isValidMove(Position src, Position dest, const Board& board) const override;
};

class Queen : public Piece {
public:
    Queen(Color c) : Piece(c) {}
    std::string getSymbol() const override { return color == Color::WHITE ? "♕" : "♛"; }
    bool isValidMove(Position src, Position dest, const Board& board) const override;
};

class King : public Piece {
public:
    King(Color c) : Piece(c) {}
    std::string getSymbol() const override { return color == Color::WHITE ? "♔" : "♚"; }
    bool isValidMove(Position src, Position dest, const Board& board) const override;
};

class GameController {
private:
    Board board;
    Color turn;

    std::optional<Position> parseNotation(const std::string& str) const;

public:
    GameController();
    void start();
};

#endif