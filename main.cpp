#include <iostream>
#include <vector>
#include <memory>
#include <chrono>
#include <thread>

#include "componenta.h"
#include "motorpropulsie.h"
#include "sistemdestocare.h"
#include "senzorexplorare.h"
#include "sistemsuportviata.h"
#include "centrucontrol.h"
#include "componentafactory.h"
#include "coordonate.h"
#include "logcentral.h"
#include "echipajuman.h"
#include "exceptiimisiune.h"
#include "simulatorevenimente.h"

int main() {
    try{
        LogCentral& log = LogCentral::inst();
        log.adaugaLog("Sisteme de monitorizare - pornite.");

        CentruControl nasa("Misiune Marte");
        CoordonateNavigatie nava(0,0,0,20.0);
        CoordonateNavigatie destinatie(500,750,250,0);
        SimulatorEvenimente simulator;

        //nasa.adaugaComponenta(std::make_unique<MotorPropulsie>("XO-PROPULSOR",100,1000,500));
       //nasa.adaugaComponenta(std::make_unique<SenzorExplorare>("SCANNER-ALPHA",100,"TOPOGRAFIE",0.95));
       //nasa.adaugaComponenta(std::make_unique<SistemSuportViata>("OXY-GEN",100,100,3));
        
        nasa.adaugaComponenta(ComponentaFac::addComp("MOTOR", "XO-PROPULSOR"));
        nasa.adaugaComponenta(ComponentaFac::addComp("SENZOR", "SCANNER-ALPHA"));
        nasa.adaugaComponenta(ComponentaFac::addComp("SUPORT_VIATA", "OXY-GEN"));
        log.adaugaLog("Componentele navei au fost create cu succes prin componenta ComponentaFactory.");

        SisStocare<std::string> dep("Trusa reparatii");
        dep.adElment("Cheie Plasma");
        dep.adElment("Sudura Laser");

        SisStocare<int> depozCoduri("Coduri Securitate");
        depozCoduri.adElment(4815);
        depozCoduri.adElment(162511);

        dep.afiseaza();
        depozCoduri.afiseaza();

        afiseazaMesaj(std::string("Verificare initiala parametrii zbor"));
        afiseazaMesaj(111);
        
        EchipajUman echipaj;

        float ProcentDesatru = 15.0;

        echipaj.inroleazaAstronaut("Kael Orion","Ship Commander");
        echipaj.inroleazaAstronaut("Lyra Voss","Chief Engineer");
        echipaj.inroleazaAstronaut("Dr. Elian Zarek","Science Specialist");
        echipaj.inroleazaAstronaut("Nova Krynn","Elite Pilot");

        bool misiuneActiva = true;
        std::cout<<" >>> DECOLARE REUSITA! Incepe calatoria spre Marte(500km) <<<"<<'\n';
        while(misiuneActiva) {
           float distantaRamasa = nava.calculeazaDistanta(destinatie);
           
           echipaj.raporteazaStatusEchipaj();
           
           if(simulator.defectiune(ProcentDesatru)) {
            std::string dezastru = simulator.genEvenimentAleator();
            log.adaugaLog("[ALERTA] "  + dezastru);
            echipaj.afecteazaSanatate(30.0);
            nasa.simuleazaImpact();
           }

           nasa.ruleazaDiagnostic();

           if(nasa.esteNavaFunctionala() || echipaj.getNumarMembri() == 0) {
            log.adaugaLog("[ESEC] Nava a fost distrusa sau nu mai sunt astronauti.");
            misiuneActiva = false;
           }

           else if(distantaRamasa< 15.0) {
           log.adaugaLog("[SUCCES] Nava a ajuns cu succes la destinatie!");
            misiuneActiva = false;
           }

           nava.afisareLocatie();
           std:: cout<<'\n'<<"---Distanta pana la destinatie: "<< distantaRamasa<< " km---"<<"\n";
            nava.actualizarePozitie(destinatie,1.0);
            std::this_thread::sleep_for(std::chrono::milliseconds(900));

        }

        log.afisare();
    } catch(const std::exception& e){
        std:: cerr << "Eroare critica de sistem: "<< e.what() << std::endl;
    }
    std::cout << "\n--- Program incheiat. ---\n";
    return 0;
}