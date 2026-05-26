#pragma once
#include <cstring>
#include "Position.h"
#include "Path.h"

// Clasa de baza pentru toti agentii din simulare.
// Contine starea, bateria, pozitia si logica comuna.
// Drone / Robot / Scooter vor deriva din ea.
class Agent {
protected:
    int id;                 // id unic agent
    int battery;            // nivel curent baterie
    char* state;            // stare ca string: "IDLE", "MOVING", etc

    Position pos;           // pozitia curenta pe harta

    int targetX, targetY;   // destinatie curenta
    char hasTarget;         // daca are sau nu target setat

    char deadCounted;       // folosit ca sa nu penalizam de mai multe ori
    int packageIndex;       // index pachet asignat (-1 daca e liber)

    Path path;              // drumul calculat catre target

public:
    Agent()
        : id(-1), battery(0), state(0),
          targetX(0), targetY(0),
          hasTarget(0), deadCounted(0),
          packageIndex(-1) {}

    // Interfata comuna pentru toti agentii
    virtual const char getSymbol() const = 0;      // simbol afisat pe harta
    virtual int getSpeed() const = 0;              // cate celule parcurge pe tick
    virtual int getBatteryMax() const = 0;         // baterie maxima
    virtual int getConsumption() const = 0;        // consum pe tick
    virtual int getCost() const = 0;               // cost economic per tick
    virtual int getCapacity() const = 0;           // capacitate pachete
    virtual bool canTraverse(char cell) const = 0; // daca poate merge pe celula

    void setId(int nid) { id = nid; }
    int getId() const { return id; }

    void setBattery(int b) { battery = b; }
    int getBattery() const { return battery; }

    void setPos(int x, int y) { pos.set(x, y); }
    Position getPos() const { return pos; }

    // Seteaza starea agentului ca string
    void setState(const char* s) {
        if (state) delete[] state;
        state = new char[(int)strlen(s) + 1];
        strcpy(state, s);
    }

    // Daca nu e setata explicit, consideram IDLE
    const char* getState() const {
        return state ? state : "IDLE";
    }

    // Target pentru livrare sau incarcare
    void setTarget(int x, int y) {
        targetX = x;
        targetY = y;
        hasTarget = 1;
    }

    void clearTarget() { hasTarget = 0; }
    char hasTargetSet() const { return hasTarget; }

    int getTargetX() const { return targetX; }
    int getTargetY() const { return targetY; }

    // Flag pentru penalizare agent mort
    char isDeadCounted() const { return deadCounted; }
    void setDeadCounted(char v) { deadCounted = v; }

    // Pachet asociat agentului
    int getPackage() const { return packageIndex; }
    void setPackage(int i) { packageIndex = i; }

    // Acces la path-ul calculat
    Path& getPath() { return path; }
    void clearPath() { path.clear(); }

    virtual ~Agent() {
        if (state) delete[] state;
    }
};

// Agent aerian: ignora zidurile
class Drone : public Agent {
public:
    static const char symbol;
    static int speed, batteryMax, consumption, cost, capacity;

    const char getSymbol() const override;
    int getSpeed() const override;
    int getBatteryMax() const override;
    int getConsumption() const override;
    int getCost() const override;
    int getCapacity() const override;
    bool canTraverse(char cell) const override;
};

// Agent terestru lent, dar ieftin
class Robot : public Agent {
public:
    static const char symbol;
    static int speed, batteryMax, consumption, cost, capacity;

    const char getSymbol() const override;
    int getSpeed() const override;
    int getBatteryMax() const override;
    int getConsumption() const override;
    int getCost() const override;
    int getCapacity() const override;
    bool canTraverse(char cell) const override;
};

// Agent terestru mai rapid, cost mediu
class Scooter : public Agent {
public:
    static const char symbol;
    static int speed, batteryMax, consumption, cost, capacity;

    const char getSymbol() const override;
    int getSpeed() const override;
    int getBatteryMax() const override;
    int getConsumption() const override;
    int getCost() const override;
    int getCapacity() const override;
    bool canTraverse(char cell) const override;
};
