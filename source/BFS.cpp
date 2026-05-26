#include "../include/BFS.h"

// Constructor BFS.

BFS::BFS(Map* m) : map(m) {
    w = map->getWidth();
    h = map->getHeight();
    n = w * h;
}

// Calculeaza un drum folosind BFS de la (sx, sy) la (tx, ty).
// Drumul rezultat este salvat direct in Path-ul agentului.
bool BFS::compute(Agent* a, int sx, int sy, int tx, int ty) {
    // Verificari de baza
    if (!map->inside(sx, sy) || !map->inside(tx, ty)) return false;
    if (!a->canTraverse(map->get(tx, ty))) return false;

    // Vectori auxiliari pentru BFS
    int* parent = new int[n];   // pentru reconstructia drumului
    char* vis = new char[n];    // noduri vizitate
    for (int i = 0; i < n; i++) {
        parent[i] = -1;
        vis[i] = 0;
    }

    int start = index(sx, sy);
    int goal = index(tx, ty);

    // Coada 
    int* q = new int[n];
    int head = 0, tail = 0;

    q[tail++] = start;
    vis[start] = 1;

    // Deplasare in 4 directii
    int dx[4] = {1, -1, 0, 0};
    int dy[4] = {0, 0, 1, -1};

    // BFS clasic
    while (head < tail) {
        int cur = q[head++];
        if (cur == goal) break;

        int cx, cy;
        xy(cur, cx, cy);

        for (int k = 0; k < 4; k++) {
            int nx = cx + dx[k];
            int ny = cy + dy[k];

            if (!map->inside(nx, ny)) continue;
            if (!a->canTraverse(map->get(nx, ny))) continue;

            int ni = index(nx, ny);
            if (vis[ni]) continue;

            vis[ni] = 1;
            parent[ni] = cur;
            q[tail++] = ni;
        }
    }

    delete[] q;

    // Daca nu am ajuns la destinatie
    if (!vis[goal]) {
        delete[] parent;
        delete[] vis;
        return false;
    }

    // Reconstructie drum (fara pozitia de start)
    int length = 0;
    int p = goal;
    while (p != -1 && p != start) {
        length++;
        p = parent[p];
    }

    if (p == -1) {
        delete[] parent;
        delete[] vis;
        return false;
    }

    // Construim vectorii de coordonate
    int* px = new int[length];
    int* py = new int[length];

    int cur = goal;
    for (int i = length - 1; i >= 0; i--) {
        int x, y;
        xy(cur, x, y);
        px[i] = x;
        py[i] = y;
        cur = parent[cur];
    }

    // Salvam drumul in agent
    a->getPath().set(px, py, length);

    delete[] parent;
    delete[] vis;
    return true;
}
