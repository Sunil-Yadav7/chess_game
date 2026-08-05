#include "Chess.h"

Square::Square() : piece(EMPTY), color(NONE), x(0), y(0) {}

void Square::setSpace(Square* space) {
    color = space->getColor();
    piece = space->getPiece();
}

void Square::setEmpty() {
    color = NONE;
    piece = EMPTY;
}

PieceType Square::getPiece() const {
    return piece;
}

Color Square::getColor() const {
    return color;
}

void Square::setPieceAndColor(PieceType p, Color c) {
    piece = p;
    color = c;
}

Board::Board() : turn(WHITE) {}

Square* Board::getSquare(int x, int y) {
    return &square[x][y];
}

void Board::printBoard() const {
    std::cout << "\n    a  b  c  d  e  f  g  h\n";
    std::cout << "  +------------------------+\n";
    for (int i = 7; i >= 0; i--) {
        std::cout << i + 1 << " |";
        for (int j = 0; j < 8; j++) {
            PieceType p = square[j][i].getPiece();
            Color c = square[j][i].getColor();

            switch (p) {
                case KING:   std::cout << (c == WHITE ? " K " : " k "); break;
                case QUEEN:  std::cout << (c == WHITE ? " Q " : " q "); break;
                case BISHOP: std::cout << (c == WHITE ? " B " : " b "); break;
                case KNIGHT: std::cout << (c == WHITE ? " N " : " n "); break;
                case ROOK:   std::cout << (c == WHITE ? " R " : " r "); break;
                case PAWN:   std::cout << (c == WHITE ? " P " : " p "); break;
                case EMPTY:  std::cout << " . "; break;
                default:     std::cout << " ? "; break;
            }
        }
        std::cout << "| " << i + 1 << "\n";
    }
    std::cout << "  +------------------------+\n";
    std::cout << "    a  b  c  d  e  f  g  h\n\n";
}

void Board::setBoard() {
    turn = WHITE;
    
    // Set pieces for White
    square[0][0].setPieceAndColor(ROOK, WHITE);
    square[1][0].setPieceAndColor(KNIGHT, WHITE);
    square[2][0].setPieceAndColor(BISHOP, WHITE);
    square[3][0].setPieceAndColor(QUEEN, WHITE);
    square[4][0].setPieceAndColor(KING, WHITE);
    square[5][0].setPieceAndColor(BISHOP, WHITE);
    square[6][0].setPieceAndColor(KNIGHT, WHITE);
    square[7][0].setPieceAndColor(ROOK, WHITE);

    // Set pieces for Black
    square[0][7].setPieceAndColor(ROOK, BLACK);
    square[1][7].setPieceAndColor(KNIGHT, BLACK);
    square[2][7].setPieceAndColor(BISHOP, BLACK);
    square[3][7].setPieceAndColor(QUEEN, BLACK);
    square[4][7].setPieceAndColor(KING, BLACK);
    square[5][7].setPieceAndColor(BISHOP, BLACK);
    square[6][7].setPieceAndColor(KNIGHT, BLACK);
    square[7][7].setPieceAndColor(ROOK, BLACK);

    for (int i = 0; i < 8; i++) {
        square[i][1].setPieceAndColor(PAWN, WHITE);
        square[i][6].setPieceAndColor(PAWN, BLACK);
    }

    for (int y = 2; y < 6; y++) {
        for (int x = 0; x < 8; x++) {
            square[x][y].setPieceAndColor(EMPTY, NONE);
        }
    }

    for (int x = 0; x < 8; x++) {
        for (int y = 0; y < 8; y++) {
            square[x][y].setX(x);
            square[x][y].setY(y);
        }
    }
}

bool Board::moveKing(Square* src, Square* dest) {
    int dx = std::abs(dest->getX() - src->getX());
    int dy = std::abs(dest->getY() - src->getY());

    if ((dx <= 1 && dy <= 1) && (dx + dy > 0)) {
        dest->setSpace(src);
        src->setEmpty();
        return true;
    }
    return false;
}

bool Board::moveQueen(Square* src, Square* dest) {
    return moveRook(src, dest) || moveBishop(src, dest);
}

bool Board::moveBishop(Square* src, Square* dest) {
    int x1 = src->getX(), y1 = src->getY();
    int x2 = dest->getX(), y2 = dest->getY();

    if (std::abs(x1 - x2) != std::abs(y1 - y2)) return false;

    int xDir = (x2 - x1) / std::abs(x2 - x1);
    int yDir = (y2 - y1) / std::abs(y2 - y1);

    int step = std::abs(x1 - x2);
    for (int i = 1; i < step; i++) {
        if (square[x1 + i * xDir][y1 + i * yDir].getColor() != NONE) {
            return false;
        }
    }

    dest->setSpace(src);
    src->setEmpty();
    return true;
}

