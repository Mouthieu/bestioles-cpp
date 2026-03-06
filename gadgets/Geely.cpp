// Geely.cpp
#include "Geely.h"

Geely::Geely() {
    this->config->SetUnicode();

    float camo = stof(this->config->GetValue("gadgets", "geelyCamouflage", "2.0"));

    setName("Geely");
    this->coeffGeely = camo;
}

void Geely::apply(Bestiole* bestiole) {
    float minCamo = stof(this->config->GetValue("camouflage", "min", "0.0"));
    float maxCamo = stof(this->config->GetValue("camouflage", "max", "0.0"));

    float changeCamo = bestiole->getCamouflage() / coeffGeely;

    cout << bestiole->getCamouflage() << endl;

    if (changeCamo > maxCamo || changeCamo < minCamo) {
        if (changeCamo > bestiole->getCamouflage()) {
            bestiole->setCamouflage(maxCamo);
        } else {
            bestiole->setCamouflage(minCamo);
        }
    } else {
            bestiole->setCamouflage(changeCamo);
    }

    cout << bestiole->getCamouflage() << endl;
}

Geely* Geely::clone() const {
    return new Geely(*this);
}

void Geely::draw(UImg* support, Bestiole* bestiole) {}
