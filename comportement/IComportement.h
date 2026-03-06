#ifndef _Comportement_H_
#define _Comportement_H_

class Milieu;
class Bestiole;

class IComportement
{

private :

public :
   virtual void analyze( Milieu& milieu, Bestiole& espece ) = 0;

   //Pour le clonage
   virtual IComportement* clone() const =0;

   virtual ~IComportement() = default;
};


#endif
