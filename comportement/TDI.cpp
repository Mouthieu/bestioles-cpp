#include "TDI.h"
#include "Gregaire.h"
#include "Kamikaze.h"
#include "Peureuse.h"
#include "Prevoyante.h"
#include <chrono>
#include <functional>
#include <memory>
#include <random>

using Factory = std::function<std::unique_ptr<IComportement>()>;

std::vector<Factory> factories = {
    [](){ return std::make_unique<Gregaire>(); },
    [](){ return std::make_unique<Kamikaze>(); },
    [](){ return std::make_unique<Peureuse>(); },
    [](){ return std::make_unique<Prevoyante>(); }
};

std::random_device rd;
std::mt19937 gen(rd());
std::uniform_int_distribution<> dist(0, factories.size() - 1);
std::uniform_int_distribution<> delayDist(6, 10);

void TDI::analyze(Milieu& m, Bestiole& e) {
    auto now = std::chrono::system_clock::now();

    if(c == nullptr || nextChange < now) {
        // Change comportement
        int idx = dist(gen);
        c = factories[idx]();

        // Set the next random change between 6 and 10 seconds
        int delay = delayDist(gen);
        nextChange = now + std::chrono::seconds(delay);
    }

    c->analyze(m, e);
}

TDI* TDI::clone() const{
    return new TDI(*this);
}

TDI::TDI(const TDI& other)
{
    nextChange = other.nextChange;

    if(other.c) {
        c = std::unique_ptr<IComportement>(other.c->clone());
    } else {
        c = nullptr;
    }
}