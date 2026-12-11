#include "Chessboard.hpp"
#include "Attacks.hpp"

#include <iostream>
#include <algorithm>
#include <iterator>
#include <bit>
#include <sstream>
#include <string>
#include <cctype> 

void Chessboard::emptyBoard() {
    // Initializes an empty board
    std::fill(std::begin(bbPiece), std::end(bbPiece), 0ULL); 
    whitePieces = 0ULL;
    blackPieces = 0ULL;
    allPieces = 0ULL; 
    std::fill(std::begin(mailbox), std::end(mailbox), 12);

    stateStack.clear();
}

// makes the ChessBoard into the typical position of a game of chess
void Chessboard::defaultStartingPosition() {
    emptyBoard();

    whiteToMove = true;
    possibleEnPassant = 0b1000;
    castlingRights = 0b1111;
    halfmoves = 0;
    moveNumber = 1;

    const uint8_t firstRow[8] {
        6, 2, 4, 8, 10, 4, 2, 6
    };

    for (int c = 0; c <= 7; c++) {
        putPiece(0, c + 8);
        putPiece(1, c + 8*6);

        putPiece(firstRow[c], c);
        putPiece(firstRow[c] + 1, c + 8*7);
    }
}

Bitboard Chessboard::getBitboard(int n) const {
    return bbPiece[n];
}

Bitboard Chessboard::getWhitePieces() const {
    return whitePieces;
}

Bitboard Chessboard::getBlackPieces() const {
    return blackPieces;
}

Bitboard Chessboard::getAllPieces() const {
    return allPieces;
}

const char pieceSymbols[13] = {
    'P', 'p', // 0, 1: Pawns
    'N', 'n', // 2, 3: Knights
    'B', 'b', // 4, 5: Bishops
    'R', 'r', // 6, 7: Rooks
    'Q', 'q', // 8, 9: Queens
    'K', 'k', // 10, 11: Kings
    '.'       // 12 : Empty square
};

// prints the current position of the ChessBoard
void Chessboard::printChessboard() {
    for (int rank = 7; rank >= 0; --rank) {
        std::cout << (rank + 1) << "  ";
        for (int c = 0; c <= 7; ++c) {
            int sq = rank * 8 + c;
            char symbol = pieceSymbols[mailbox[sq]];
            std::cout << symbol << " ";
        }
        std::cout << "\n";
    }
    std::cout << "\n   a b c d e f g h\n\n";
}

void Chessboard::toggleToMove() {
    whiteToMove = !whiteToMove;
}

// must be used on an empty square
void Chessboard::putPiece(int pieceID, int square) {
    set(bbPiece[pieceID], square);
    if (pieceID%2 == 0) {
        set(whitePieces, square);
    } else {
        set(blackPieces, square);
    }
    set(allPieces, square);
    mailbox[square] = pieceID;
}


void Chessboard::removePiece(int square) {
    int pieceID = mailbox[square];
    clear(bbPiece[pieceID], square);
    if (pieceID%2 == 0) {
        clear(whitePieces, square);
    } else {
        clear(blackPieces, square);
    }
    clear(allPieces, square);
    mailbox[square] = 12;
}

// must be used on an empty endSquare
void Chessboard::movePiece(int startSq, int endSq) {
    int pieceID = mailbox[startSq];
    putPiece(pieceID, endSq);
    removePiece(startSq);
}

// using castling rights KQkq, 1 meaning allowed
void Chessboard::updateCastlingRights(int square) {
    switch (square) {
        case 0:
            castlingRights &= 0b1011;
            break;

        case 4:
            castlingRights &= 0b0011;
            break;

        case 7:
            castlingRights &= 0b0111;
            break;

        case 56:
            castlingRights &= 0b1110;
            break;

        case 60:
            castlingRights &= 0b1100;
            break;

        case 63:
            castlingRights &= 0b1101;
            break;
    }
}

