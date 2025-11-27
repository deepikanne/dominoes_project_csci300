#ifndef CTABLE_H
#define CTABLE_H

#include <vector>
#include <utility>
#include <mutex>

class CTable {
public:
    std::vector<std::pair<int,int>> board;
    std::mutex mtx;

    int head = -1;   // left side value
    int tail = -1;   // right side value
    bool isEmpty = true;

    void addToBoard(std::pair<int,int> piece);
    void displayBoard();
};

#endif
