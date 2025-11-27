#ifndef CPLAYER_H
#define CPLAYER_H

#include <vector>
#include <string>
#include <utility>
#include "CTable.h"

class CPlayer {
public:
    std::string name;
    std::vector<std::pair<int,int>> hand;

    CPlayer(std::string n);

    void addPiece(std::pair<int,int> p);
    bool hasMatch(int head, int tail);
    int findMatchIndex(int head, int tail);
};

#endif
