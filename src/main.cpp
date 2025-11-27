#include <iostream>
#include <thread>
#include <chrono>
#include <random>
#include "CRandom.h"
#include "CDominoes.h"
#include "CPlayer.h"
#include "CTable.h"

bool gameOver = false;

void playerTurn(CPlayer* player, CDominoes* game, CTable* table, bool* passedLastTurn) {
    while (!gameOver) {
        std::this_thread::sleep_for(std::chrono::milliseconds(300));

        table->mtx.lock();
        int head = table->head;
        int tail = table->tail;
        table->mtx.unlock();

        // First move
        if (table->isEmpty) {
            std::cout << player->name << " places first piece.\n";
            table->addToBoard(player->hand.back());
            player->hand.pop_back();
            *passedLastTurn = false;
            continue;
        }

        // Can player match?
        if (player->hasMatch(head, tail)) {
            int index = player->findMatchIndex(head, tail);
            auto piece = player->hand[index];

            std::cout << player->name << " plays [" << piece.first << "|" << piece.second << "]\n";

            table->addToBoard(piece);
            player->hand.erase(player->hand.begin() + index);
            table->displayBoard();

            if (player->hand.empty()) {
                std::cout << player->name << " WINS!\n";
                gameOver = true;
            }

            *passedLastTurn = false;
        } 
        else {
            // Draw from available pile
            if (!game->pieces.empty()) {
                auto piece = game->pieces.back();
                game->pieces.pop_back();
                player->addPiece(piece);

                std::cout << player->name << " draws a piece.\n";
                *passedLastTurn = false;
            }
            else {
                std::cout << player->name << " must pass.\n";
                if (*passedLastTurn) {
                    std::cout << "Both players passed. Game ends.\n";
                    gameOver = true;
                }
                *passedLastTurn = true;
            }
        }
    }
}

int main() {
    CDominoes game;
    game.createPieces();

    CPlayer p1("Player 1");
    CPlayer p2("Player 2");

    CTable table;

    // Deal 10 pieces each
    for (int i = 0; i < 10; i++) {
        p1.addPiece(game.pieces.back());
        game.pieces.pop_back();
        p2.addPiece(game.pieces.back());
        game.pieces.pop_back();
    }

    bool p1Pass = false;
    bool p2Pass = false;

    std::thread t1(playerTurn, &p1, &game, &table, &p1Pass);
    std::thread t2(playerTurn, &p2, &game, &table, &p2Pass);

    t1.join();
    t2.join();

    return 0;
}
