#include "../include/Grille.hpp"
 
#include <fstream>
#include <stdexcept>
 
// Constructeur de la grille avec initialisation des cellules mortes
Grille::Grille(int l, int c, bool torique): lignes(l), colonnes(c), estTorique(torique) {  
    matrice.resize(lignes);
    for (int i = 0; i < lignes; ++i) {
        matrice[i].resize(colonnes);
        for (int j = 0; j < colonnes; ++j) {
            matrice[i][j] = std::make_unique<CelluleMorte>();
        }
    }
}
// Accesseurs lignes
int Grille::getLignes() const {
    return lignes;
}
//Accesseurs colonnes
int Grille::getColonnes() const {
    return colonnes;
}
// Accesseur cellule
char Grille::getCellule(int l, int c) const {
    return matrice[l][c]->getSymbole();
}
// Compter les voisins vivants autour d'une cellule donnée
int Grille::compterVoisinsVivants(int l, int c) const {
    int voisinsVivants = 0;
    for (int i = -1; i <= 1; ++i) {
        for (int j = -1; j <= 1; ++j) {
            if (i == 0 && j == 0) continue; // Ignorer la cellule elle-même
            int voisinLigne = l + i;
            int voisinColonne = c + j;
 
            // Gestion des bords si la grille est torique
            if (estTorique) {
                voisinLigne = (voisinLigne + lignes) % lignes;
                voisinColonne = (voisinColonne + colonnes) % colonnes;
            } else {
                if (voisinLigne < 0 || voisinLigne >= lignes ||
                    voisinColonne < 0 || voisinColonne >= colonnes) {
                    continue; // Ignorer les voisins hors limites
                }
            }
 
            if (matrice[voisinLigne][voisinColonne]->getEtat()) {
                ++voisinsVivants;
            }
        }
    }
    return voisinsVivants;
}
// Modifier l'état d'une cellule à une position donnée
void Grille::setCellule(int l, int c, bool e_suivant, char symbole_suivant) {
    if (e_suivant) {
        if (symbole_suivant == 'O') {
            matrice[l][c] = std::make_unique<CelluleVivantObstacle>();
        } else {
            matrice[l][c] = std::make_unique<CelluleVivant>();
        }
    } else {
        if (symbole_suivant == 'X') {
            matrice[l][c] = std::make_unique<CelluleMorteObstacle>();
        } else {
            matrice[l][c] = std::make_unique<CelluleMorte>();
        }
    }
}
// Charger la grille depuis un fichier
void Grille::charger(const std::string& chemin) {
    std::ifstream fichier(chemin);
    if (!fichier.is_open()) {
        throw std::runtime_error("Impossible d'ouvrir le fichier pour la lecture");
    }
    // Ignorer la première ligne (dimensions)
    int l, c;
    fichier >> l >> c;
   
    for (int i = 0; i < lignes; ++i) {
        for (int j = 0; j < colonnes; ++j) {
            char symbole;
            fichier >> symbole;
            if (symbole == '1') {
                matrice[i][j] = std::make_unique<CelluleVivant>();
            }
            if (symbole == '0') {
                matrice[i][j] = std::make_unique<CelluleMorte>();
            }
            else if (symbole == 'O') {
                matrice[i][j] = std::make_unique<CelluleVivantObstacle>();
            }
            else if (symbole == 'X') {
                matrice[i][j] = std::make_unique<CelluleMorteObstacle>();
            }
        }
    }
    fichier.close();
}
// Sauvegarder la grille dans un fichier
void Grille::sauvegarder(const std::string& chemin) const {
    std::ofstream fichier(chemin);
    if (!fichier.is_open()) {
        throw std::runtime_error("Impossible d'ouvrir le fichier pour l'écriture");
    }
    for (int i = 0; i < lignes; ++i) {
        for (int j = 0; j < colonnes; ++j) {
            fichier << matrice[i][j]->getSymbole() << ' ';
        }
        fichier << '\n';
    }
    fichier.close();
}
// Permet d'activer/désactiver le comportement torique après construction
void Grille::setTorique(bool torique) {
    estTorique = torique;
}
// Place une structure (glider, blinker, canon à glider) à la position donnée
void Grille::placerStructure(int row, int col, const std::vector<std::vector<int>>& pattern) {
    int patternRows = (int)pattern.size();
    if (patternRows == 0) return;
    int patternCols = (int)pattern[0].size();
   
    for (int i = 0; i < patternRows; ++i) {
        for (int j = 0; j < patternCols; ++j) {
            int targetRow = row + i;
            int targetCol = col + j;
           
            // Gestion des bords si la grille est torique
            if (estTorique) {
                targetRow = (targetRow + lignes) % lignes;
                targetCol = (targetCol + colonnes) % colonnes;
                bool vivant = (pattern[i][j] == 1);
                setCellule(targetRow, targetCol, vivant, vivant ? '1' : '0');
            } else if (targetRow >= 0 && targetRow < lignes && targetCol >= 0 && targetCol < colonnes) {
                bool vivant = (pattern[i][j] == 1);
                setCellule(targetRow, targetCol, vivant, vivant ? '1' : '0');
            }
        }
    }
}
 