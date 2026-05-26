#pragma once

class Report {
public:
    static void write(const char* filename,
                      int ticks,

                      int packagesTotal,
                      int packagesDelivered,
                      int packagesLate,
                      int packagesUndelivered,

                      int agentsTotal,
                      int agentsDead,
                      int drones,
                      int robots,
                      int scooters,

                      int totalRewards,
                      int totalCosts,
                      int penaltyDead,
                      int penaltyLate,
                      int penaltyUndelivered,
                      int profitFinal);
};
