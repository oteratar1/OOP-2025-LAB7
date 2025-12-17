
#include "../include/observer.hpp"
#include <iostream>
#include <fstream>
#include <algorithm>

// Observable методы
void Observable::addObserver(Observer* observer) {
    observers.push_back(observer);
}

void Observable::removeObserver(Observer* observer) {
    // Удаляем observer из вектора
    observers.erase(
        std::remove(observers.begin(), observers.end(), observer),
        observers.end()
    );
}

void Observable::notifyObservers(const std::string& message) {
    for (Observer* observer : observers) {
        observer->update(message);
    }
}

// ConsoleLogger
void ConsoleLogger::update(const std::string& message) {
    std::cout << "[LOG] " << message << std::endl;
}

// FileLogger
FileLogger::FileLogger(const std::string& filename) : filename(filename) {}

void FileLogger::update(const std::string& message) {
    std::ofstream file(filename, std::ios::app);  
    if (file.is_open()) {
        file << message << std::endl;
        file.close();
    }
}