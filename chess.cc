#include "Chess.h"
#include <cctype>
#ifdef _WIN32
#include <windows.h>
#endif

// --- Piece Implementations ---

bool Pawn::isValidMove(Position src, Position dest, const Board& board) const {
    int dir = (color == Color::WHITE) ? 1 : -1;
    int startRow = (color == Color::WHITE) ? 1 : 6;

    // Standard push
    if (src.col == dest.col && dest.row == src.row + dir && !board.getPiece(dest)) {
        return true;
    }
    // Double step
    if (src.col == dest.col && src.row == startRow && dest.row == src.row + 2 * dir) {
        Position intermediate{src.row + dir, src.col};
        if (!board.getPiece(intermediate) && !board.getPiece(dest)) return true;
    }
    // Diagonal Capture
    if (std::abs(dest.col - src.col) == 1 && dest.row == src.row + dir) {
        Piece* target = board.getPiece(dest);
        if (target && target->getColor() != color) return true;
    }
    return false;
}

bool Knight::isValidMove(Position src, Position dest, const Board& board) const {
    int dRow = std::abs(dest.row - src.row);
    int dCol = std::abs(dest.col - src.col);
    return (dRow == 2 && dCol == 1) || (dRow == 1 && dCol == 2);
}

bool Bishop::isValidMove(Position src, Position dest, const Board& board) const {
    if (std::abs(dest.row - src.row) != std::abs(dest.col - src.col)) return false;

    int rDir = (dest.row > src.row) ? 1 : -1;
    int cDir = (dest.col > src.col) ? 1 : -1;

    int r = src.row + rDir;
    int c = src.col + cDir;
    while (r != dest.row) {
        if (board.getPiece({r, c})) return false;
        r += rDir;
        c += cDir;
    }
    return true;
}

bool Rook::isValidMove(Position src, Position dest, const Board& board) const {
    if (src.row != dest.row && src.col != dest.col) return false;

    int rDir = (dest.row == src.row) ? 0 : (dest.row > src.row ? 1 : -1);
    int cDir = (dest.col == src.col) ? 0 : (dest.col > src.col ? 1 : -1);

    int r = src.row + rDir;
    int c = src.col + cDir;
    while (r != dest.row || c != dest.col) {
        if (board.getPiece({r, c})) return false;
        r += rDir;
        c += cDir;
    }
    return true;
}

bool Queen::isValidMove(Position src, Position dest, const Board& board) const {
    Bishop b(color);
    Rook r(color);
    return b.isValidMove(src, dest, board) || r.isValidMove(src, dest, board);
}

bool King::isValidMove(Position src, Position dest, const Board& board) const {
    int dRow = std::abs(dest.row - src.row);
    int dCol = std::abs(dest.col - src.col);
    return (dRow <= 1 && dCol <= 1) && (dRow + dCol > 0);
}

// --- Board Implementations ---

Board::Board() {
    reset();
}

Piece* Board::getPiece(Position pos) const {
    if (!pos.isValid()) return nullptr;
    return grid[pos.row][pos.col].get();
}

void Board::setPiece(Position pos, std::unique_ptr<Piece> piece) {
    if (pos.isValid()) {
        grid[pos.row][pos.col] = std::move(piece);
    }
}

