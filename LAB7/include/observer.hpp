
#pragma once
#include <string>
#include <memory>
#include <vector>

class Observer {
public:
    virtual ~Observer() = default;
    virtual void update(const std::string& message) = 0;
};

class Observable {
private:
    std::vector<Observer*> observers;
public:
    void addObserver(Observer* observer);
    void removeObserver(Observer* observer);
    void notifyObservers(const std::string& message);
};

class ConsoleLogger : public Observer {
public:
    void update(const std::string& message) override;
};


class FileLogger : public Observer {
private:
    std::string filename;
public:
    FileLogger(const std::string& filename = "log.txt");
    void update(const std::string& message) override;
};