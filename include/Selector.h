#pragma once
#include "Agent.h"
#include "Client.h"
#include "Package.h"

// Selector = alege agentul pentru un pachet (greedy).
class Selector {
public:
    Agent* pickAgent(int tick,
                     Package& p,
                     Agent** agents,
                     int agentCount,
                     Client* clients,
                     int clientCount);
};
