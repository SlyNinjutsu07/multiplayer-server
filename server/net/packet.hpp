#pragma once
#include <cstdint>
#include <vector>

struct ClientInput{
    int clientID;
    int seq;
    bool up, down, left, right;
};

struct PlayerData{
    int clientID;
    float x, y;
    float dx, dy;
    int lastSeq;
};

struct ServerWorldState{
    std::vector<PlayerData> playerData;
};