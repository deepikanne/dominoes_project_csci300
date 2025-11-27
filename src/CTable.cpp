#include <iostream>
#include "CTable.h"

void CTable::addToBoard(std::pair<int,int> piece) {
    std::lock_guard<std::mutex> lock(mtx);

    if (isEmpty) {
        // First piece initializes head and tail
        board.push_back(piece);
        head = piece.first;
        tail = piece.second;
        isEmpty = false;
    } 
    else {
        // Try matching left (head)
        if (piece.second == head) {
            board.insert(board.begin(), piece);
            head = piece.first;
        }
        else if (piece.first == head) {
            board.insert(board.begin(), {piece.second, piece.first});
            head = piece.second;
        }
        // Try matching right (tail)
        else if (piece.first == tail) {
            board.push_back(piece);
            tail = piece.second;
        }
        else if (piece.second == tail) {
            board.push_back({piece.second, piece.first});
            tail = piece.first;
        }
    }
}

void CTable::displayBoard() {
    std::lock_guard<std::mutex> lock(mtx);

    std::cout << "\nDOMINO TABLE:\n";
    std::cout << "HEAD=" << head << "   TAIL=" << tail << "\n";

    for (auto &p : board) {
        std::cout << "[" << p.first << "|" << p.second << "] ";
    }
    std::cout << "\n";
}
