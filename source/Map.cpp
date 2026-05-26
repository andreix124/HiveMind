#include "../include/Map.h"
#include <fstream>   
#include <cstdlib>   
#include <ctime>    
#include <cstring>  

using namespace std;

// O celula e "walkable" daca nu e perete.
// BFS-ul de validare e gandit pentru agenti terestri.
static bool walkable(char c) {
    return c != '#';
}

// Valideaza harta cu BFS:
// pornim din baza 'B' si trebuie sa ajungem la toate celulele 'D' si 'S'.
// Daca nu exista drum, regeneram harta.
static bool validateMap(char** mat, int width, int height) {
    // Cautam baza si numaram cate obiective avem (S + D)
    int bx = -1, by = -1;
    int need = 0;
    int total = width * height;

    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            if (mat[i][j] == 'B') { by = i; bx = j; }
            if (mat[i][j] == 'D' || mat[i][j] == 'S') need++;
        }
    }

    // Daca nu exista baza, harta e invalida
    if (bx < 0 || by < 0) return false;

    // Matrice vizitare
    bool** vis = new bool*[height];
    for (int i = 0; i < height; i++) {
        vis[i] = new bool[width];
        for (int j = 0; j < width; j++) vis[i][j] = false;
    }

    // Coada BFS
    int* qi = new int[total];
    int* qj = new int[total];
    int head = 0, tail = 0;

    // Start din baza
    vis[by][bx] = true;
    qi[tail] = by;
    qj[tail] = bx;
    tail++;

    int reached = 0;

    while (head < tail) {
        int ci = qi[head];
        int cj = qj[head];
        head++;

        // Cand intram pe un obiectiv, il numaram
        if (mat[ci][cj] == 'D' || mat[ci][cj] == 'S') {
            reached++;
        }

        // 4 vecini (jos, sus, dreapta, stanga)
        if (ci + 1 < height && !vis[ci + 1][cj] && walkable(mat[ci + 1][cj])) {
            vis[ci + 1][cj] = true;
            qi[tail] = ci + 1; qj[tail] = cj; tail++;
        }
        if (ci - 1 >= 0 && !vis[ci - 1][cj] && walkable(mat[ci - 1][cj])) {
            vis[ci - 1][cj] = true;
            qi[tail] = ci - 1; qj[tail] = cj; tail++;
        }
        if (cj + 1 < width && !vis[ci][cj + 1] && walkable(mat[ci][cj + 1])) {
            vis[ci][cj + 1] = true;
            qi[tail] = ci; qj[tail] = cj + 1; tail++;
        }
        if (cj - 1 >= 0 && !vis[ci][cj - 1] && walkable(mat[ci][cj - 1])) {
            vis[ci][cj - 1] = true;
            qi[tail] = ci; qj[tail] = cj - 1; tail++;
        }
    }

    // Curatam ce am alocat local
    delete[] qi;
    delete[] qj;
    for (int i = 0; i < height; i++) delete[] vis[i];
    delete[] vis;

    // Harta e ok daca am atins toate S si D
    return reached == need;
}

// Genereaza o harta random si repeta pana trece validarea.

void ProceduralMapGenerator::generate(int width, int height) {
    srand((unsigned)time(0));

    // Matrice temporara
    char** mat = new char*[height];
    for (int i = 0; i < height; i++) mat[i] = new char[width];

    bool ok = false;

    while (!ok) {
        // Construim o baza cu caractere B, S, D
        // Restul sunt '.' sau '#'
        int D = destinations;
        int S = stations;
        int B = 1;

        int total = width * height;

        char* bag = new char[total];
        int k = 0;

        for (int i = 0; i < D && k < total; i++) bag[k++] = 'D';
        for (int i = 0; i < S && k < total; i++) bag[k++] = 'S';
        if (k < total) bag[k++] = 'B';

        const char letters[2] = {'.', '#'};
        while (k < total) bag[k++] = letters[rand() % 2];

        // Amestecam baza de caractere
        for (int i = total - 1; i > 0; i--) {
            int j = rand() % (i + 1);
            char tmp = bag[i];
            bag[i] = bag[j];
            bag[j] = tmp;
        }

        // Copiem din baza in matrice
        k = 0;
        for (int i = 0; i < height; i++)
            for (int j = 0; j < width; j++)
                mat[i][j] = bag[k++];

        // Validam conectivitatea
        ok = validateMap(mat, width, height);

        delete[] bag;
    }

    // Scriem harta in fisier
    ofstream out("map.txt");
    if (out.is_open()) {
        out << height << " " << width << "\n";
        for (int i = 0; i < height; i++) {
            for (int j = 0; j < width; j++) out << mat[i][j];
            out << "\n";
        }
        out.close();
    }

    // Eliberam matricea temporara
    for (int i = 0; i < height; i++) delete[] mat[i];
    delete[] mat;
}

// Destructor Map: elibereaza matricea daca exista
Map::~Map() {
    if (mat) {
        for (int i = 0; i < height; i++) delete[] mat[i];
        delete[] mat;
        mat = nullptr;
    }
}

// Verifica daca (x, y) este in harta
bool Map::inside(int x, int y) const {
    return (x >= 0 && y >= 0 && x < width && y < height);
}

// Returneaza caracterul din harta (presupunem ca inside e true)
char Map::get(int x, int y) const {
    return mat[y][x];
}

// Citeste harta din fisier in formatul nostru (height width + linii)
bool Map::loadFromFile(const char* filename) {
    ifstream f(filename);
    if (!f.is_open()) return false;

    int h, w;
    f >> h >> w;
    if (h <= 0 || w <= 0) return false;

    height = h;
    width = w;

    // Consumam newline dupa cele doua numere
    char line[4096];
    f.getline(line, 4096);

    // Alocam matricea
    mat = new char*[height];
    for (int i = 0; i < height; i++) {
        mat[i] = new char[width];
        for (int j = 0; j < width; j++) mat[i][j] = '.';
    }

    // Citim fiecare rand; daca linia e mai scurta, completam cu '.'
    for (int row = 0; row < height; row++) {
        f.getline(line, 4096);
        int len = (int)strlen(line);

        for (int col = 0; col < width; col++) {
            if (col < len) mat[row][col] = line[col];
            else mat[row][col] = '.';
        }
    }

    f.close();
    return true;
}

// Cauta prima aparitie a unui caracter (ex: 'B') 
bool Map::findFirst(char c, int& outX, int& outY) const {
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            if (mat[y][x] == c) {
                outX = x;
                outY = y;
                return true;
            }
        }
    }
    return false;
}