void Board::reset() {
    for (int r = 0; r < 8; ++r) {
        for (int c = 0; c < 8; ++c) {
            grid[r][c].reset();
        }
    }

    // Modern polymorphic assignment
    grid[0][0] = std::make_unique<Rook>(Color::WHITE);
    grid[0][1] = std::make_unique<Knight>(Color::WHITE);
    grid[0][2] = std::make_unique<Bishop>(Color::WHITE);
    grid[0][3] = std::make_unique<Queen>(Color::WHITE);
    grid[0][4] = std::make_unique<King>(Color::WHITE);
    grid[0][5] = std::make_unique<Bishop>(Color::WHITE);
    grid[0][6] = std::make_unique<Knight>(Color::WHITE);
    grid[0][7] = std::make_unique<Rook>(Color::WHITE);

    grid[7][0] = std::make_unique<Rook>(Color::BLACK);
    grid[7][1] = std::make_unique<Knight>(Color::BLACK);
    grid[7][2] = std::make_unique<Bishop>(Color::BLACK);
    grid[7][3] = std::make_unique<Queen>(Color::BLACK);
    grid[7][4] = std::make_unique<King>(Color::BLACK);
    grid[7][5] = std::make_unique<Bishop>(Color::BLACK);
    grid[7][6] = std::make_unique<Knight>(Color::BLACK);
    grid[7][7] = std::make_unique<Rook>(Color::BLACK);

    for (int c = 0; c < 8; ++c) {
        grid[1][c] = std::make_unique<Pawn>(Color::WHITE);
        grid[6][c] = std::make_unique<Pawn>(Color::BLACK);
    }

    // Reset special move state
    enPassantTarget.reset();
    enPassantCapturedPawnPos.reset();
    whiteKingMoved = blackKingMoved = false;
    whiteRookAMoved = whiteRookHMoved = false;
    blackRookAMoved = blackRookHMoved = false;
}

Position Board::findKing(Color color) const {
    for (int r = 0; r < 8; ++r) {
        for (int c = 0; c < 8; ++c) {
            Piece* p = grid[r][c].get();
            if (p && p->getColor() == color && dynamic_cast<King*>(p)) {
                return Position{r, c};
            }
        }
    }
    return Position{-1, -1};
}

bool Board::isSquareUnderAttack(Position pos, Color attackerColor) const {
    for (int r = 0; r < 8; ++r) {
        for (int c = 0; c < 8; ++c) {
            Piece* p = grid[r][c].get();
            if (p && p->getColor() == attackerColor) {
                if (p->isValidMove({r, c}, pos, *this)) return true;
            }
        }
    }
    return false;
}

bool Board::isInCheck(Color color) const {
    Position kingPos = findKing(color);
    if (!kingPos.isValid()) return false;
    Color attackerColor = (color == Color::WHITE) ? Color::BLACK : Color::WHITE;
    return isSquareUnderAttack(kingPos, attackerColor);
}