bool Chessboard::makeMove(Move m) {
    // Push state info
    stateStack.push_back({m, castlingRights, possibleEnPassant, moveNumber, halfmoves});

    // Extract move features
    int startSquare = startSq(m);
    int endSquare = endSq(m);
    MoveType type = moveType(m);

    possibleEnPassant = 0b1000;
 
    // Move-type specific logic
    switch (type) {
        case MoveType::REGULAR:
            removePiece(endSquare);
            movePiece(startSquare, endSquare);
            break;

        // cant be a capture
        case MoveType::DOUBLE_PAWN_MOVE:
            movePiece(startSquare, endSquare);
            possibleEnPassant = endSquare % 8;
            break;

        case MoveType::KINGSIDE_CASTLING:
            if (whiteToMove) {
                movePiece(4, 6);
                movePiece(7, 5);
            } else {
                movePiece(4 + 8*7, 6 + 8*7);
                movePiece(7 + 8*7, 5 + 8*7);
            }
            break;

        case MoveType::QUEENSIDE_CASTLING:
            if (whiteToMove) {
                movePiece(4, 2);
                movePiece(0, 3);
            } else {
                movePiece(4 + 8*7, 2 + 8*7);
                movePiece(0 + 8*7, 3 + 8*7);
            }
            break;

        // en passant is always a capture
        case MoveType::EN_PASSANT:
            if (whiteToMove) {
                removePiece(endSquare - 8);
            } else {
                removePiece(endSquare + 8);
            }
            movePiece(startSquare, endSquare);
            break;

        case MoveType::PROMOTION:
            removePiece(endSquare);
            removePiece(startSquare);
            putPiece(promotingTo(m), endSquare);
            break;
    }

    // Castling rights update
    updateCastlingRights(startSquare);
    updateCastlingRights(endSquare);

    // End of move
    // Increment moveNumber when white and black played
    if (whiteToMove == false) {
        moveNumber++;
    }

    // Legality check still with whiteToMove
    if (inCheck()) {
        toggleToMove();
        unmakeMove();
        return false;
    }


    toggleToMove();

    if (endPieceID(m) == 12 and (startPieceID(m) != 0) and (startPieceID(m) !=1)) {
        halfmoves++;
    } else {
        halfmoves = 0;
    }

    return true;
}


void Chessboard::unmakeMove() {
    // Extract move features
    StateInfo si = stateStack.back();
    
    int startSquare = startSq(si.m);
    int endSquare = endSq(si.m);
    MoveType type = moveType(si.m);
    
    // Restore previous position
    switch (type) {
        case MoveType::REGULAR:
            movePiece(endSquare, startSquare);
            if (endPieceID(si.m) != 12) {
                putPiece(endPieceID(si.m), endSquare);
            }
            break;

        // cant be a capture
        case MoveType::DOUBLE_PAWN_MOVE:
            movePiece(endSquare, startSquare);
            break;

        case MoveType::KINGSIDE_CASTLING:
            if (startPieceID(si.m) == 10) {
                movePiece(6, 4);
                movePiece(5, 7);
            } else {
                movePiece(6 + 8*7, 4 + 8*7);
                movePiece(5 + 8*7, 7 + 8*7);
            }
            break;

        case MoveType::QUEENSIDE_CASTLING:
            if (startPieceID(si.m) == 10) {
                movePiece(2, 4);
                movePiece(3, 0);
            } else {
                movePiece(2 + 8*7, 4 + 8*7);
                movePiece(3 + 8*7, 0 + 8*7);
            }
            break;

        // en passant is always a capture
        case MoveType::EN_PASSANT:
            movePiece(endSquare, startSquare);
            if (startPieceID(si.m) == 0) {
                putPiece(endPieceID(si.m), endSquare - 8);
            } else {
                putPiece(endPieceID(si.m), endSquare + 8);
            }
            break;

        case MoveType::PROMOTION:
            removePiece(endSquare);
            if (endPieceID(si.m) != 12) {
                putPiece(endPieceID(si.m), endSquare);
            }
            putPiece(startPieceID(si.m), startSquare);
            break;
    }

    // Return to correct move order and state info
    castlingRights = si.castlingRights;
    possibleEnPassant = si.possibleEnPassant;
    moveNumber = si.moveNumber;
    halfmoves = si.halfmoves;
    toggleToMove();

    stateStack.pop_back();
}


bool Chessboard::isSquareAttacked(int sq) {
    if (whiteToMove) {
        if ((Attacks::pawnAttacks[0][sq] & bbPiece[1]) != 0) {
            return true;
        }
        if ((Attacks::knightAttacks[sq] & bbPiece[3]) != 0) {
            return true;
        }
        if ((Attacks::getBishopsAttacks(allPieces, sq) & bbPiece[5]) != 0) {
            return true;
        }
        if ((Attacks::getRookAttacks(allPieces, sq) & bbPiece[7]) != 0) {
            return true;
        }
        if ((Attacks::getQueenAttacks(allPieces, sq) & bbPiece[9]) != 0) {
            return true;
        }
        if ((Attacks::kingAttacks[sq] & bbPiece[11]) != 0) {
            return true;
        } else {
            return false;
        }
    } else {
        if ((Attacks::pawnAttacks[1][sq] & bbPiece[0]) != 0) {
            return true;
        }
        if ((Attacks::knightAttacks[sq] & bbPiece[2]) != 0) {
            return true;
        }
        if ((Attacks::getBishopsAttacks(allPieces, sq) & bbPiece[4]) != 0) {
            return true;
        }
        if ((Attacks::getRookAttacks(allPieces, sq) & bbPiece[6]) != 0) {
            return true;
        }
        if ((Attacks::getQueenAttacks(allPieces, sq) & bbPiece[8]) != 0) {
            return true;
        }
        if ((Attacks::kingAttacks[sq] & bbPiece[10]) != 0) {
            return true;
        } else {
            return false;
        }
    }
}


