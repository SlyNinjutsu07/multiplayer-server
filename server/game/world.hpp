#pragma once
#include <unordered_map>

#include "player.hpp"

class NetworkManager;

class World{
    public:
    void update(double deltaTime);
    void removePlayer(int id);
    void addPlayer(int id);
    private:
    std::unordered_map<int, Player> players;
};
