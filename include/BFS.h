#pragma once
#include "Map.h"
#include "Agent.h"

// BFS pathfinder simplu .
// Calculeaza un drum minim (in pasi) si il pune in  Agent::Path.
class BFS {
    Map* map;
    int w, h, n;

    int index(int x, int y) const {
         return y * w + x; 
        }
    void xy(int idx, int& x, int& y) const {
         y = idx / w; x = idx % w;
         }

public:
    BFS(Map* m);

    // Construieste path de la (sx,sy) la (tx,ty)
    bool compute(Agent* a, int sx, int sy, int tx, int ty);
};
