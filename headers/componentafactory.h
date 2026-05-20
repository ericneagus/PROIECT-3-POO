#ifndef COMPONENTAFACTORY_H
#define COMPONENTAFACTORY_H

#include "componenta.h"
#include "motorpropulsie.h"
#include "senzorexplorare.h"
#include "sistemsuportviata.h"
#include <stdexcept>

class ComponentaFac {
public:
    static std::unique_ptr<Componenta> addComp(const std::string& tip, const std::string& nume) {
        if (tip == "MOTOR") {
            return std::make_unique<MotorPropulsie>(nume, 100, 1000, 500);
        } else if (tip == "SENZOR") {
            return std::make_unique<SenzorExplorare>(nume, 100, "TOPOGRAFIE", 0.95);
        } else if (tip == "SUPORT_VIATA") {
            return std::make_unique<SistemSuportViata>(nume, 100, 100, 4);
        }
        throw std::invalid_argument("Tipul de componenta solicitat este necunoscut: " + tip);
    }
};

#endif