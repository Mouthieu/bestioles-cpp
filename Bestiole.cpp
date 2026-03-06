#include "Bestiole.h"
#include "Milieu.h"
#include "comportement/Gregaire.h"
#include "comportement/TDI.h"
#include "Gadget.h"
// #include "gadgets/Nageoires.h"

#include <cstdlib>
#include <cmath>
#include <string>
#include "SimpleIni.h"

const double      Bestiole::AFF_SIZE = 8.;
const double      Bestiole::MAX_VITESSE = 10.;
const double      Bestiole::LIMITE_VUE = 30.;

int               Bestiole::next = 0;

CSimpleIniA configBestiole;

Bestiole::Bestiole( void )
{
   // Load the config file
   configBestiole.SetUnicode();

   SI_Error rc = configBestiole.LoadFile("config.ini");
   if (rc < 0) {
      std::cerr << "Impossible de charger config.ini\n";
   }
   
   identite = ++next;

   for (int i=0; i < MAX_GADGETS; i++) {
      gadgets[i] = nullptr;
   }

   cout << "const Bestiole (" << identite << ") par defaut" << endl;

   probaCollisionFatale = stof(configBestiole.GetValue("collision", "defaut", "0.5"));
   distAudition = stof(configBestiole.GetValue("distance_audition", "defaut", "10.0"));
   distVision = stof(configBestiole.GetValue("distance_vision", "defaut", "10.0"));
   angleVision = stof(configBestiole.GetValue("angle_vision", "defaut", "10.0"));
   camouflage = stof(configBestiole.GetValue("camouflage", "defaut", "1.0"));

   vitesse = static_cast<double>( rand() )/RAND_MAX*MAX_VITESSE;
   x = y = 0;
   c = new Gregaire();
   cumulX = cumulY = 0.;
   orientation = static_cast<double>( rand() )/RAND_MAX*2.*M_PI;

   couleur = new T[ 3 ];
   couleur[ 0 ] = static_cast<int>( static_cast<double>( rand() )/RAND_MAX*230. );
   couleur[ 1 ] = static_cast<int>( static_cast<double>( rand() )/RAND_MAX*230. );
   couleur[ 2 ] = static_cast<int>( static_cast<double>( rand() )/RAND_MAX*230. );

}

Bestiole::Bestiole( int id )
{
   configBestiole.SetUnicode();

   SI_Error rc = configBestiole.LoadFile("config.ini");
   if (rc < 0) {
      std::cerr << "Impossible de charger config.ini\n";
   }

   identite = id;

   for (int i=0; i < MAX_GADGETS; i++) {
      gadgets[i] = nullptr;
   }

   cout << "const Bestiole (" << identite << ")" << endl;

   x = y = 0;
   cumulX = cumulY = 0.;
   orientation = static_cast<double>( rand() )/RAND_MAX*2.*M_PI;
   // vitesse = static_cast<double>( rand() )/RAND_MAX*MAX_VITESSE;
   vitesse = stof(configBestiole.GetValue("vitesse", "defaut", "3.0"));
   camouflage = stof(configBestiole.GetValue("camouflage", "defaut", "1.0"));
   probaCollisionFatale = stof(configBestiole.GetValue("collision", "defaut", "0.5"));
   distAudition = stof(configBestiole.GetValue("distance_audition", "defaut", "10.0"));
   distVision = stof(configBestiole.GetValue("distane_vision", "defaut", "10.0"));
   angleVision = stof(configBestiole.GetValue("angle_vision", "defaut", "10.0"))/M_PI*180;
   camouflage = stof(configBestiole.GetValue("camouflage", "defaut", "1.0"));

   couleur = new T[ 3 ];
   couleur[ 0 ] = static_cast<int>( static_cast<double>( rand() )/RAND_MAX*230. );
   couleur[ 1 ] = static_cast<int>( static_cast<double>( rand() )/RAND_MAX*230. );
   couleur[ 2 ] = static_cast<int>( static_cast<double>( rand() )/RAND_MAX*230. );
}


