#pragma once

// Path reprezinta drumul calculat pentru un agent.
// Este o lista de pozitii (x, y) care sunt parcurse in ordine.
// Implementare simpla cu tablouri alocate dinamic.
class Path {
    int* xs;     // coordonatele X ale drumului
    int* ys;     // coordonatele Y ale drumului
    int len;     // lungimea drumului
    int idx;     // pasul curent

public:
    Path() : xs(0), ys(0), len(0), idx(0) {}

    // Elibereaza drumul curent
    void clear() {
        if (xs) delete[] xs;
        if (ys) delete[] ys;
        xs = 0;
        ys = 0;
        len = 0;
        idx = 0;
    }

    // Seteaza un nou drum
    // Vectorii px si py sunt preluati direct
    void set(int* px, int* py, int n) {
        clear();
        if (n <= 0) return;
        xs = px;
        ys = py;
        len = n;
        idx = 0;
    }

    // Verifica daca mai exista pasi de parcurs
    bool hasNext() const { return idx < len; }

    // Urmatorul pas fara a avansa
    void peekNext(int& x, int& y) const {
        x = xs[idx];
        y = ys[idx];
    }

    // Trecem la urmatorul pas
    void advance() {
        if (idx < len)
            idx++;
    }

    ~Path() { clear(); }
};