bool Chessboard::inCheck() {
    int sq;
    if (whiteToMove) {
        sq = std::countr_zero(bbPiece[10]);
    } else {
        sq = 63 - std::countl_zero(bbPiece[11]);
    }
    return isSquareAttacked(sq);
}

void Chessboard::fromFEN(const std::string& FEN) {
    // Extracting FEN features
    std::istringstream stream(FEN);

    std::string board, trait, castRights, enPassant, halfm, fullm;

    stream >> board >> trait >> castRights >> enPassant >> halfm >> fullm;

    emptyBoard();

    // Setting board position
    int rank = 7;
    int file = 0;
    for (int i = 0; i < board.size(); i++) {
        if (board[i] == '/') {
            rank--;
            file = 0;
        } else if (std::isdigit(board[i])) {
            file += board[i] - '0';
        } else {
            auto it = std::find(std::begin(pieceSymbols), std::end(pieceSymbols), board[i]);

            if (it != std::end(pieceSymbols)) {
                int index = static_cast<int>(it - std::begin(pieceSymbols));
                putPiece(index, file + 8*rank);
                file++;
            }            
        }   
    }

    // Status variables
    whiteToMove = (trait == "w");

    castlingRights = 0;
    
    if (castRights != "-") {
        for (int i = 0; i < castRights.size(); i++) {
            switch (castRights[i]) {
                case 'K':
                    castlingRights |= 0b1000;
                    break;
                case 'Q':
                    castlingRights |= 0b0100;
                    break;
                case 'k':
                    castlingRights |= 0b0010;
                    break;
                case 'q':
                    castlingRights |= 0b0001;
                    break;
            }
        } 
    }

    // (first letter - a) gives the column since ASCII encoding of these letters keeps the right order
    if (enPassant[0] != '-') {
        possibleEnPassant = enPassant[0] - 'a';
    } else {
        possibleEnPassant = 0b1000;
    }

    halfmoves = std::stoi(halfm);
    moveNumber = std::stoi(fullm);
}

std::string Chessboard::toFEN() {
    // Board
    std::string board;
    int rank = 7;
    while (rank >= 0) {
        int file = 0;
        int emptyCount = 0;
        while (file < 8) {
            if (mailbox[8*rank+file] < 12) {
                if (emptyCount != 0) {
                    board += std::to_string(emptyCount);
                    emptyCount = 0;
                }
                board += pieceSymbols[mailbox[8*rank+file]];
            } else {
                emptyCount++;
            }
            file++;
        }
        if (emptyCount != 0) {
            board += std::to_string(emptyCount);
        }
        board += "/";
        rank--;
    }
    board.pop_back();

    // Other features
    std::string trait;
    if (whiteToMove) {
        trait = "w";
    } else {
        trait = "b";
    }

    // to review
    std::string castRights = "";
    if (((castlingRights >> 3) & 1) == 1) {
        castRights += "K";
    } 
    if (((castlingRights >> 2) & 1) == 1) {
        castRights += "Q";
    } 
    if (((castlingRights >> 1) & 1) == 1) {
        castRights += "k";
    } 
    if ((castlingRights & 1) == 1) {
        castRights += "q";
    }
    if (castlingRights == 0) {
        castRights = "-";
    }

    // to review
    std::string enPassant;
    switch (possibleEnPassant) {
        case 0:
            enPassant = "a";
            break;
        case 1:
            enPassant = "b";
            break;
        case 2:
            enPassant = "c";
            break;
        case 3:
            enPassant = "d";
            break;
        case 4:
            enPassant = "e";
            break;
        case 5:
            enPassant = "f";
            break;
        case 6:
            enPassant = "g";
            break;
        case 7:
            enPassant = "h";
            break;
        case 8:
            enPassant = "-";
            break;
    }
    if (possibleEnPassant != 8) {
        if (whiteToMove) {
            enPassant += "6";  
        } else {
            enPassant += "3";
        }
    }

    std::string halfm = std::to_string(halfmoves);

    std::string fullm = std::to_string(moveNumber);

    return board + " " + trait + " " + castRights + " " + enPassant + " " + halfm + " " + fullm;
}