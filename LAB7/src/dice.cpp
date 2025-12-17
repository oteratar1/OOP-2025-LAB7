
#include "../include/dice.hpp"

std::random_device Dice::rd;
std::mt19937 Dice::gen(Dice::rd());
std::uniform_int_distribution<int> Dice::dist(1, 6);

int Dice::roll() {
    return dist(gen);
}