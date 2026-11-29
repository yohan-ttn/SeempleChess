#include <iostream>
#include "Bitboard.hpp"
#include "Chessboard.hpp"

int main() {
    Chessboard currentBoard;
    currentBoard.defaultStartingPosition();

    currentBoard.printChessboard();

    return 0;
}