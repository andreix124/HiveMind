#pragma once

// Imparte doua valori intregi si rotunjeste in sus.
// Utila pentru estimari de timp sau pasi.
template <typename T>
T ceilDiv(T a, T b) {
    return (a + b - 1) / b; // presupunem b > 0
}

// Modul generic pentru tipuri numerice.

template <typename T>
T absT(T x) {
    return (x < 0) ? -x : x;
}

// Distanta Manhattan pe grid.
// Se foloseste pentru estimari rapide fara pathfinding.
inline int manhattan(int x1, int y1, int x2, int y2) {
    return absT(x1 - x2) + absT(y1 - y2);
}

// Verifica daca o celula permite incarcare.
// B = baza, S = statie de incarcare.
inline char isChargingCell(char c) {
    return (c == 'B' || c == 'S') ? 1 : 0;
}
