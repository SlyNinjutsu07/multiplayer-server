#include <iostream>

#include "game/world.hpp"
#include "net/networkmanager.hpp"
#include "gameloop.hpp"

int main(){
    World world;
    NetworkManager network;
    //GameLoop loop(world, network);
    
    //gameLoop(world, network);
    network.run(9001);
    return 0;
}