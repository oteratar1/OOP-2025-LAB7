#pragma once
#include "npc.hpp"
#include "battle_visitor.hpp"
#include "observer.hpp"
#include <vector>
#include <memory>
#include <thread>
#include <mutex>
#include <queue>
#include <atomic>
#include <condition_variable>

class BattleManager {
private:
    std::vector<std::shared_ptr<NPC>> npcs;
    Observable observable;

    mutable std::mutex npcsMutex;
    mutable std::mutex logMutex;
    std::mutex battleQueueMutex;
    std::condition_variable battleCV;

    std::queue<std::pair<std::shared_ptr<NPC>, std::shared_ptr<NPC>>> battleQueue;

    std::atomic<bool> running{false};
    std::atomic<int> mapSize{100};
    
    std::atomic<size_t> aliveCount{0};
    
    std::thread movementThread;
    std::thread battleThread;
    
    
    void movementLoop();
    void battleLoop();
    
public:
    BattleManager();
    ~BattleManager();
    
    void addNPC(std::shared_ptr<NPC> npc);
    void removeNPC(std::shared_ptr<NPC> npc);
    void printAllNPCs() const;
    
    
    size_t getAliveCount() const { return aliveCount.load(); }
    
    // Управление симуляцией
    void startSimulation();
    void stopSimulation();
    
    // Наблюдатели
    void addObserver(Observer* observer);
    void removeObserver(Observer* observer);
    
    
    void saveToFile(const std::string& filename) const;
    void loadFromFile(const std::string& filename);
};