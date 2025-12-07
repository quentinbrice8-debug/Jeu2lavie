 #include "../include/Regle.hpp"
 
// Implémentation de la règle de Conway
bool RegleConway::doitEtreVivante(bool estActuellementVivante, int nbVoisins) const {
    if (estActuellementVivante) {
        return (nbVoisins == 2 || nbVoisins == 3);
    } else {
        return (nbVoisins == 3);
    }
}
 
 