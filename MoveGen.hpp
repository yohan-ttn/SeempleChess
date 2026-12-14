#pragma once

#include "Move.hpp"

#include <array>
#include <cstdint>

struct MoveList
{
    private:
    uint16_t movesCount = 0;
    std::array<Move, 256> list;

    public:
    void addMove(Move m) {
        list[movesCount] = m;
        movesCount++;
    }

    Move getMove(int index) const {
        return list[index];
    } 

    uint16_t getMovesCount() const {
        return movesCount;
    }

    Move* begin() {
        return list.data();        
    }

    Move* end() {
        return list.data() + movesCount;
    }
};


namespace MoveGen {

}