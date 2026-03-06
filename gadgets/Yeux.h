// Yeux.h
#ifndef YEUX_H
#define YEUX_H

#include "../Gadget.h"

class Yeux : public Gadget {
protected:
    string name;
private:
    double distVisionCoeff;
    double angleVisionCoeff;
public:
    //Pour le clonage
    Yeux* clone() const override;

    Yeux();
    void apply(Bestiole* bestiole) override;
    void draw(UImg* support, Bestiole* bestiole) override;
};

#endif
