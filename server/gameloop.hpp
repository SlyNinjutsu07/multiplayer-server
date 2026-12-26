#pragma once

#include <cstdint>

#include "game/world.hpp"
#include "net/networkmanager.hpp"

class GameLoop{
    private:
    const double selectedTickRate = 1.0 / 60.0;
    uint32_t currentServerTick = 0; 
    double accumulator = 0.0;

    World& world;
    NetworkManager& networkManager;

    public:
    GameLoop(World& world, NetworkManager& networkManager) 
        : world{world}, networkManager{networkManager}{}
    void step(); //steps through each tick
    
};