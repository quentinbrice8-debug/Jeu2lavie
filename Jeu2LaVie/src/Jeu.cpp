#include "../include/Jeu.hpp"
#include <fstream> //Pour les fichiers
#include <stdexcept> //Pour les exceptions
#include <iostream>//Pour le debug et les erreurs
#include <string> //Pour utiliser les chemins de fichiers
#include <vector>//Pour les grilles et les structures
#include <deque>//Pour les grilles et les structures
 
// Constructeur : initialise le jeu depuis un fichier
Jeu::Jeu(const std::string& fichierEntree)
    : grille(0, 0, false), regle(std::make_unique<RegleConway>()) {
    std::ifstream fichier(fichierEntree);
    if (!fichier.is_open()) {
        throw std::runtime_error("Impossible d'ouvrir le fichier pour la lecture");
    }
    int lignes, colonnes;
    fichier >> lignes >> colonnes;
    fichier.close();
 
    grille = Grille(lignes, colonnes, false);
    grille.charger(fichierEntree);
}
// Accesseur vers la grille utilisant la référence pour modifier directement la grille du jeu
Grille& Jeu::getGrille() {
    return grille;
}
// Applique une étape d'évolution à la grille selon la règle actuelle
void Jeu::evoluer(bool estTorique) {
    Grille nouvelleGrille(grille.getLignes(), grille.getColonnes(), estTorique);
    for (int l = 0; l < grille.getLignes(); ++l) {
        for (int c = 0; c < grille.getColonnes(); ++c) {
            char symActuel = grille.getCellule(l, c);
            if (symActuel == 'O') {
                nouvelleGrille.setCellule(l, c, true, 'O');
                continue;
            } else if (symActuel == 'X') {
                nouvelleGrille.setCellule(l, c, false, 'X');
                continue;
            }
 
            bool estActuellementVivante = (symActuel == '1');
            int nbVoisins = grille.compterVoisinsVivants(l, c);
            bool doitEtreVivante = regle->doitEtreVivante(estActuellementVivante, nbVoisins);
 
            char symboleSuivant = doitEtreVivante ? '1' : '0';
            nouvelleGrille.setCellule(l, c, doitEtreVivante, symboleSuivant);
        }
    }
 
    // Ne sauvegarde plus automatiquement ici
    grille = std::move(nouvelleGrille);
}
 
 