#pragma once

#include <cstdint>

/*
A Move is a uint32_t. We use the first 6 bits (2^6 = 64 and we only have to deal with 64 squares) to hold info for the 
departing square, the 6 following for the arriving square.
Move also holds the value of the moving piece type (12 possible so 4 more bits) and 4bits arriving piece type (13 including empty).
2 bits hold the choice for a promotion 4 possible choices (N B R Q), knowing mmmm.
Finally, 3 special bits can allow to keep track of : 
0 regular, 1 capture, 2 kingside_castling, 3 queenside_castling, 4 en-passant, 5 double jump from a pawn. 6 promotion.
DDDDDDAA|AAAAmmmm|ooooPPSS|S0000000
*/
using Move = uint32_t;