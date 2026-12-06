#include "Chessboard.hpp"
#include <iostream>

int main() {
    Chessboard currentBoard;

    currentBoard.defaultStartingPosition();
    currentBoard.printChessboard();

    Move e2e4 = 0b00110001110000001100000010000000;

    currentBoard.makeMove(e2e4);

    currentBoard.printChessboard();

    return 0;
}