Bestiole::Bestiole( const Bestiole& b )
{
   identite = ++next;

   cout << "const Bestiole (" << identite << ") par copie" << endl;

   probaCollisionFatale = b.probaCollisionFatale;
   distAudition         = b.distAudition;
   distVision           = b.distVision;
   angleVision          = b.angleVision;
   camouflage           = b.camouflage;

   x                    = b.x;
   y                    = b.y;
   cumulX               = 0.;
   cumulY               = 0.;

   orientation          = b.orientation;
   vitesse              = b.vitesse;
   camouflage           = b.camouflage;
   distAudition         = b.distAudition;
   distVision           = b.distVision;
   angleVision          = b.angleVision;


   x = b.x;
   y = b.y;
   c = b.c;
   cumulX = cumulY = 0.;
   orientation = b.orientation;
   vitesse = b.vitesse;

   couleur = new T[ 3 ];
   memcpy( couleur, b.couleur, 3*sizeof(T) );

   if(b.c != nullptr) {
      c= b.c->clone();
   } else {
      c = nullptr;
   }

   for (int i=0; i < MAX_GADGETS; i++) {
      if(b.gadgets[i] != nullptr)
      {
         gadgets[i] = b.gadgets[i]->clone();
      } else {
         gadgets[i] = nullptr;
      }
   }

}


Bestiole::~Bestiole( void )
{

   delete[] couleur;

   delete c;

   for(int i=0; i<MAX_GADGETS; i++) {
      if(gadgets[i] != nullptr) {
         delete gadgets[i];
         gadgets[i] = nullptr;
      }
   }

}


void Bestiole::initCoords( int xLim, int yLim )
{

   x = rand() % xLim;
   y = rand() % yLim;

}


void Bestiole::bouge( int xLim, int yLim )
{

   double         nx, ny;
   double         dx = cos( orientation )*vitesse;
   double         dy = -sin( orientation )*vitesse;
   int            cx, cy;


   cx = static_cast<int>( cumulX ); cumulX -= cx;
   cy = static_cast<int>( cumulY ); cumulY -= cy;

   nx = x + dx + cx;
   ny = y + dy + cy;

   if ( (nx < 0) || (nx > xLim - 1) ) {
      orientation = M_PI - orientation;
      cumulX = 0.;
   }
   else {
      x = static_cast<int>( nx );
      cumulX += nx - x;
   }

   if ( (ny < 0) || (ny > yLim - 1) ) {
      orientation = -orientation;
      cumulY = 0.;
   }
   else {
      y = static_cast<int>( ny );
      cumulY += ny - y;
   }

}


void Bestiole::action( Milieu & monMilieu )
{
   if(c != NULL) {
      c->analyze(monMilieu,*this);
   }

   bouge( monMilieu.getWidth(), monMilieu.getHeight() );

   if(static_cast<double>(rand()) / RAND_MAX < 0.001)
   {
      Bestiole* b = new Bestiole(*this);
      monMilieu.addMember(*b);
   }
}


void Bestiole::draw( UImg & support )
{
   
   double         xt = x + cos( orientation )*AFF_SIZE/2.1;
   double         yt = y - sin( orientation )*AFF_SIZE/2.1;

   support.draw_ellipse( x, y, AFF_SIZE, AFF_SIZE/5., -orientation/M_PI*180., couleur, camouflage);
   support.draw_circle( xt, yt, AFF_SIZE/2., couleur, camouflage);

   for (int i=0; i < MAX_GADGETS; i++) {
      if (gadgets[i] != nullptr) {
         gadgets[i]->draw(&support, this);
      }
   }

}


bool operator==( const Bestiole & b1, const Bestiole & b2 )
{

   return ( b1.identite == b2.identite );

}


bool Bestiole::jeTeVois( const Bestiole & b ) const
{

   double         dist;


   dist = distanceFrom(b);
   return ( dist <= LIMITE_VUE );

}

double Bestiole::distanceFrom(const Bestiole& b) const {
   return std::sqrt( (x-b.x)*(x-b.x) + (y-b.y)*(y-b.y) );
}

void Bestiole::pointAt(const Bestiole& b) {
    const double dx = b.x - x;
    const double dy = y - b.y;

    if (dx != 0 || dy != 0) {
        orientation = std::atan2(dy, dx);
    }
}