bool Board::moveKnight(Square* src, Square* dest) {
    int dx = std::abs(dest->getX() - src->getX());
    int dy = std::abs(dest->getY() - src->getY());

    if ((dx == 2 && dy == 1) || (dx == 1 && dy == 2)) {
        dest->setSpace(src);
        src->setEmpty();
        return true;
    }
    return false;
}

bool Board::moveRook(Square* src, Square* dest) {
    int x1 = src->getX(), y1 = src->getY();
    int x2 = dest->getX(), y2 = dest->getY();

    if (x1 != x2 && y1 != y2) return false;

    int xDir = (x2 == x1) ? 0 : (x2 - x1) / std::abs(x2 - x1);
    int yDir = (y2 == y1) ? 0 : (y2 - y1) / std::abs(y2 - y1);

    int step = std::max(std::abs(x2 - x1), std::abs(y2 - y1));
    for (int i = 1; i < step; i++) {
        if (square[x1 + i * xDir][y1 + i * yDir].getColor() != NONE) {
            return false;
        }
    }

    dest->setSpace(src);
    src->setEmpty();
    return true;
}

bool Board::movePawn(Square* src, Square* dest) {
    int x1 = src->getX(), y1 = src->getY();
    int x2 = dest->getX(), y2 = dest->getY();
    int dir = (src->getColor() == WHITE) ? 1 : -1;

    // Normal move forward
    if (x1 == x2 && y2 == y1 + dir && dest->getColor() == NONE) {
        dest->setSpace(src);
        src->setEmpty();
        return true;
    }
    // Double step from starting row
    if (x1 == x2 && y2 == y1 + 2 * dir && dest->getColor() == NONE) {
        int startRow = (src->getColor() == WHITE) ? 1 : 6;
        if (y1 == startRow && square[x1][y1 + dir].getColor() == NONE) {
            dest->setSpace(src);
            src->setEmpty();
            return true;
        }
    }
    // Diagonal Capture
    if (std::abs(x1 - x2) == 1 && y2 == y1 + dir && dest->getColor() != NONE && dest->getColor() != src->getColor()) {
        dest->setSpace(src);
        src->setEmpty();
        return true;
    }

    return false;
}

bool Board::makeMove(int x1, int y1, int x2, int y2) {
    if (x1 < 0 || x1 > 7 || y1 < 0 || y1 > 7 || x2 < 0 || x2 > 7 || y2 < 0 || y2 > 7) {
        std::cout << "Error: Coordinate out of bounds.\n";
        return false;
    }

    Square* src = getSquare(x1, y1);
    Square* dest = getSquare(x2, y2);

    if (src->getColor() == NONE || src->getColor() != turn) {
        std::cout << "Error: That square does not contain your piece.\n";
        return false;
    }

    if (dest->getColor() == turn) {
        std::cout << "Error: Cannot capture your own piece.\n";
        return false;
    }

    switch (src->getPiece()) {
        case KING:   return moveKing(src, dest);
        case QUEEN:  return moveQueen(src, dest);
        case BISHOP: return moveBishop(src, dest);
        case KNIGHT: return moveKnight(src, dest);
        case ROOK:   return moveRook(src, dest);
        case PAWN:   return movePawn(src, dest);
        default:     return false;
    }
}

bool Board::doMove() {
    std::string moveStr;
    bool valid = false;
    int x1 = 0, y1 = 0, x2 = 0, y2 = 0;

    while (!valid) {
        std::cout << (turn == WHITE ? "White" : "Black") << "'s turn. Enter move (e.g., e2e4): ";
        if (!(std::cin >> moveStr)) return false;

        if (moveStr.length() == 4) {
            x1 = moveStr[0] - 'a';
            y1 = moveStr[1] - '1';
            x2 = moveStr[2] - 'a';
            y2 = moveStr[3] - '1';
            
            valid = makeMove(x1, y1, x2, y2);
        } else {
            std::cout << "Invalid input format. Use 4 characters like 'e2e4'.\n";
        }
    }

    if (getSquare(x2, y2)->getPiece() == KING) {
        printBoard();
        std::cout << (turn == WHITE ? "WHITE WINS!" : "BLACK WINS!") << "\n";
        return false;
    }

    turn = (turn == WHITE) ? BLACK : WHITE;
    return true;
}

bool Board::playGame() {
    printBoard();
    return doMove();
}