bool Board::movePiece(Position src, Position dest) {
    Piece* sourcePiece = getPiece(src);
    if (!sourcePiece) return false;

    Color movingColor = sourcePiece->getColor();
    Piece* targetPiece = getPiece(dest);
    if (targetPiece && targetPiece->getColor() == movingColor) return false;

    bool isPawn = dynamic_cast<Pawn*>(sourcePiece) != nullptr;
    bool isKing = dynamic_cast<King*>(sourcePiece) != nullptr;
    bool isRook = dynamic_cast<Rook*>(sourcePiece) != nullptr;

    // Handle special pawn diagonal empty capture (en-passant) and castling later
    if (!(isKing && std::abs(dest.col - src.col) == 2)) {
        if (isPawn) {
            // Allow en-passant target landing even if dest is empty
            if (src.col != dest.col && !getPiece(dest)) {
                if (!(enPassantTarget && dest == *enPassantTarget)) return false;
            } else {
                if (!sourcePiece->isValidMove(src, dest, *this)) return false;
            }
        } else {
            if (!sourcePiece->isValidMove(src, dest, *this)) return false;
        }
    }

    // Save state for rollback
    std::unique_ptr<Piece> moving = std::move(grid[src.row][src.col]);
    std::unique_ptr<Piece> captured;
    std::optional<Position> enPassantCapturedPosLocal;
    bool performedEnPassant = false;
    bool performedCastling = false;
    Position castlingRookSrc{0,0}, castlingRookDest{0,0};

    // En-passant capture
    if (isPawn && enPassantTarget && dest == *enPassantTarget && !getPiece(dest)) {
        performedEnPassant = true;
        if (enPassantCapturedPawnPos) {
            enPassantCapturedPosLocal = *enPassantCapturedPawnPos;
            captured = std::move(grid[enPassantCapturedPosLocal->row][enPassantCapturedPosLocal->col]);
            grid[enPassantCapturedPosLocal->row][enPassantCapturedPosLocal->col].reset();
        }
        grid[dest.row][dest.col] = std::move(moving);
    }
    // Castling
    else if (isKing && std::abs(dest.col - src.col) == 2) {
        int dir = (dest.col - src.col) > 0 ? 1 : -1;
        // Determine rook positions
        if (movingColor == Color::WHITE) {
            if (whiteKingMoved) return false;
            if (dir == 1) { // king side
                if (whiteRookHMoved) return false;
                castlingRookSrc = Position{0,7};
                castlingRookDest = Position{0,5};
            } else {
                if (whiteRookAMoved) return false;
                castlingRookSrc = Position{0,0};
                castlingRookDest = Position{0,3};
            }
        } else {
            if (blackKingMoved) return false;
            if (dir == 1) {
                if (blackRookHMoved) return false;
                castlingRookSrc = Position{7,7};
                castlingRookDest = Position{7,5};
            } else {
                if (blackRookAMoved) return false;
                castlingRookSrc = Position{7,0};
                castlingRookDest = Position{7,3};
            }
        }
        // Path must be clear (excluding king src and rook src)
        int c = src.col + dir;
        while (c != castlingRookSrc.col) {
            if (grid[src.row][c]) return false;
            c += dir;
        }
        // King cannot be in check or pass through attacked squares
        if (isInCheck(movingColor)) return false;
        Position pass1{src.row, src.col + dir};
        Position pass2{src.row, src.col + 2*dir};
        Color attacker = (movingColor == Color::WHITE) ? Color::BLACK : Color::WHITE;
        if (isSquareUnderAttack(pass1, attacker)) return false;
        if (isSquareUnderAttack(pass2, attacker)) return false;

        // perform castling: move king and rook
        captured = std::move(grid[dest.row][dest.col]);
        grid[dest.row][dest.col] = std::move(moving);
        std::unique_ptr<Piece> rook = std::move(grid[castlingRookSrc.row][castlingRookSrc.col]);
        grid[castlingRookDest.row][castlingRookDest.col] = std::move(rook);
        performedCastling = true;
    }
    // Normal move / capture
    else {
        captured = std::move(grid[dest.row][dest.col]);
        grid[dest.row][dest.col] = std::move(moving);
    }

    // Check if move leaves own king in check
    if (isInCheck(movingColor)) {
        // rollback
        // restore moved piece
        if (grid[dest.row][dest.col]) {
            grid[src.row][src.col] = std::move(grid[dest.row][dest.col]);
        } else {
            grid[src.row][src.col] = std::move(moving);
        }
        // restore captured piece
        if (performedEnPassant && enPassantCapturedPosLocal) {
            grid[enPassantCapturedPosLocal->row][enPassantCapturedPosLocal->col] = std::move(captured);
            grid[dest.row][dest.col].reset();
        } else if (performedCastling) {
            // move rook back
            grid[castlingRookSrc.row][castlingRookSrc.col] = std::move(grid[castlingRookDest.row][castlingRookDest.col]);
            grid[dest.row][dest.col] = std::move(captured);
        } else {
            grid[dest.row][dest.col] = std::move(captured);
        }
        return false;
    }

    // Move committed: handle en-passant state, promotion, and moved flags
    if (isPawn) {
        int dir = (movingColor == Color::WHITE) ? 1 : -1;
        if (std::abs(dest.row - src.row) == 2) {
            enPassantTarget = Position{ (src.row + dest.row) / 2, dest.col };
            enPassantCapturedPawnPos = Position{ dest.row, dest.col };
        } else {
            enPassantTarget.reset();
            enPassantCapturedPawnPos.reset();
        }
        // Promotion
        if ((movingColor == Color::WHITE && dest.row == 7) || (movingColor == Color::BLACK && dest.row == 0)) {
            grid[dest.row][dest.col] = std::make_unique<Queen>(movingColor);
        }
    } else {
        enPassantTarget.reset();
        enPassantCapturedPawnPos.reset();
    }

    // Update castling/rook/king moved flags
    if (isKing) {
        if (movingColor == Color::WHITE) whiteKingMoved = true; else blackKingMoved = true;
    }
    if (isRook) {
        if (movingColor == Color::WHITE) {
            if (src.row == 0 && src.col == 0) whiteRookAMoved = true;
            if (src.row == 0 && src.col == 7) whiteRookHMoved = true;
        } else {
            if (src.row == 7 && src.col == 0) blackRookAMoved = true;
            if (src.row == 7 && src.col == 7) blackRookHMoved = true;
        }
    }

    return true;
}

