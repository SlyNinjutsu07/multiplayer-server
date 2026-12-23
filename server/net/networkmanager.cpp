#include <uwebsockets/App.h>
#include <nlohmann/json.hpp>

#include "networkmanager.hpp"
#include "game/world.hpp"

using json = nlohmann::json;

struct NetworkManager::PerSocketData{
    uint32_t clientID;
};

void NetworkManager::broadcastGameState(World& world){
    
}

void NetworkManager::takeInputs(){

}

void NetworkManager::run(int port){
    uWS::App().ws<PerSocketData>("/*", {
        // when test.html connects
        .open = [](auto *ws){
            std::cout << "Client connected\n";
        },

        //triggered when client runs socket.send(...)
        .message = [](auto *ws, std::string_view message, uWS::OpCode OPCODE){
            if(OPCODE != uWS::OpCode::TEXT) return; //we only accept TEXT
            try{
                json data = json::parse(message);
                std::cout << message << std::endl;
                ws->send(message, uWS::OpCode::TEXT);
            } catch (...){
                std::cerr << "Error in retrieving message...\n";
            }
        }
    }).listen(port, [port](auto *ws){
        if (ws) std::cout << "Listening on port 9001...\n";
    }).run();
}