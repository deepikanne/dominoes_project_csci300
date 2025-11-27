#include "CDominoes.h"

CDominoes::CDominoes() {}

// Create the full set of 28 domino pieces: (0,0) ... (6,6)
void CDominoes::createPieces() {
    pieces.clear();
    for (int i = 0; i < 7; i++) {
        for (int j = i; j < 7; j++) {
            pieces.push_back({i, j});
        }
    }
}
