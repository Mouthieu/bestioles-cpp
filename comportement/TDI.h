#ifndef _TDI_H_
#define _TDI_H_

#include "IComportement.h"

#include "../Milieu.h"
#include "../Bestiole.h"

#include <ctime>
#include <iostream>
#include <memory>
#include <vector>
#include <chrono>

using namespace std;


class TDI : public IComportement {
private:
   std::unique_ptr<IComportement> c = nullptr;
   std::chrono::system_clock::time_point nextChange = std::chrono::system_clock::now();

   void setNextChange() {
      nextChange = std::chrono::system_clock::now() + std::chrono::seconds();
   }

public:
   
   TDI() = default;
   TDI(const TDI& other);
   virtual ~TDI() = default;

   void analyze( Milieu& milieu, Bestiole& espece );
   
   //Pour le clonage
   TDI* clone() const override;

};


#endif
