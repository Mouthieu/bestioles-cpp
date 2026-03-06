// Carapace.h
#ifndef CARAPACE_H
#define CARAPACE_H

#include "../Gadget.h"

class Carapace : public Gadget {
protected:
    string name;
private:
    double vitesseCoeff;
    double probaCollisionFataleCoeff;
public:
    //Pour le clonage
    Carapace* clone() const override;

    Carapace();
    void apply(Bestiole* bestiole) override;
    void draw(UImg* support, Bestiole* bestiole) override;
};

#endif
