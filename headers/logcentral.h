#ifndef LOGCENTRAL_H
#define LOGCENTRAL_H

#include <iostream>
#include <vector>
#include <string>

class LogCentral {
private:
    std::vector<std::string> loguri;
    LogCentral() = default;

public:
    LogCentral(const LogCentral&) = delete;
    LogCentral& operator=(const LogCentral&) = delete;

    static LogCentral& inst() {
        static LogCentral instanta;
        return instanta;
    }

    void adaugaLog(const std::string& mesaj) {
        loguri.push_back(mesaj);
        std::cout << "[JURNAL DE BORD] " << mesaj << "\n";
    }

    void afisare() const {
        std::cout << "\n===== ISTORIC COMPLET JURNAL MISIUNE =====\n";
        for (const auto& log : loguri) {
            std::cout << " > " << log << "\n";
        }
        std::cout << "==========================================\n";
    }
};

#endif