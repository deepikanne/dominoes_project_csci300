#include "CRandom.h"
#include <algorithm>

CRandom::CRandom() {}

std::vector<int> CRandom::generateRandomOrder(int size) {
    std::vector<int> order(size);
    for (int i = 0; i < size; i++)
        order[i] = i;

    std::random_device rd;
    std::mt19937 g(rd());
    std::shuffle(order.begin(), order.end(), g);

    return order;
}
