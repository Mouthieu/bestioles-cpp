#ifndef _PEUREUSE_H_
#define _PEUREUSE_H_

#include "IComportement.h"

#include "../Milieu.h"
#include "../Bestiole.h"

#include <iostream>
#include <vector>
#include <chrono>

using namespace std;


class Peureuse : public IComportement {
private:
   std::chrono::system_clock::time_point lastRunAwayTime = std::chrono::system_clock::now() - std::chrono::seconds(2);
   double initialSpeed = 0.;
public:
   void analyze( Milieu& milieu, Bestiole& espece );

   //Pour le clonage
   Peureuse* clone() const override;

};


#endif
