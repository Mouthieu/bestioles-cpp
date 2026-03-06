#ifndef _MILIEU_H_
#define _MILIEU_H_


#include "UImg.h"
#include "Bestiole.h"

#include <iostream>
#include <vector>
#include <fstream> //pour fichier de logs

using namespace std;


class Milieu : public UImg
{

private :
   static const T          white[];

   int                     width, height;
   std::vector<Bestiole>   listeBestioles;
   std::vector<Bestiole>   bestiolesEnAttente;

   std::ofstream           logFile;

public :
   Milieu( int _width, int _height );
   ~Milieu( void );

   int getWidth( void ) const { return width; };
   int getHeight( void ) const { return height; };

   void step( void );
   void addMember( const Bestiole & b );
   std::vector<Bestiole*> getVoisins( const Bestiole & b );

   Bestiole getBestiole( int index ) const;
};


#endif