void Board::display() const {
    // Detect Unicode support (Windows requires code page 65001)
    auto supportsUnicode = []() {
#ifdef _WIN32
        unsigned int cp = GetConsoleOutputCP();
        return cp == 65001;
#else
        return true;
#endif
    }();

    std::cout << "\n    a  b  c  d  e  f  g  h\n";
    std::cout << "  +------------------------+\n";
    for (int r = 7; r >= 0; --r) {
        std::cout << r + 1 << " |";
        for (int c = 0; c < 8; ++c) {
            Piece* p = grid[r][c].get();
            if (p) {
                if (supportsUnicode) {
                    std::cout << " " << p->getSymbol() << " ";
                } else {
                    // ASCII fallback
                    char ch = '?';
                    if (dynamic_cast<const King*>(p)) ch = (p->getColor() == Color::WHITE ? 'K' : 'k');
                    else if (dynamic_cast<const Queen*>(p)) ch = (p->getColor() == Color::WHITE ? 'Q' : 'q');
                    else if (dynamic_cast<const Bishop*>(p)) ch = (p->getColor() == Color::WHITE ? 'B' : 'b');
                    else if (dynamic_cast<const Knight*>(p)) ch = (p->getColor() == Color::WHITE ? 'N' : 'n');
                    else if (dynamic_cast<const Rook*>(p)) ch = (p->getColor() == Color::WHITE ? 'R' : 'r');
                    else if (dynamic_cast<const Pawn*>(p)) ch = (p->getColor() == Color::WHITE ? 'P' : 'p');
                    std::cout << " " << ch << " ";
                }
            } else {
                std::cout << " . ";
            }
        }
        std::cout << "| " << r + 1 << "\n";
    }
    std::cout << "  +------------------------+\n";
    std::cout << "    a  b  c  d  e  f  g  h\n\n";
}

// --- Controller Implementation ---

GameController::GameController() : turn(Color::WHITE) {}

std::optional<Position> GameController::parseNotation(const std::string& str) const {
    if (str.length() != 2) return std::nullopt;
    char file = std::tolower(static_cast<unsigned char>(str[0]));
    int col = file - 'a';
    int row = str[1] - '1';
    Position pos{row, col};
    if (pos.isValid()) return pos;
    return std::nullopt;
}

void GameController::start() {
    std::string moveInput;
    while (true) {
        board.display();

        if (board.isInCheck(turn)) {
            std::cout << "-> CHECK!\n";
        }

        std::cout << (turn == Color::WHITE ? "White" : "Black") << "'s move (e.g., e2e4 or 'quit'): ";
        if (!(std::cin >> moveInput) || moveInput == "quit") break;

        if (moveInput.length() != 4) {
            std::cout << "Invalid notation. Format must be 'e2e4'.\n";
            continue;
        }

        auto srcOpt = parseNotation(moveInput.substr(0, 2));
        auto destOpt = parseNotation(moveInput.substr(2, 2));

        if (!srcOpt || !destOpt) {
            std::cout << "Coordinates out of bounds.\n";
            continue;
        }

        Position src = *srcOpt;
        Position dest = *destOpt;

        Piece* p = board.getPiece(src);
        if (!p || p->getColor() != turn) {
            std::cout << "Selection is empty or not your piece.\n";
            continue;
        }

        if (board.movePiece(src, dest)) {
            turn = (turn == Color::WHITE) ? Color::BLACK : Color::WHITE;
        } else {
            std::cout << "Illegal move. Try again.\n";
        }
    }
}