#ifndef REGLE_HPP
#define REGLE_HPP

// Classe abstraite 
class Regle {
private:
    int vitesse;     // Vitesse d'évolution du jeu
public:
    virtual ~Regle() = default;
    
    // Détermine si une cellule doit être vivante à la prochaine génération
    // selon son état actuel et le nombre de voisins vivants
    virtual bool doitEtreVivante(bool estActuellementVivante, int nbVoisinsVivant) const = 0;

    // Accesseurs pour la vitesse d'évolution
    int getVitesse() const { return vitesse; }
    void setVitesse(int v) { vitesse = v; }
};

/**
 * Implémentation des règles classiques de Conway
 * - Une cellule vivante avec 2 ou 3 voisins survit
 * - Une cellule morte avec exactement 3 voisins devient vivante
 * - Sinon, la cellule meurt ou reste morte
 */
class RegleConway : public Regle {
public:
    bool doitEtreVivante(bool estActuellementVivante, int nbVoisins) const override;
};

#endif // REGLE_HPP