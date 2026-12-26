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

//Flush inputs and return them for processing
std::vector<ClientInput> NetworkManager::takeInputs(){
    std::vector<ClientInput> result;
    result.swap(queuedInputs);
    return result;
}

//Run the server network
void NetworkManager::run(int port, std::function<void()> tickFn){
    //make tickFn static so it doesnt have to be constantly created/destroyed; for the timer
    static std::function<void()> onTick;
    onTick = tickFn;

    //Create a timer and attach it to the websocket loop
    us_timer_t* timer = us_create_timer((us_loop_t*) uWS::Loop::get(), 0, 0);
    us_timer_set(timer, [](us_timer_t*){onTick();}, 5, 5);

    //Run websocket, with PerSocketData for each client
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

        //When client leaves the site
        .close = [this](auto *ws, int code, std::string_view message){
            std::cout << "Client " << ws->getUserData()->clientID << " disconnected\n";
            leftClients.push_back(ws->getUserData()->clientID);
        }
    }).listen(port, [port](auto *ws){
        if (ws) std::cout << "Listening on port 9001...\n";
    }).run();
}