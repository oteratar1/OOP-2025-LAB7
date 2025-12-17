
#include "../include/npc.hpp"
#include "../include/battle_visitor.hpp"
#include <random>
#include <cmath>

NPC::NPC(const std::string& name, int x, int y) 
    : x(x), y(y), name(name) {}

std::string NPC::getName() const {
    return name;
}

int NPC::getX() const {
    return x;
}

int NPC::getY() const {
    return y;
}

bool NPC::isAlive() const {
    return alive;
}

void NPC::kill() {
    alive = false;
}

double NPC::distanceTo(const NPC& other) const {
    return sqrt(pow((x - other.x), 2) + pow((y - other.y), 2));
}

void NPC::move(int maxX, int maxY) {
    if (!alive) return;
    
    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_int_distribution<> dirDist(0, 3);
    
    int moveDist = getMoveDistance();
    if (moveDist == 0) return; // не двигается
    
    int newX = x, newY = y;
    
    int direction = dirDist(gen);
    switch (direction) {
        case 0: newY -= moveDist; break; // вверх
        case 1: newY += moveDist; break; // вниз
        case 2: newX -= moveDist; break; // влево
        case 3: newX += moveDist; break; // вправо
    }
    
    // Проверка границ
    if (newX < 0) newX = 0;
    if (newY < 0) newY = 0;
    if (newX >= maxX) newX = maxX - 1;
    if (newY >= maxY) newY = maxY - 1;
    
    x = newX;
    y = newY;
}

// Princess
Princess::Princess(const std::string& name, int x, int y) 
    : NPC(name, x, y) {}

std::string Princess::getType() const {
    return "Princess";
}

int Princess::getMoveDistance() const { 
    return 1; // из таблицы
}

int Princess::getAttackDistance() const { 
    return 1; // из таблицы
}

BattleResult Princess::accept(BattleVisitor& visitor, NPC& other) {
    return visitor.visit(*this, other);
}

// Dragon
Dragon::Dragon(const std::string& name, int x, int y) 
    : NPC(name, x, y) {}

std::string Dragon::getType() const {
    return "Dragon";
}

int Dragon::getMoveDistance() const { 
    return 50; // из таблицы
}

int Dragon::getAttackDistance() const { 
    return 30; // из таблицы
}

BattleResult Dragon::accept(BattleVisitor& visitor, NPC& other) {
    return visitor.visit(*this, other);
}

// WanderingKnight
WanderingKnight::WanderingKnight(const std::string& name, int x, int y) 
    : NPC(name, x, y) {}

std::string WanderingKnight::getType() const {
    return "WanderingKnight";
}

int WanderingKnight::getMoveDistance() const { 
    return 30; // из таблицы
}

int WanderingKnight::getAttackDistance() const { 
    return 10; // из таблицы
}

BattleResult WanderingKnight::accept(BattleVisitor& visitor, NPC& other) {
    return visitor.visit(*this, other);
}