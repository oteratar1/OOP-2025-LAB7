
#include "../include/battle_visitor.hpp"
#include "../include/npc.hpp"
#include "../include/dice.hpp"
#include <sstream>

BattleResult ConcreteBattleVisitor::visit(Princess& attacker, NPC& target) {
    std::stringstream ss;
    ss << attacker.getName() << " (Princess) пытается атаковать " 
       << target.getName() << " (" << target.getType() << ")";
    
    // Принцесса слабая: кубик 1-3
    int attack = Dice::roll() / 2;  // 1-3
    int defense = Dice::roll();     // 1-6 у цели
    
    ss << " | Атака: " << attack << " vs Защита: " << defense;
    
    if (attack > defense) {
        ss << " | " << attacker.getName() << " убивает " << target.getName();
        observable.notifyObservers(ss.str());
        return BattleResult(true, false, false, ss.str());
    }
    
    ss << " | Промах";
    observable.notifyObservers(ss.str());
    return BattleResult(false, false, false, ss.str());
}

BattleResult ConcreteBattleVisitor::visit(Dragon& attacker, NPC& target) {
    std::stringstream ss;
    ss << attacker.getName() << " (Dragon) пытается атаковать " 
       << target.getName() << " (" << target.getType() << ")";
    
    // Дракон сильный: кубик 3-6
    int attack = (Dice::roll() + 2) / 2 + 2;  // 3-6
    int defense = Dice::roll();               // 1-6
    
    ss << " | Атака: " << attack << " vs Защита: " << defense;
    
    if (attack > defense) {
        ss << " | " << attacker.getName() << " убивает " << target.getName();
        observable.notifyObservers(ss.str());
        return BattleResult(true, false, false, ss.str());
    }
    
    ss << " | Промах";
    observable.notifyObservers(ss.str());
    return BattleResult(false, false, false, ss.str());
}

BattleResult ConcreteBattleVisitor::visit(WanderingKnight& attacker, NPC& target) {
    std::stringstream ss;
    ss << attacker.getName() << " (WanderingKnight) пытается атаковать " 
       << target.getName() << " (" << target.getType() << ")";
    
    
    int attack = (Dice::roll() + 1) / 2 + 1;  // 2-5
    int defense = Dice::roll();               // 1-6
    
    ss << " | Атака: " << attack << " vs Защита: " << defense;
    
    if (attack > defense) {
        ss << " | " << attacker.getName() << " убивает " << target.getName();
        observable.notifyObservers(ss.str());
        return BattleResult(true, false, false, ss.str());
    }
    
    ss << " | Промах";
    observable.notifyObservers(ss.str());
    return BattleResult(false, false, false, ss.str());
}