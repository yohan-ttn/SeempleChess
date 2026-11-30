#pragma once

#include "Bitboard.hpp"
#include "Move.hpp"

class Chessboard 
{
    Bitboard pieceType[12]; //white pawn, black pawn, ... P -> N -> B -> R -> K -> Q

    bool whiteToMove = true;
    
    public:

    // makes the ChessBoard into the typical position of a game of chess
    void defaultStartingPosition();

    // prints the current position of the ChessBoard
    void printChessboard();

    // toggles whiteToMove
    void toggleToMove();

    /*
   Make move :  
    */
    void makeMove(Move m) {

    }
};