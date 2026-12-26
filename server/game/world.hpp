#pragma once
#include <unordered_map>

#include "player.hpp"

class NetworkManager;

class World{
    private:
    std::unordered_map<int, Player> players;
    public:
    void update(double deltaTime);
    void removePlayer(int id);
    void addPlayer(int id);
};
