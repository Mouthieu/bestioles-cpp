#ifndef _BESTIOLES_H_
#define _BESTIOLES_H_


#include "UImg.h"
#include "comportement/IComportement.h"
#include "prototype/IPrototype.h"

#include <list>
#include <list>
#include "comportement/IComportement.h"
#include "SimpleIni.h"

#include <iostream>

using namespace std;

class Milieu;

class Gadget;

class Bestiole : public IPrototype
{

private :
   static const double     AFF_SIZE;
   static const double     MAX_VITESSE;
   static const double     LIMITE_VUE;
   static const int        MAX_GADGETS = 4;

   static int              next;

private :
   int               identite;
   int               x, y;
   double            cumulX, cumulY;
   double            orientation;
   double            vitesse;

   IComportement* c;
   
   T               * couleur;
   
private:
   double            probaCollisionFatale;         // Range 0.0~1.0
   double            distVision;
   double            angleVision;                  // Degrés
   double            distAudition;
   double            camouflage;                   // Range 0.0~1.0

private :
   void bouge( int xLim, int yLim );

// Gadgets attributes
private:
   Gadget          * gadgets[ MAX_GADGETS ];

public :                                           // Forme canonique :
   Bestiole( void );                               // Constructeur par defaut
   Bestiole( int identite );
   Bestiole( const Bestiole & b );                 // Constructeur de copies
   ~Bestiole( void );                              // Destructeur
                                                   // Operateur d'affectation binaire par defaut
   void action( Milieu & monMilieu );
   void draw( UImg & support );
   
   void initCoords( int xLim, int yLim );

   
   
   bool jeTeVois( const Bestiole & b ) const;
   double distanceFrom(const Bestiole& b) const;
   /**
   * Update orientation to aim at b
   */
   void pointAt(const Bestiole& b);
   
   friend bool operator==( const Bestiole & b1, const Bestiole & b2 );
   

   // Gadgets methods
   void equip(Gadget * gadget);
   void unequip();
   void unequip(string gadgetName);
   void unequip(Gadget* gadget);
   

   //Prototype
   Bestiole* clone() const {return new Bestiole(*this);};
   const void* getCouleurAddress() const { return couleur; }

   // Getters
   double getOrientation() const;
   double getVitesse() const;
   double getProbaCollisionFatale() const;
   double getDistVision() const;
   double getAngleVision() const;
   double getDistAudition() const;
   double getCamouflage() const;
   int    getIdentite() const;

   // Test draw
   double getX() { return x; }
   double getY() { return y; }
   double getAFF_SIZE() { return AFF_SIZE; }
   T* getCouleur() { return couleur; }
   
   // Setters
   void   setVitesse(double vitesse);
   void   setProbaCollisionFatale(double probaCollisionFatale);
   void   setDistVision(double distVision);
   void   setAngleVision(double angleVision);
   void   setDistAudition(double distAudition);
   void   setCamouflage(double camouflage);
   void   setOrientation(double orientation);

   virtual string toString();
};


#endif
