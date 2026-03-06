#ifndef _KAMIKAZE_H_
#define _KAMIKAZE_H_

#include "IComportement.h"

#include "../Milieu.h"
#include "../Bestiole.h"

#include <iostream>
#include <vector>

using namespace std;


class Kamikaze : public IComportement {
public:
   void analyze( Milieu& milieu, Bestiole& espece );

   //Pour le clonage
   Kamikaze* clone() const override;

};


#endif
