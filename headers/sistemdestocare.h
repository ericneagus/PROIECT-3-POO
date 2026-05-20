#ifndef SISTEMSTOCARE_H
#define SISTEMSTOCARE_H

#include <iostream>
#include <vector>
#include <string>

template <typename T>
class SisStocare {
private:
    std::string nume;
    std::vector<T> elemente;
public:
    SisStocare(const std::string& nume) : nume(nume) {}

    void adElment(const T& element) {
        elemente.push_back(element);
    }

    int dimensiune() const {
        return elemente.size();
    }

    void afiseaza() const {
        std::cout << "--- Depozit [" << nume << "] conține " << elemente.size() << " elemente.\n";
    }
};

template <typename T>
void afiseazaMesaj(const T& obiect) {
    std::cout << "\n****************************************\n";
    std::cout << " INSPECTIE SPECIALA: " << obiect << "\n";
    std::cout << "****************************************\n";
}

#endif