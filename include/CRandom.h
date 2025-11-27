#ifndef CRANDOM_H
#define CRANDOM_H

#include <vector>
#include <random>

class CRandom {
public:
    CRandom();
    std::vector<int> generateRandomOrder(int size);
};

#endif
