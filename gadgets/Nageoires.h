// Nageoire.h
#ifndef NAGEOIRE_H
#define NAGEOIRE_H

#include "../Gadget.h"

class Nageoire : public Gadget {
protected:
    string name;
private:
    double vitesseCoeff;
public:
    //Pour le clonage
    Nageoire* clone() const override;
    Nageoire();
    void apply(Bestiole* bestiole) override;
    void draw(UImg* support, Bestiole* bestiole) override;
};

#endif
