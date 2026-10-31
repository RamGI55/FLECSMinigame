//
// Created by PC on 30-Oct-26.
//

#ifndef FLECSMINIGAMES_HELPER_H
#define FLECSMINIGAMES_HELPER_H
#include <random>

inline int GenerateRandomInt (int min, int max)
{
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<int> distrib(1, 100);
    return distrib(gen);
}


#endif //FLECSMINIGAMES_HELPER_H