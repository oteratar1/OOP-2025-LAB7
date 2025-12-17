
#pragma once
#include <string>
#include <cmath>

class BattleVisitor;
struct BattleResult;

class NPC {
protected:
    int x{0};
    int y{0};
    std::string name;
    bool alive{true};

public:
    NPC(const std::string& name, int x, int y);
    virtual ~NPC() = default;
    
    int getX() const;
    int getY() const;
    std::string getName() const;
    bool isAlive() const;
    void kill();
    
    virtual BattleResult accept(BattleVisitor& visitor, NPC& other) = 0;
    virtual std::string getType() const = 0;
    virtual int getMoveDistance() const = 0;
    virtual int getAttackDistance() const = 0;
    
    double distanceTo(const NPC& other) const;
    
    // Движение
    void move(int maxX, int maxY);
};

class Princess : public NPC {
public:
    Princess(const std::string& name, int x, int y);
    std::string getType() const override;
    int getMoveDistance() const override;
    int getAttackDistance() const override;
    BattleResult accept(BattleVisitor& visitor, NPC& other) override;
};

class Dragon : public NPC {
public:
    Dragon(const std::string& name, int x, int y);
    std::string getType() const override;
    int getMoveDistance() const override;
    int getAttackDistance() const override;
    BattleResult accept(BattleVisitor& visitor, NPC& other) override;
};

class WanderingKnight : public NPC {
public:
    WanderingKnight(const std::string& name, int x, int y);
    std::string getType() const override;
    int getMoveDistance() const override;
    int getAttackDistance() const override;
    BattleResult accept(BattleVisitor& visitor, NPC& other) override;
};