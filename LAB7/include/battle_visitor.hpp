#pragma once
#include <string>
#include "observer.hpp"
#include "dice.hpp" 

class Princess;
class Dragon;
class WanderingKnight;
class NPC;  // т.к. target может быть любым NPC

// Структура для хранения результата боя
struct BattleResult {
    bool attackerWins;
    bool targetWins;
    bool bothDie;
    std::string logMessage;


BattleResult() 
    : attackerWins(false), 
      targetWins(false), 
      bothDie(false), 
      logMessage("") 
{}

BattleResult(bool aw, bool tw, bool bd, const std::string& msg) 
    : attackerWins(aw), 
      targetWins(tw), 
      bothDie(bd), 
      logMessage(msg) 
{}
};

class BattleVisitor {
public:
    virtual ~BattleVisitor() = default;

    virtual BattleResult visit(Princess& attacker, NPC& target) = 0;
    virtual BattleResult visit(Dragon& attacker, NPC& target) = 0;
    virtual BattleResult visit(WanderingKnight& attacker, NPC& target) = 0;
};



class ConcreteBattleVisitor : public BattleVisitor {
private:
    double battleRange;  // дальность боя
    Observable& observable;//для уведомлений
public:
    ConcreteBattleVisitor(Observable& obs, double range = 100.0) 
        : battleRange(range), observable(obs) {}  // дальность по умолчанию
    
    BattleResult visit(Princess& attacker, NPC& target) override;
    BattleResult visit(Dragon& attacker, NPC& target) override;
    BattleResult visit(WanderingKnight& attacker, NPC& target) override;
    
    void setBattleRange(double range) { battleRange = range; }
};