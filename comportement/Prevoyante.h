#ifndef _PREVOYANTE_H_
#define _PREVOYANTE_H_

#include "IComportement.h"

#include "../Milieu.h"
#include "../Bestiole.h"

#include <iostream>
#include <vector>
#include <chrono>

using namespace std;


class Prevoyante : public IComportement {
public:
   void analyze( Milieu& milieu, Bestiole& espece );

   //Pour le clonage
   Prevoyante* clone() const override;

};


#endif
