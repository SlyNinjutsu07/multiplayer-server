#include <uwebsockets/App.h>
#include <nlohmann/json.hpp>

#include "networkmanager.hpp"
#include "game/world.hpp"

using json = nlohmann::json;

struct NetworkManager::PerSocketData{
    int clientID = 0;
};

void NetworkManager::broadcastGameState(World& world){
    
}

std::vector<ClientInput> NetworkManager::takeInputs(){
    std::vector<ClientInput> result;
    result.swap(queuedInputs);
    return result;
}

void NetworkManager::run(int port){
    uWS::App().ws<PerSocketData>("/*", {
        // when a client connects to test.html
        .open = [this](auto *ws){
            std::cout << "Client connected\n";
            ws->getUserData()->clientID = nextClientID++;
            joinedClients.push_back(ws->getUserData()->clientID);
        },

        //triggered when client runs socket.send(...)
        .message = [this](auto *ws, std::string_view message, uWS::OpCode OPCODE){
            if(OPCODE != uWS::OpCode::TEXT) return; //we only accept TEXT
            try{
                json data = json::parse(message);
                if(data["type"] == "input"){
                    ClientInput input;
                    input.clientID = ws->getUserData()->clientID;
                    input.seq = data["seq"];
                    input.up = data["up"];
                    input.down = data["down"];
                    input.left = data["left"];
                    input.right = data["right"];
                    queuedInputs.push_back(input);
                }
                if(data["up"] == true) ws->send("The client pressed W!", uWS::OpCode::TEXT);
                std::cout << message << " client:"<< ws->getUserData()->clientID << std::endl;
            } catch (...){
                std::cerr << "Error in retrieving message...\n";
            }
        },

        .close = [this](auto *ws, int code, std::string_view message){
            std::cout << "Client " << ws->getUserData()->clientID << " disconnected\n";
            leftClients.push_back(ws->getUserData()->clientID);
        }
    }).listen(port, [port](auto *ws){
        if (ws) std::cout << "Listening on port 9001...\n";
    }).run();
}