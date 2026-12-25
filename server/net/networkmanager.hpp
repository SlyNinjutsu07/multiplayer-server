#pragma once

#include <queue>
#include <vector>

#include "packet.hpp"

class World;

class NetworkManager{
    public:
    void broadcastGameState(World& world);
    void takeInputs();
    void run(int port);
    private:
    struct PerSocketData;
    std::queue<ClientInput> inputQueue;
    std::vector<int> joinedClients;
    std::vector<int> leftClients;
    int nextClientID = 1;
    //void getInputs();
};