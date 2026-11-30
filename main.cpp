#include <iostream>
#include "Chessboard.hpp"

int main() {
    Chessboard currentBoard;
    currentBoard.defaultStartingPosition();

    currentBoard.printChessboard();

    Move e2e4 = 0b00110001110000001100001010000000;

    std::cout << "Start sq:   " << startSq(e2e4) << "\n";
    std::cout << "End sq:     " << endSq(e2e4) << "\n";
    std::cout << "Moving ID:  " << startPieceID(e2e4) << "\n";
    std::cout << "Capture ID: " << endPieceID(e2e4) << "\n";
    std::cout << "Move type:  " << moveType(e2e4) << "\n";

    return 0;
}