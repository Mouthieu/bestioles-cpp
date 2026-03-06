#include "Gadget.h"
#include"SimpleIni.h"

CSimpleIniA configFile;

// constructeur (déjà défini inline dans l'héritage, mais bon pour clarté)
Gadget::Gadget() {
    this->name = "Gadget";

    configFile.SetUnicode();

    SI_Error rc = configFile.LoadFile("config.ini");
    if (rc < 0) {
        std::cerr << "Impossible de charger config.ini\n";
    }

    CSimpleIniA* config_ptr = &configFile;
    this->config = config_ptr;
}

// Les méthodes virtuelles pures n'ont pas de définition ici, elles sont
// redéfinies dans les classes filles (Yeux, Oreille, etc.)

string Gadget::getName() {
    return this->name;
}

void Gadget::setName(string name) {
    this->name = name;
}

void Gadget::apply(Bestiole* bestiole) {};

void Gadget::draw(UImg* support, Bestiole* bestiole) {}