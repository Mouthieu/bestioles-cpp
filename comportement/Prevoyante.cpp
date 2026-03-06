#include "Prevoyante.h"

// Will run in the opposite direction for 1s
void Prevoyante::analyze(Milieu& m, Bestiole& e) {
    auto voisins = m.getVoisins(e);

    int i = 0;
    double deltaOrientation = 0;

    for(auto it = voisins.begin(); it != voisins.end(); it++) {
        i++;
        Bestiole** voisinRef = it.base();
        Bestiole* voisin = *voisinRef;
        deltaOrientation += voisin->getOrientation() - e.getOrientation(); 
    }

    deltaOrientation -= M_PI;

    // Smooth movement
    if(deltaOrientation > M_PI / 6) {
        deltaOrientation = M_PI / 6;
    } else if(deltaOrientation < -M_PI/6) {
        deltaOrientation = -M_PI / 6;
    } else if(deltaOrientation < M_PI / 12 || deltaOrientation > -M_PI / 12) {
        deltaOrientation = 0;
    }

    if(i > 0 && deltaOrientation != 0) {
        e.setOrientation(e.getOrientation() + deltaOrientation);
    }
}

Prevoyante* Prevoyante::clone() const{
    return new Prevoyante(*this);
}