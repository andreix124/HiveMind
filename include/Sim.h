#pragma once
#include <cstring>

#include "Map.h"
#include "Config.h"
#include "Agent.h"
#include "Client.h"
#include "PkgManager.h"
#include "Profit.h"
#include "Selector.h"
#include "BFS.h"
#include "Report.h"
#include "Utils.h"

// Clasa care ruleaza simularea
class Sim {
    Map* map;
    Config config;

    Agent** agents;
    int agentCount;
    int agentCap;

    Client* clients;
    int clientCount;

    int baseX, baseY;

    Position* chargers;
    int chargerCount;

    PkgManager* pkgManager;
    Profit profit;
    Selector selector;
    BFS* bfs;

    int totalRewards;
    int totalCosts;

    void ensureAgentCapacity();
    void initClients();
    void initChargers();

    void spawnPackages(int tick);
    void updateStates(int tick);
    void moveAgents(int tick);
    void delivery(int tick);
    void printFinal(int ticks);

    void chargeAgent(Agent* a);
    void chargeDistance(Agent* a);
    int nearestCharger(Agent* a, int& outX, int& outY) const;

public:
    Sim(Map* m, const Config& c);
    void addAgent(Agent* a);
    void run(int ticks);
    ~Sim();
};
