#include "Milieu.h"
#include "Bestiole.h"

#include <cstdlib>
#include <ctime>
#include <vector>


const T    Milieu::white[] = { (T)255, (T)255, (T)255 };


Milieu::Milieu( int _width, int _height ) : UImg( _width, _height, 1, 3 ),
                                            width(_width), height(_height)
{

   cout << "const Milieu" << endl;

   std::srand( time(NULL) );

   logFile.open("simulation_log.csv");

   if(logFile.is_open()) {
      logFile << "Temps;NbBestioles" << endl;
   }

}


Milieu::~Milieu( void )
{

   if(logFile.is_open()) {
      logFile.close();
   }

   cout << "dest Milieu" << endl;

}


void Milieu::step( void )
{

   cimg_forXY( *this, x, y ) fillC( x, y, 0, white[0], white[1], white[2] );
   for ( std::vector<Bestiole>::iterator it = listeBestioles.begin() ; it != listeBestioles.end() ; ++it )
   {

      it->action( *this );
      it->draw( *this );

   }

   listeBestioles.insert(listeBestioles.end(), bestiolesEnAttente.begin(), bestiolesEnAttente.end());
   bestiolesEnAttente.clear();

   if(logFile.is_open()) {
      int population = listeBestioles.size();
      static int temps = 0;
      temps ++;

      logFile << temps << ";" << population << endl;
   }
}


void Milieu::addMember( const Bestiole & b ){ 
   bestiolesEnAttente.push_back(b);
   bestiolesEnAttente.back().initCoords(width, height); 

}

std::vector<Bestiole*> Milieu::getVoisins( const Bestiole & b )
{

   std::vector<Bestiole*> voisins;


   for ( std::vector<Bestiole>::iterator it = listeBestioles.begin() ; it != listeBestioles.end() ; ++it )
      if ( !(b == *it) && b.jeTeVois(*it) )
         voisins.push_back(it.base());

   return voisins;

}

Bestiole Milieu::getBestiole(int index) const {
   if (index < 0 || index >= static_cast<int>(listeBestioles.size())) {
      throw std::out_of_range("Index out of range in Milieu::getBestiole");
   }
   
   return listeBestioles[index];
}