#include "Kamikaze.h"

Kamikaze* Kamikaze::clone() const{
    return new Kamikaze(*this);
}

void Kamikaze::analyze(Milieu& m, Bestiole& e) {
    auto voisins = m.getVoisins(e);

    Bestiole* closestNeighbor = NULL;
    double distance = 0;

    // Find closest one
    for(auto it = voisins.begin(); it != voisins.end(); it++) {
        double localDistance = e.distanceFrom(**it);
        if(closestNeighbor == NULL || distance > localDistance) {
            closestNeighbor = *it;
            distance = localDistance;
        }   
    }

    if(closestNeighbor != NULL) {
        // Update parameters to point to this neighbor
        e.pointAt(*closestNeighbor);
    }
}