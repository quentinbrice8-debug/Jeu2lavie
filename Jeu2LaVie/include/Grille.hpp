#ifndef GRILLE_HPP
#define GRILLE_HPP

#include <vector>
#include <memory>
#include <string>
#include "Cellule.hpp"


class Grille {
private:
    int lignes;                                                     // Nombre de lignes de la grille
    int colonnes;                                                   // Nombre de colonnes de la grille
    std::vector<std::vector<std::unique_ptr<Cellule>>> matrice;     // Matrice 2D des cellules
    bool estTorique;                                                // Mode torique : les bords se rejoignent 

public:
    // Constructeur : initialise une grille de dimensions l x c
    Grille(int l, int c, bool torique = false);

    // Accesseurs pour les dimensions
    int getLignes() const;
    int getColonnes() const;

    // Gestion des cellules
    char getCellule(int l, int c) const;                           // Retourne le symbole de la cellule
    int compterVoisinsVivants(int l, int c) const;                 // Compte les voisins vivants d'une cellule
    void setCellule(int l, int c, bool e, char symbole);           // Définit l'état d'une cellule

    // Sauvegarde et chargement de la grille
    void charger(const std::string& chemin);                       // Charge une grille depuis un fichier txt
    void sauvegarder(const std::string& chemin) const;             // Sauvegarde la grille dans un fichier txt

    // Permet d'activer/désactiver le comportement torique après construction
    void setTorique(bool torique);

    // Place une structure prédéfinie à une position donnée
    void placerStructure(int row, int col, const std::vector<std::vector<int>>& pattern);
};

#endif
