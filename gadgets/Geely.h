// Geely.h
#ifndef GEELY_H
#define GEELY_H

#include "../Gadget.h"

class Geely : public Gadget {
protected:
    string name;
private:
    double coeffGeely;
public:
    //Pour le clonage
    Geely* clone() const override;

    Geely();
    void apply(Bestiole* bestiole) override;
    void draw(UImg* support, Bestiole* bestiole) override;
};

#endif
