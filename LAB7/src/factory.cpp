
#include "../include/factory.hpp"
#include <memory>

std::shared_ptr<NPC> factoryNPC::createNPC(
    const std::string &type, 
    const std::string &name, 
    int x, 
    int y
) {
    // Проверяем границы карты (100×100)
    if (x < 0 || x >= 101 || y < 0 || y >= 101) {
        return nullptr;
    }
    
    if (type == "Princess") {
        return std::make_shared<Princess>(name, x, y);
    }
    else if (type == "Dragon") {
        return std::make_shared<Dragon>(name, x, y);
    }
    else if (type == "WanderingKnight") {
        return std::make_shared<WanderingKnight>(name, x, y);
    }
    else {
        return nullptr;  // неизвестный тип
    }
}