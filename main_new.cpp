#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include "clinica.h"
#include "medic.h"
#include "dermatolog.h"
#include "stomatolog.h"
#include "cardiolog.h"
#include "oftalmolog.h"
#include "exceptii.h"

int main() {
    std::cout << "      Program management clinica Medlife      \n";
    Clinica Medlife("Medlife");

    std::ifstream fisierMedici("medici.txt");
    std::string specializare, nume, prenume;
    double salariu;
    int consultatii;
    // salvam medicii noi adaugati sa nu dispara la inchidere
    while (fisierMedici >> specializare >> nume >> prenume >> salariu >> consultatii) {
        if (specializare == "Dermatolog") {
            Medlife.angajeazaMedic(new Dermatolog(nume, prenume, salariu, consultatii));
        }
        else if (specializare == "Stomatolog") {
            Medlife.angajeazaMedic(new Stomatolog(nume, prenume, salariu, consultatii));
        }
        else if (specializare == "Cardiolog") {
            Medlife.angajeazaMedic(new Cardiolog(nume, prenume, salariu, consultatii));
        }
        else if (specializare == "Oftalmolog") {
            Medlife.angajeazaMedic(new Oftalmolog(nume, prenume, salariu, consultatii));
}
    
   
    }
    fisierMedici.close();

    // afisare variabila statica
    std::cout << "Bine ati venit!\n";
    std::cout << "Medici angajati: " << Medic::getnrMedici() << "\n";
    

    int optiune;
    do { 
        std::cout << "1. Adauga o consultatie\n";
        std::cout << "2. Afiseaza bilantul lunar\n";
        std::cout << "3. Angajare medic nou\n";
        std::cout << "4. Afiseaza lista medici\n";
        std::cout << "0. Iesire din program\n";
        std::cout << "Apasati tasta corespunzatoare: ";
        std::cin >> optiune;

        switch (optiune) {
            case 1: {
                std::string numeMedic, afectiune;
                std::cout << "Afectiune pacient: "; std::cin >> afectiune;
                std::cout << "Nume medic: "; std::cin >> numeMedic;
                
                try {
                    Medlife.consultatie(numeMedic, afectiune);
                } 
                catch (const EroareClinica& e) {
                    std::cout << e.what() << "\n";
                }
                break;
            }
            case 2: {
                int luna;
                std::cout << "Introduceti luna (1-12): "; std::cin >> luna;
                
                try {
                    Medlife.Bilant(luna);
                } 
                catch (const EroareFormatLuna& e) {
                    std::cout << e.what() << "\n";
    }
                catch (const EroareLunaViitor& e) {
                    std::cout  << e.what() << "\n";
                }
                catch (const EroareClinica& e) {
                    std::cout << e.what() << "\n";
                }
                break;
            }
            case 3: {
                std::string spec, nume, prenume;
                double salariu;
    
                std::cout << "Specializare (Dermatolog/Stomatolog/Cardiolog/Oftalmolog): "; 
                std::cin >> spec;

                if (spec != "Dermatolog" && spec != "Stomatolog" && spec != "Cardiolog" && spec != "Oftalmolog") {
                    std::cout << "EROARE: Nu avem aceasta specialitate!\n";
                        break;
                }
                std::cout << "Nume: "; std::cin >> nume;
                std::cout << "Prenume: "; std::cin >> prenume;
                std::cout << "Salariu de baza: "; 
    
                if (!(std::cin >> salariu)) {
                std::cout << "EROARE: Salariu invalid!\n";
                std::cin.clear(); 
                std::cin.ignore(1000, '\n');
                break;
                }

                if (spec == "Dermatolog") {
                        Medlife.angajeazaMedic(new Dermatolog(nume, prenume, salariu, 0));
                } else if (spec == "Stomatolog") {
                        Medlife.angajeazaMedic(new Stomatolog(nume, prenume, salariu, 0));
                } else if (spec == "Cardiolog") {
                        Medlife.angajeazaMedic(new Cardiolog(nume, prenume, salariu, 0));
                }
                else if (spec == "Oftalmolog") {
                        Medlife.angajeazaMedic(new Oftalmolog(nume, prenume, salariu, 0));
                }

                Medlife.actualizeazaFisierMedici();
                std::cout << "Dr. " << nume << " a fost angajat!\n";
                break;
    }
            case 4: {
                    Medlife.afiseazaMedici();
                break;
}
            case 0:
                break;
            default:
                std::cout << "Optiune invalida\n";
        }
    } while (optiune != 0);

    return 0;
}