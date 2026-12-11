#include "Chessboard.hpp"
#include "MoveGen.hpp"

int main() {
    Chessboard currentBoard;

    currentBoard.defaultStartingPosition();
    currentBoard.printChessboard();

    return 0;
}