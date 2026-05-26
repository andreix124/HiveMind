#pragma once
/*
    Map.h

    Contine:
    - interfata pentru generarea hartii (Strategy Pattern)
    - generator procedural de harta
    - clasa Map folosita la runtime

    Harta este o matrice de caractere:
    '.' drum liber
    '#' perete
    'B' baza
    'S' statie de incarcare
    'D' client
*/

#include <iostream>

// Interfata pentru generatorul de harta
// Defineste ce trebuie sa stie sa faca un generator,
// fara sa ne intereseze implementarea concreta.
class IMapGenerator {
public:
    // Incarca harta (folosita la generator din fisier)
    virtual void load() = 0;

    // Genereaza o harta de dimensiune data
    virtual void generate(int width, int height) = 0;

    // Destructor virtual pentru mostenire corecta
    virtual ~IMapGenerator() {}
};

// Generator procedural de harta
// Creeaza o harta random si o scrie in fisier
class ProceduralMapGenerator : public IMapGenerator {
    int destinations;   // numar de clienti
    int stations;       // numar de statii

public:
    // valori default
    ProceduralMapGenerator() : destinations(5), stations(3) {}

    // setam cate destinatii si statii vrem
    void setCounts(int d, int s) {
        destinations = d;
        stations = s;
    }

    // genereaza harta random
    void generate(int width, int height) override;

    // nu folosim load aici, dar trebuie implementata
    void load() override {}
};

// Contextul pentru Strategy Pattern
// Permite schimbarea generatorului fara a modifica codul client
class MapContext {
    IMapGenerator* strategy;   // strategia curenta

public:
    MapContext() : strategy(nullptr) {}

    // setam generatorul folosit
    void setStrategy(IMapGenerator* s) {
        strategy = s;
    }

    // ruleaza generarea hartii
    void executeGenerate(int w, int h) {
        if (strategy)
            strategy->generate(w, h);
    }

    // ruleaza incarcarea hartii (daca exista)
    void executeLoad() {
        if (strategy)
            strategy->load();
    }
};

// Clasa Map folosita in simulare
// Incarca harta din fisier si o pastreaza in memorie
class Map {
    int width;      // latime
    int height;     // inaltime
    char** mat;     // matricea hartii

public:
    // constructor
    Map() : width(0), height(0), mat(nullptr) {}

    // destructor - elibereaza memoria
    ~Map();

    // citeste harta din fisier
    bool loadFromFile(const char* filename);

    // dimensiuni harta
    int getWidth() const { return width; }
    int getHeight() const { return height; }

    // verifica daca o pozitie este valida
    bool inside(int x, int y) const;

    // returneaza caracterul de la pozitie
    char get(int x, int y) const;

    // cauta prima aparitie a unui caracter (ex: baza)
    bool findFirst(char c, int& outX, int& outY) const;
};
