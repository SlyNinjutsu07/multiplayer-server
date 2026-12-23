#pragma once

class World;

class NetworkManager{
    public:
    void broadcastGameState(World& world);
    void takeInputs();
    void run(int port);
    private:
    struct PerSocketData;
    //void getInputs();
};