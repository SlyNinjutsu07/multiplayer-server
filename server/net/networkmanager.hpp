#pragma once

#include <queue>
#include <vector>

#include "packet.hpp"

class World;

class NetworkManager{
    public:
    void broadcastGameState(World& world);
    std::vector<ClientInput> takeInputs();
    void run(int port);
    private:
    struct PerSocketData;
    std::vector<ClientInput> queuedInputs;
    std::vector<int> joinedClients;
    std::vector<int> leftClients;
    int nextClientID = 1;
    //void getInputs();
};