string Bestiole::toString() {
   string result = "";
   string gadgetsList = "[";

   for (int i=0; i < MAX_GADGETS; i++) {
      if (gadgets[i] != nullptr)
         gadgetsList += gadgets[i]->getName() + ", ";
   }

   if (gadgetsList != "[") {
      gadgetsList.pop_back();
      gadgetsList.pop_back();
   }

   gadgetsList += "]";

   result += "{\n";
   result += "  \"identite\": " + to_string(identite) + ",\n";
   result += "  \"x\": " + to_string(x) + ",\n";
   result += "  \"y\": " + to_string(y) + ",\n";
   result += "  \"orientation\": " + to_string(orientation) + ",\n";
   result += "  \"vitesse\": " + to_string(vitesse) + ",\n";
   result += "  \"couleur\": [" + to_string(couleur[0]) + ", " + to_string(couleur[1]) + ", " + to_string(couleur[2]) + "]\n";
   result += "  \"probaCollisionFatale\": " + to_string(probaCollisionFatale) + ",\n";
   result += "  \"distVision\": " + to_string(distVision) + ",\n";
   result += "  \"angleVision\": " + to_string(angleVision) + ",\n";
   result += "  \"distAudition\": " + to_string(distAudition) + ",\n";
   result += "  \"gadgets\": " + gadgetsList + ",\n";
   result += "  \"camouflage\": " + to_string(camouflage) + "\n";
   result += "}";

   return result;
}

// EQUIP A GADGET
void Bestiole::equip(Gadget* gadget) {
   bool equipped = false;
   
   for (int i=0; i < MAX_GADGETS; i++) {
      if (gadgets[i] != nullptr) {
         if (gadgets[i]->getName() == gadget->getName()) {
               cout << gadget->getName() << " is already equipped." << endl;
               return; 
         }
      }
   }

   // Check for a null pointer
   if (gadget == nullptr) {
      cout << "Cannot equip a null gadget." << endl;
      return;
   }

   for (int i = 0; i < MAX_GADGETS; ++i) {
      // Check if there's an empty place
      if (gadgets[i] == nullptr) {
         gadgets[i] = gadget;
         equipped = true;
         gadget->apply(this);
         cout << "Bestiole " << identite << " equipped with gadget " << gadget->getName() << endl;
         return;
      }
   }

   if (equipped == false) {
      cout << "The bestiole got too much gadgets equipped, remove one before equipping a new one" << endl;
      return;
   }
   
}

// UNEQUIP A GADGET
void Bestiole::unequip() {
   Gadget* firstGadget = gadgets[0];

   if (gadgets[0] == nullptr)
      cout << "The bestiole has no gadgets to unequip" << endl;
   else
      gadgets[0] = nullptr;
   
   delete firstGadget;
}

void Bestiole::unequip(string gadgetName) {
   Gadget* removeGadget;
   bool removed = false;
   for (int i=0; i < MAX_GADGETS; i++) {
      if (gadgets[i] != nullptr) {
         if (gadgetName == gadgets[i]->getName()) {
            removeGadget = gadgets[i];
            removed = true;
            gadgets[i] = nullptr;
            break;
         }
      }   
   }
   if (!removed)
      cout << "There is no gadget with the name " << gadgetName << endl;
   else
      delete removeGadget;
}

void Bestiole::unequip(Gadget* gadget) {
   Gadget* removeGadget;
   bool removed = false;

   for (int i=0; i < MAX_GADGETS; i++) {
      if (gadget == gadgets[i]) {
         removeGadget = gadgets[i];
         removed = true;
         gadgets[i] = nullptr;
         break;
      }
   }

   if (!removed)
      cout << "The bestiole doesn't have this gadget equipped." << endl;
   else
      delete removeGadget;
}

double Bestiole::getVitesse() const { return vitesse; }
double Bestiole::getProbaCollisionFatale() const { return probaCollisionFatale; }
double Bestiole::getDistVision() const { return distVision; }
double Bestiole::getAngleVision() const { return angleVision; }
double Bestiole::getDistAudition() const { return distAudition; }
double Bestiole::getCamouflage() const { return camouflage; }
double Bestiole::getOrientation() const { return orientation; }

void Bestiole::setVitesse(double v) { vitesse = v; }
void Bestiole::setProbaCollisionFatale(double p) { probaCollisionFatale = p; }
void Bestiole::setDistVision(double d) { distVision = d; }
void Bestiole::setAngleVision(double a) { angleVision = a; }
void Bestiole::setDistAudition(double d) { distAudition = d; }
void Bestiole::setCamouflage(double c) { camouflage = c; }
void Bestiole::setOrientation(double o) { orientation = o; }
