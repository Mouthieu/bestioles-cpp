// Oreilles.cpp
#include "Oreilles.h"
#include <cstdint>

Oreilles::Oreilles() {
    this->config->SetUnicode();

    float dist = stof(this->config->GetValue("gadgets", "oreillesAudition", "2.0"));

    setName("Oreilles");
    this->distAuditionCoeff = dist;
}

void Oreilles::apply(Bestiole* bestiole) {
    float minDist = stof(this->config->GetValue("distance_audition", "min"));
    float maxDist = stof(this->config->GetValue("distance_audition", "max"));

    float changeAudition =  bestiole->getDistAudition() * distAuditionCoeff;

    if (changeAudition > maxDist || changeAudition < minDist) {
        if (changeAudition > bestiole->getDistAudition()) {
            bestiole->setDistAudition(maxDist);
        } else {
            bestiole->setDistAudition(minDist);
        }
    } else {
        bestiole->setDistAudition(changeAudition);
    }
}

Oreilles* Oreilles::clone() const {
    return new Oreilles(*this);
}

void Oreilles::draw(UImg* support, Bestiole* bestiole) {
    double x = bestiole->getX();
    double y = bestiole->getY();

    // Pour faire l'anneau
    long int pattern = INTMAX_MAX;
    // Note: si pattern = 0, alors on a un cercle rempli

    double distAudition = bestiole->getDistAudition();
    double camouflage = bestiole->getCamouflage();

    T* couleur = bestiole->getCouleur();

    support->draw_circle(x, y, distAudition*10, couleur, camouflage, pattern);
}
