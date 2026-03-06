#ifndef _GREGAIRE_H_
#define _GREGAIRE_H_

#include "IComportement.h"

#include "../Milieu.h"
#include "../Bestiole.h"

#include <iostream>
#include <vector>

using namespace std;


class Gregaire : public IComportement {
public:
   void analyze( Milieu& milieu, Bestiole& espece );
   
   //Pour le clonage
   Gregaire* clone() const override;

};


#endif
