// Yeux.cpp
#include "Yeux.h"
#include <cstdint>
#include <string>
#include "../SimpleIni.h"

Yeux::Yeux() {
    this->config->SetUnicode();

    float dist = stof(this->config->GetValue("gadgets", "yeuxDistance", "2.0"));
    float angle = stof(this->config->GetValue("gadgets", "yeuxAngle", "2.0"));

    setName("Yeux");
    this->distVisionCoeff = dist;
    this->angleVisionCoeff = angle;
}

void Yeux::apply(Bestiole* bestiole) {
    float minDist = stof(this->config->GetValue("distance_vision", "min", "2.0"));
    float maxDist = stof(this->config->GetValue("distance_vision", "max", "2.0"));

    float minAngle = stof(this->config->GetValue("angle_vision", "min", "2.0"));
    float maxAngle = stof(this->config->GetValue("angle_vision", "max", "2.0"));

    float changeDist = bestiole->getDistVision() * this->distVisionCoeff;
    float changeAngle = bestiole->getAngleVision() * this->angleVisionCoeff;
    
    if (changeDist > maxDist || changeDist < minDist) {
        if (changeDist > bestiole->getDistAudition()) {
            bestiole->setDistVision(maxDist);
        } else {
            bestiole->setDistVision(minDist);
        }
    } else {
        bestiole->setDistVision(changeDist);
    }

    if (changeAngle > maxAngle || changeAngle < minAngle) {
        if (changeAngle > bestiole->getAngleVision()) {
            bestiole->setAngleVision(maxAngle);
        } else {
            bestiole->setAngleVision(minAngle);
        }
    } else {
        bestiole->setAngleVision(changeAngle);
    }
}

Yeux* Yeux::clone() const {
    return new Yeux(*this);
}

void Yeux::draw(UImg* support, Bestiole* bestiole) {
    // calcul de la position de la "tête" (même formule que dans Bestiole::draw)
    double xt = bestiole->getX() + cos(bestiole->getOrientation()) * bestiole->getAFF_SIZE() / 2.1;
    double yt = bestiole->getY() - sin(bestiole->getOrientation()) * bestiole->getAFF_SIZE() / 2.1;

    long int pattern = INTMAX_MAX;

    double theta = bestiole->getOrientation();

    // extrémités du cône de vision
    double xv1 = xt - bestiole->getDistVision() * cos(theta + bestiole->getAngleVision()/2.);
    double yv1 = yt + bestiole->getDistVision() * sin(theta + bestiole->getAngleVision()/2.);
    // double xv1 = xt + bestiole->getDistVision() * cos(theta + bestiole->getAngleVision()/2.);
    // double yv1 = yt - bestiole->getDistVision() * sin(theta + bestiole->getAngleVision()/2.);


    double xv2 = xt - bestiole->getDistVision() * cos(theta - bestiole->getAngleVision()/2.);
    double yv2 = yt + bestiole->getDistVision() * sin(theta - bestiole->getAngleVision()/2.);
    // double xv2 = xt + bestiole->getDistVision() * cos(theta - bestiole->getAngleVision()/2.);
    // double yv2 = yt - bestiole->getDistVision() * sin(theta - bestiole->getAngleVision()/2.);

    T* couleur = bestiole->getCouleur();
    float camouflage = bestiole->getCamouflage();

    support->draw_triangle(xt, yt, xv1, yv1, xv2, yv2, couleur, camouflage, pattern );
}