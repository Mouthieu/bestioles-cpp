#ifndef GADGET_H
#define GADGET_H

#include "Bestiole.h"
#include "SimpleIni.h"
#include "UImg.h"
#include <string>

class Gadget {
private:
    string name;
protected:
    CSimpleIniA* config;
public:
    Gadget();
    virtual ~Gadget() = default;

    //Pour le clonage
    virtual Gadget* clone() const = 0;
    string getName();

    virtual void apply(Bestiole* bestiole);

    virtual void draw(UImg* support, Bestiole* bestiole);

    void setName(string name);
};

#endif
