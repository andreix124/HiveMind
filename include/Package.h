#pragma once

// Reprezinta un pachet ce trebuie livrat catre un client.
// Fluxul unui pachet este:
// W (waiting) -> T (in transit) -> D (delivered)
// Daca livrarea esueaza, statusul devine F (failed).
//
// Pickup-ul este simplu: agentul pleaca din Baza (B)
// si merge direct la client.
class Package {
    int id;             // id unic pachet
    int spawnTick;      // tick-ul la care a aparut
    int dueTick;        // deadline-ul de livrare
    int reward;         // recompensa la livrare

    int clientIndex;    // index client destinatie
    int agentId;        // id agent asignat

    char status;        // W, T, D sau F
    int pickedTick;     // cand a fost preluat
    int deliveredTick;  // cand a fost livrat

public:
    Package()
        : id(-1), spawnTick(0), dueTick(0), reward(0),
          clientIndex(-1), agentId(-1),
          status('W'), pickedTick(-1), deliveredTick(-1) {}

    // Initializeaza pachetul la spawn
    void init(int nid, int tick, int deadlineTicks, int rew, int cIndex) {
        id = nid;
        spawnTick = tick;
        dueTick = tick + deadlineTicks;
        reward = rew;
        clientIndex = cIndex;
        agentId = -1;
        status = 'W';
        pickedTick = -1;
        deliveredTick = -1;
    }

    int getId() const { return id; }
    int getSpawnTick() const { return spawnTick; }
    int getDueTick() const { return dueTick; }
    int getReward() const { return reward; }
    int getClient() const { return clientIndex; }

    // Agent asignat pachetului
    int getAgent() const { return agentId; }
    void setAgent(int aid) { agentId = aid; }

    // Status pachet
    char getStatus() const { return status; }
    void setStatus(char s) { status = s; }

    // Momente importante din ciclul de viata
    void setPickedTick(int t) { pickedTick = t; }
    void setDeliveredTick(int t) { deliveredTick = t; }

    // Verificari rapide de stare
    bool isWaiting() const { return status == 'W'; }
    bool isTransit() const { return status == 'T'; }
    bool isDelivered() const { return status == 'D'; }
    bool isFailed() const { return status == 'F'; }
};

