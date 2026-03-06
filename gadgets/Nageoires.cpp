// Nageoire.cpp
#include "Nageoires.h"
#include <string>

Nageoire::Nageoire() {
    this->config->SetUnicode();
    
    int vit = std::stoi(this->config->GetValue("gadgets", "nageoiresVitesse", "2.0"));

    setName("Nageoires");
    this->vitesseCoeff = vit;
}

void Nageoire::apply(Bestiole* bestiole) {
    float minVitesse = stof(this->config->GetValue("vitesse", "min", "1.0"));
    float maxVitesse = stof(this->config->GetValue("vitesse", "max", "5.0"));

    float change = bestiole->getVitesse() * vitesseCoeff;
    
    if (change > maxVitesse || change < minVitesse) {
        if (change > bestiole->getVitesse()) { // Si la vitesse a augmentée
            bestiole->setVitesse(maxVitesse);
        } else {                               // Si la vitesse a diminuée
            bestiole->setVitesse(minVitesse);
        }
    } else {
        bestiole->setVitesse(change);
    }
}

Nageoire* Nageoire::clone() const {
    return new Nageoire(*this);
}

void Nageoire::draw(UImg* support, Bestiole* bestiole) {
    double distNag = 3.;
      
    double x = bestiole->getX();
    double y = bestiole->getY();
    double AFF_SIZE = bestiole->getAFF_SIZE();
    double orientation = bestiole->getOrientation();
    double camouflage = bestiole->getCamouflage();

    T* couleur = bestiole->getCouleur();

    double xd = x + (AFF_SIZE/5. + distNag)*sin(orientation);
    double yd = y + (AFF_SIZE/5. + distNag)*cos(orientation);

    double xg = x - (AFF_SIZE/5. + distNag)*sin(orientation);
    double yg = y - (AFF_SIZE/5. + distNag)*cos(orientation);

    double alpha = 10;
    
    support->draw_ellipse(xd, yd, AFF_SIZE/1.1, AFF_SIZE/10., -(orientation + alpha)/M_PI*180., couleur, camouflage);
    support->draw_ellipse(xg, yg, AFF_SIZE/1.1, AFF_SIZE/10., -(orientation - alpha)/M_PI*180., couleur, camouflage);
}