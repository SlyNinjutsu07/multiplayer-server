#pragma once

#include <functional>
#include <vector>

#include "packet.hpp"

class World;

class NetworkManager{
    private:
    struct PerSocketData;
    std::vector<ClientInput> queuedInputs;
    std::vector<int> joinedClients;
    std::vector<int> leftClients;
    int nextClientID = 1;
    public:
    void broadcastGameState(World& world);
    std::vector<ClientInput> takeInputs();
    void run(int port, std::function<void()> onTick);
};