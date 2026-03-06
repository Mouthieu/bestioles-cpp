#include "Peureuse.h"

// Will run in the opposite direction for 1s
void Peureuse::analyze(Milieu& m, Bestiole& e) {
    if((std::chrono::system_clock::now() - lastRunAwayTime) >= std::chrono::seconds(1)) {
        auto voisins = m.getVoisins(e);

        // Stop sprinting
        if(initialSpeed != 0. && e.getVitesse() != initialSpeed) {
            e.setVitesse(initialSpeed);
        } 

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

        if(i > 2 && deltaOrientation != 0) {
            lastRunAwayTime = std::chrono::system_clock::now();
            e.setOrientation(e.getOrientation() + deltaOrientation);
            initialSpeed = e.getVitesse();
            e.setVitesse(initialSpeed * 1.6);
        }
    }
}

Peureuse* Peureuse::clone() const{
    return new Peureuse(*this);
}