#pragma once

#include <cstdint>

/*
D: Départ (start square) ; A: Arrivée (end square) ; m: moving piece type ; o: occupying piece type ; P: promoting piece type
S: move type
Castling move must use king starting square for starting square.  
DDDDDDAA|AAAAmmmm|ooooPPSS|S0000000
*/
using Move = uint32_t;

inline Move moveEncoder(int startSquare, int endSquare, int startPieceID, int endPieceID, int promotingTo, int type) {
    Move moveOut = startSquare << 26;
    moveOut |= endSquare << 20;
    moveOut |= startPieceID << 16;
    moveOut |= endPieceID << 12;
    moveOut |= promotingTo << 10;
    moveOut |= type << 7;
    return moveOut;
}

inline int startSq(Move m) {
    int sq = (m >> 26) & 63ULL; 
    return sq;
}

inline int endSq(Move m) {
    int sq = (m >> 20) & 63ULL;
    return sq;
}

inline int startPieceID(Move m) {
    int pieceID = (m >> 16) & 15ULL;
    return pieceID;
}

inline int endPieceID(Move m) {
    int pieceID = (m >> 12) & 15ULL;
    return pieceID;
}

inline int promotingTo(Move m) {
    // 0: Knight ; 1: Bishop ; 2: Rook ; 3: Queen 
    int promID = (m >> 10) & 3ULL;

    // in case the pawn was white, promote to a white piece
    if (startPieceID(m) == 0) {
        // 0 1 2 3 -> 2 4 6 8 (for the white pieces)
        promID = (promID + 1)*2;

    } else {
        // 0 1 2 3 -> 3 5 7 9 (for the black pieces)
        promID = (promID + 1)*2 + 1;
    }
    return promID;
}

enum class MoveType : uint8_t {
    REGULAR = 0,
    DOUBLE_PAWN_MOVE = 1,
    KINGSIDE_CASTLING = 2,
    QUEENSIDE_CASTLING = 3,
    EN_PASSANT = 4,
    PROMOTION = 5
};

inline MoveType moveType(Move m) {
    return static_cast<MoveType>((m >> 7) & 0x7);
}