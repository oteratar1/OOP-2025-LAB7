#include "../include/battle_manager.hpp"
#include "../include/factory.hpp"
#include "../include/dice.hpp"
#include <iostream>
#include <algorithm>
#include <fstream>
#include <chrono>
#include <random>

using namespace std::chrono_literals;

namespace {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> coordDist(0, 100);
    
    std::shared_ptr<NPC> createRandomNPC(int id) {
        static std::vector<std::string> types = {"Princess", "Dragon", "WanderingKnight"};
        std::uniform_int_distribution<> typeDist(0, types.size() - 1);
        
        std::string type = types[typeDist(gen)];
        std::string name = type + "_" + std::to_string(id);
        int x = coordDist(gen);
        int y = coordDist(gen);
        
        return factoryNPC::createNPC(type, name, x, y);
    }
}


BattleManager::BattleManager() {
    // Создаем 50 NPC
    for (int i = 0; i < 50; ++i) {
        auto npc = createRandomNPC(i);
        if (npc) {
            npcs.push_back(npc);
        }
    }
    aliveCount.store(npcs.size());
    
 
}


BattleManager::~BattleManager() {
    stopSimulation();
}

void BattleManager::addNPC(std::shared_ptr<NPC> npc) {
    std::lock_guard<std::mutex> lock(npcsMutex);
    npcs.push_back(npc);
    aliveCount.store(npcs.size());
}

void BattleManager::removeNPC(std::shared_ptr<NPC> npc) {
    std::lock_guard<std::mutex> lock(npcsMutex);
    auto it = std::find(npcs.begin(), npcs.end(), npc);
    if (it != npcs.end()) {
        (*it)->kill();
        npcs.erase(it);
        aliveCount.store(npcs.size());
    }
}


void BattleManager::printAllNPCs() const {
    std::lock_guard<std::mutex> lock(npcsMutex);
    std::lock_guard<std::mutex> logLock(logMutex);
    
    std::cout << "=== Все NPC (" << npcs.size() << ") ===" << std::endl;
    for (const auto& npc : npcs) {
        if (npc->isAlive()) {
            std::cout << npc->getType() << " " << npc->getName() 
                      << " (" << npc->getX() << ", " << npc->getY() << ")" << std::endl;
        }
    }
}

void BattleManager::movementLoop() {
    while (running) {
        
        {
            std::lock_guard<std::mutex> lock(npcsMutex);
            for (auto& npc : npcs) {
                if (npc->isAlive()) {
                    npc->move(mapSize, mapSize);
                }
            }
        }
        
        
        std::vector<std::pair<std::shared_ptr<NPC>, std::shared_ptr<NPC>>> battles;
        {
            std::lock_guard<std::mutex> lock(npcsMutex);
            
            for (size_t i = 0; i < npcs.size(); ++i) {
                if (!npcs[i]->isAlive()) continue;
                
                for (size_t j = i + 1; j < npcs.size(); ++j) {
                    if (!npcs[j]->isAlive()) continue;
                    
                    double dist = npcs[i]->distanceTo(*npcs[j]);
                    int attackDist = std::max(
                        npcs[i]->getAttackDistance(),
                        npcs[j]->getAttackDistance()
                    );
                    
                    if (dist <= attackDist) {
                        
                        battles.push_back({npcs[i], npcs[j]});
                        battles.push_back({npcs[j], npcs[i]});
                    }
                }
            }
        }
        
        if (!battles.empty()) {
            std::lock_guard<std::mutex> lock(battleQueueMutex);
            for (auto& pair : battles) {
                battleQueue.push(pair);
            }
            battleCV.notify_one();
        }
        
        std::this_thread::sleep_for(100ms);
    }
}

void BattleManager::battleLoop() {
    ConcreteBattleVisitor visitor(observable, 100.0);
    
    while (running) {
      
        std::pair<std::shared_ptr<NPC>, std::shared_ptr<NPC>> battlePair;
        bool hasTask = false;
        
        {
            std::unique_lock<std::mutex> lock(battleQueueMutex);
            if (battleQueue.empty()) {
                lock.unlock();
                std::this_thread::sleep_for(50ms);
                continue;
            }
            
            battlePair = battleQueue.front();
            battleQueue.pop();
            hasTask = true;
        }
        
        if (!hasTask) continue;
        
        auto attacker = battlePair.first;
        auto target = battlePair.second;
        
        
        bool bothAlive = false;
        {
            std::lock_guard<std::mutex> lock(npcsMutex);
            bothAlive = attacker->isAlive() && target->isAlive();
        }
        
        if (!bothAlive) continue;
        
        BattleResult result = attacker->accept(visitor, *target);
       
        if (result.attackerWins) {
            std::lock_guard<std::mutex> lock(npcsMutex);
            
            auto it = std::find(npcs.begin(), npcs.end(), target);
            if (it != npcs.end() && (*it)->isAlive()) {
                (*it)->kill();
                npcs.erase(it);
                aliveCount.store(npcs.size());
                
                std::lock_guard<std::mutex> logLock(logMutex);
                std::cout << "[BATTLE] " << attacker->getName() 
                          << " убил " << target->getName() << std::endl;
            }
        }
        
        std::this_thread::sleep_for(10ms);
    }
}

void BattleManager::startSimulation() {
    if (running) return;
    
    running = true;
    
    movementThread = std::thread(&BattleManager::movementLoop, this);
    battleThread = std::thread(&BattleManager::battleLoop, this);
    
    std::lock_guard<std::mutex> lock(logMutex);
    std::cout << "Симуляция запущена" << std::endl;
}

void BattleManager::stopSimulation() {
    if (!running) return;
    
    running = false;
   
    {
        std::lock_guard<std::mutex> lock(battleQueueMutex);
        battleCV.notify_all();
    }
 
    if (movementThread.joinable()) movementThread.join();
    if (battleThread.joinable()) battleThread.join();
    
    std::lock_guard<std::mutex> lock(logMutex);
    std::cout << "Симуляция остановлена" << std::endl;
}

void BattleManager::addObserver(Observer* observer) {
    observable.addObserver(observer);
}

void BattleManager::removeObserver(Observer* observer) {
    observable.removeObserver(observer);
}

void BattleManager::saveToFile(const std::string& filename) const {
    std::ofstream file(filename);
    if (!file.is_open()) {
        std::lock_guard<std::mutex> lock(logMutex);
        std::cerr << "Ошибка сохранения: " << filename << std::endl;
        return;
    }
    
    std::lock_guard<std::mutex> lock(npcsMutex);
    for (const auto& npc : npcs) {
        if (npc->isAlive()) {
            file << npc->getType() << " "
                 << npc->getName() << " "
                 << npc->getX() << " "
                 << npc->getY() << "\n";
        }
    }
    
    file.close();
    
    std::lock_guard<std::mutex> logLock(logMutex);
    std::cout << "Сохранено " << npcs.size() << " NPC в " << filename << std::endl;
}

void BattleManager::loadFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::lock_guard<std::mutex> lock(logMutex);
        std::cerr << "Ошибка загрузки: " << filename << std::endl;
        return;
    }
    
    std::lock_guard<std::mutex> lock(npcsMutex);
    npcs.clear();
    
    std::string type, name;
    int x, y;
    
    while (file >> type >> name >> x >> y) {
        auto npc = factoryNPC::createNPC(type, name, x, y);
        if (npc) {
            npcs.push_back(npc);
        }
    }
    
    file.close();
    aliveCount.store(npcs.size());
    
    std::lock_guard<std::mutex> logLock(logMutex);
    std::cout << "Загружено " << npcs.size() << " NPC из " << filename << std::endl;
}