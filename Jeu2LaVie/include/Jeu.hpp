#ifndef JEU_DE_LA_VIE_HPP
#define JEU_DE_LA_VIE_HPP

#include <string>
#include <memory>
#include "Grille.hpp"
#include "Regle.hpp"

class Jeu{
private:
    Grille grille;                      // Grille de cellules du jeu
    std::unique_ptr<Regle> regle;       // Règles d'évolution appliquées

public:
    // Constructeur : initialise le jeu en chargeant une grille vide puis charger depuis un fichier
    Jeu(const std::string& fichierEntree);

    // Retourne une référence vers la grille du jeu
    Grille& getGrille();
    Regle* getRegle() { return regle.get(); }

    // Applique une étape d'évolution selon les règles définies
    void evoluer(bool estTorique);
};

#endif
