
#pragma once
#include "npc.hpp"
#include <memory>

class factoryNPC {
public:
    static std::shared_ptr<NPC> createNPC(
        const std::string& type, 
        const std::string& name, 
        int x, 
        int y
    );
};