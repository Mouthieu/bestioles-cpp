// Oreilles.h
#ifndef OREILLES_H
#define OREILLES_H

#include "../Gadget.h"

class Oreilles : public Gadget {
protected:
    string name;
private:
    double distAuditionCoeff;
public:
    //Pour le clonage
    Oreilles* clone() const override;

    Oreilles();
    void apply(Bestiole* bestiole) override;
    void draw(UImg* support, Bestiole* bestiole) override;
};

#endif
