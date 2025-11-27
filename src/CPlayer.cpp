#include "CPlayer.h"

CPlayer::CPlayer(std::string n) {
    name = n;
}

void CPlayer::addPiece(std::pair<int,int> p) {
    hand.push_back(p);
}

bool CPlayer::hasMatch(int head, int tail) {
    for (auto &p : hand) {
        if (p.first == head || p.second == head ||
            p.first == tail || p.second == tail)
            return true;
    }
    return false;
}

int CPlayer::findMatchIndex(int head, int tail) {
    for (int i = 0; i < hand.size(); i++) {
        auto &p = hand[i];
        if (p.first == head || p.second == head ||
            p.first == tail || p.second == tail)
            return i;
    }
    return -1; // no match
}
