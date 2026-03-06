#include "Aquarium.h"
#include "Milieu.h"
#include "Bestiole.h"
#include "Gadget.h"
#include "gadgets/AllGadgets.h"

#include <iostream>

using namespace std;

int main()
{
   // 1. Initialisation de l'Aquarium (Largeur, Hauteur, Délai rafraichissement)
   Aquarium ecosysteme( 640, 480, 30 );

   cout << "=== LANCEMENT DE LA SIMULATION ===" << endl;

   // 2. Création de la "plèbe" (10 bestioles normales)
   for ( int i = 1; i <= 10; ++i ) {
      ecosysteme.getMilieu().addMember( Bestiole() );
   }

   // 3. Création d'une Bestiole "Alpha" (Suréquipée)
   // On la crée manuellement pour lui mettre plein de gadgets
   Bestiole* alpha = new Bestiole();
   
   // On l'équipe lourdement (Vitesse boostée, Vision boostée, Résistance boostée)
   alpha->equip( new Nageoire() );
   alpha->equip( new Yeux() );
   alpha->equip( new Carapace() );
   // Tu peux aussi lui mettre un Geely si tu veux
   // alpha->equip( new Geely() );

   cout << "Ajout de la bestiole Alpha (Surnageoires, Yeux, Carapace)" << endl;
   
   // IMPORTANT : addMember fait une COPIE de alpha.
   // Donc c'est déjà un premier test : la bestiole dans l'aquarium est un clone de celle-ci.
   ecosysteme.getMilieu().addMember( *alpha );

   // On supprime notre pointeur temporaire (la bestiole vit maintenant dans le Milieu)
   delete alpha;


   // 4. Lancement de la boucle infinie
   ecosysteme.run();

   return 0;
}


// #include "Aquarium.h"
// #include "Milieu.h"
// #include "Bestiole.h"
// #include "Gadget.h"
// #include "gadgets/Carapace.h"
// #include "gadgets/Geely.h"
// #include "gadgets/Nageoires.h"
// #include "gadgets/Oreilles.h"
// #include "gadgets/Yeux.h"
// #include "SimpleIni.h"
// #include <string>

// CSimpleIniA configFileMain;

// using namespace std;

// int main()
// {
//     // Load the config file
//     configFileMain.SetUnicode();

//     SI_Error rc = configFileMain.LoadFile("config.ini");
//     if (rc < 0) {
//         std::cerr << "Impossible de charger config.ini\n";
//     }

//     Aquarium       ecosysteme( 640, 480, 30 );

//     // TESTS
//     Bestiole b1(50);

//     Gadget* yeux = new Yeux();
//     b1.equip(yeux);
//     Gadget* nageoire = new Nageoire();
//     b1.equip(nageoire);
//     Gadget* carapace = new Carapace();
//     b1.equip(carapace);
//    //  Gadget* oreilles = new Oreilles();
//    //  b1.equip(oreilles);
//    //  Gadget* geely = new Geely();
//    //  b1.equip(geely);

//     int population = stoi(configFileMain.GetValue("population", "nombre", "20"));

//     for ( int i = 1; i <= population; ++i )
//         ecosysteme.getMilieu().addMember( Bestiole() );
//     ecosysteme.getMilieu().addMember(b1);

//     ecosysteme.run();

//     return 0;

// }
