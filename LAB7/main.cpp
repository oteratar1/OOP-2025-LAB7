#include "include/factory.hpp"
#include "include/battle_manager.hpp"
#include "include/observer.hpp"
#include <iostream>
#include <chrono>
#include <thread>

int main() {
    std::cout << "========================================" << std::endl;
    std::cout << "Лабораторная работа №7" << std::endl;
    std::cout << "Многопоточная симуляция боев NPC" << std::endl;
    std::cout << "========================================" << std::endl;
    
    BattleManager manager;
    
    // Логи в файл
    FileLogger fileLogger("battle_log.txt");
    manager.addObserver(&fileLogger);
    
    std::cout << "Создано NPC: " << manager.getAliveCount() << std::endl;
    std::cout << "Запуск симуляции на 30 секунд..." << std::endl;
    std::cout << "----------------------------------------" << std::endl;
    
    auto start = std::chrono::steady_clock::now();
    manager.startSimulation();
    
    // Простой прогресс
    for (int i = 0; i < 30; ++i) {
        std::this_thread::sleep_for(std::chrono::seconds(1));
        std::cout << "Время: " << (i + 1) << "с" << std::endl;
    }
    
    manager.stopSimulation();
    auto end = std::chrono::steady_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::seconds>(end - start);
    
    // Сохраняем
    manager.saveToFile("survivors.txt");
    
    std::cout << "----------------------------------------" << std::endl;
    std::cout << "Симуляция завершена за " << duration.count() << " секунд" << std::endl;
    std::cout << "Выжило NPC: " << manager.getAliveCount() << std::endl;
    std::cout << "========================================" << std::endl;
    
    return 0;
}