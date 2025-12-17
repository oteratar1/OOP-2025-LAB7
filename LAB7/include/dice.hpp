
#pragma once
#include <random>

class Dice {
private:
    static std::random_device rd;
    static std::mt19937 gen;
    static std::uniform_int_distribution<int> dist;
    
public:
    static int roll(); // 1-6
};