//
// Created by PC on 30-Oct-26.
//

#ifndef FLECSMINIGAMES_HELPER_H
#define FLECSMINIGAMES_HELPER_H
#include <random>

inline int GenerateRandomInt (int min, int max)
{
    std::mt19937 gen(std::random_device{}());
    std::uniform_int_distribution<int> distrib(min, max);
    return distrib(gen);
}


#endif //FLECSMINIGAMES_HELPER_H