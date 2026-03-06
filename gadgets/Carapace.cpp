// Carapace.cpp
#include "Carapace.h"
#include <cstdint>
#include <string>

Carapace::Carapace() {
    this->config->SetUnicode();

    // Récupération des infos dans le fichier config
    float vit  = stof(this->config->GetValue("gadgets", "carapaceVitesse", "2.0"));
    float prob = stof(this->config->GetValue("gadgets", "carapaceProba", "2.0"));

    setName("Carapace");
    this->vitesseCoeff = vit;
    this->probaCollisionFataleCoeff = prob;
}

void Carapace::apply(Bestiole* bestiole) {
    float minVitesse = stof(this->config->GetValue("vitesse", "min", "1.0"));
    float maxVitesse = stof(this->config->GetValue("vitesse", "max", "5.0"));

    float minProba = stof(this->config->GetValue("collision", "min", "0.0"));
    float maxProba = stof(this->config->GetValue("collision", "max", "1.0"));

    float changeVit = bestiole->getVitesse() / this->vitesseCoeff;
    float changeProba = bestiole->getProbaCollisionFatale() / this->probaCollisionFataleCoeff;

    if (changeVit > maxVitesse || changeVit < minVitesse) {
        if (changeVit > bestiole->getVitesse()) {
            bestiole->setVitesse(maxVitesse);
        } else {
            bestiole->setVitesse(minVitesse);
        }
    } else {
        bestiole->setVitesse(changeVit);
    }

    if (changeProba > maxProba || changeProba < minProba) {
        if (changeProba > bestiole->getProbaCollisionFatale()) {
            bestiole->setProbaCollisionFatale(maxProba);
        } else {
            bestiole->setProbaCollisionFatale(minProba);
        }
    } else {
        bestiole->setProbaCollisionFatale(changeProba);
    }

}

Carapace* Carapace::clone() const {
    return new Carapace(*this);
}

void Carapace::draw(UImg* support, Bestiole* bestiole) {
    double x = bestiole->getX();
    double y = bestiole->getY();

    double orientation = bestiole->getOrientation();
    double AFF_SIZE = bestiole->getAFF_SIZE();

    // Pour faire l'anneau
    long int pattern = INTMAX_MAX;
    // Note: si pattern = 0, alors on a un cercle rempli

    double camouflage = bestiole->getCamouflage();

    T* couleur = bestiole->getCouleur();

    support->draw_ellipse(x, y, AFF_SIZE, 3*AFF_SIZE/5., -orientation/M_PI*180., couleur, camouflage, pattern);
}
