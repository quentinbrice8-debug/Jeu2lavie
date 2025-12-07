#ifndef CELLULE_HPP
#define CELLULE_HPP
 
#include <memory>
#include <vector>
 
namespace Structures {
    const std::vector<std::vector<int>> GLIDER = {
        {0, 1, 0},
        {0, 0, 1},
        {1, 1, 1}
    };
   
    const std::vector<std::vector<int>> GLIDER_90 = {
        {0, 1, 1},
        {1, 0, 1},
        {0, 0, 1}
    };
   
    const std::vector<std::vector<int>> GLIDER_180 = {
        {1, 1, 1},
        {1, 0, 0},
        {0, 1, 0}
    };
   
    const std::vector<std::vector<int>> GLIDER_270 = {
        {1, 0, 0},
        {1, 0, 1},
        {1, 1, 0}
    };
   
    const std::vector<std::vector<int>> BLINKER = {
        {0, 1, 0},
        {0, 1, 0},
        {0, 1, 0}
    };
   
    const std::vector<std::vector<int>> BLINKER_90 = {
        {0, 0, 0},
        {1, 1, 1},
        {0, 0, 0}
    };
   
    // Vrai Gosper Glider Gun (canon à glider)
    const std::vector<std::vector<int>> GLIDER_GUN = {
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,1,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,1,1,0,0,0,0,0,0,1,1,0,0,0,0,0,0,0,0,0,0,0,0,1,1},
        {0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,1,0,0,0,0,1,1,0,0,0,0,0,0,0,0,0,0,0,0,1,1},
        {1,1,0,0,0,0,0,0,0,0,1,0,0,0,0,0,1,0,0,0,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {1,1,0,0,0,0,0,0,0,0,1,0,0,0,1,0,1,1,0,0,0,0,1,0,1,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,1,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0}
    };
   
    // Acorn (long évolution, crée des structures)
    const std::vector<std::vector<int>> GLIDER_FACTORY = {
        {0, 1, 0, 0, 0, 0, 0},
        {0, 0, 0, 1, 0, 0, 0},
        {1, 1, 0, 0, 1, 1, 1}
    };
}

//Interface pour les cellules
class Cellule {
public:
    virtual ~Cellule() = default;
    virtual bool getEtat() const = 0;
    virtual char getSymbole() const = 0;
};

class CelluleVivant : public Cellule {
public:
    bool getEtat() const override { return true; }
    char getSymbole() const override { return '1'; }
};
 
class CelluleMorte : public Cellule {
public:
    bool getEtat() const override { return false; }
    char getSymbole() const override { return '0'; }
};
 
class CelluleVivantObstacle : public Cellule {
public:
    bool getEtat() const override { return true; }
    char getSymbole() const override { return 'O'; }
};
 
class CelluleMorteObstacle : public Cellule {
public:
    bool getEtat() const override { return false; }
    char getSymbole() const override { return 'X'; }
};
 
#endif // CELLULE_HPP
 
 