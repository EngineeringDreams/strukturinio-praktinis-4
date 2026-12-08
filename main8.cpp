
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <iomanip>
#include <sstream>
#include <limits>

using namespace std;

// Patiekalo duomenys
struct Patiekalas {
    string pavadinimas;
    double kaina;
};

// Pasirinkto patiekalo duomenys
struct Uzsakymas {
    int numeris;
    int kiekis;
};

// Funkciju deklaracijos
void getData(vector<Patiekalas>& menuList);
void showMenu(const vector<Patiekalas>& menuList);
void printCheck(const vector<Patiekalas>& menuList,
                const vector<Uzsakymas>& uzsakymai);

int main() {
    vector<Patiekalas> menuList;
    vector<Uzsakymas> uzsakymai;

    // Nuskaitomas meniu is failo
    getData(menuList);

    if (menuList.empty()) {
        cout << "Meniu tuscias arba nepavyko nuskaityti failo!"
             << endl;
        return 1;
    }

    cout << "Sveiki atvyke i restorana \"Pavadinimas\"!"
         << endl;

    int pasirinkimas;
    int kiekis;

    // Patiekalu pasirinkimo ciklas
    while (true) {
        showMenu(menuList);

        cout << "\nPasirinkite patiekalo numeri (0 - baigti): ";

        cin >> pasirinkimas;

        // Patikrinama ivestis
        if (cin.fail()) {
            cout << "Klaida! Iveskite sveikaji skaiciu."
                 << endl;

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        // Pasirinkimo pabaiga
        if (pasirinkimas == 0) {
            break;
        }

        // Patikrinamas patiekalo numeris
        if (pasirinkimas < 1 ||
            pasirinkimas > (int)menuList.size()) {

            cout << "Neteisingas patiekalo numeris! "
                 << "Galimas intervalas: 1-"
                 << menuList.size() << "." << endl;

            continue;
        }

        cout << "Iveskite porciju skaiciu: ";
        cin >> kiekis;

        // Patikrinamas porciju skaicius
        if (cin.fail() || kiekis <= 0) {
            cout << "Klaida! Porciju skaicius turi buti "
                 << "teigiamas sveikasis skaicius."
                 << endl;

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        // Issaugomas pasirinkimas
        Uzsakymas naujas;
        naujas.numeris = pasirinkimas;
        naujas.kiekis = kiekis;

        uzsakymai.push_back(naujas);

        cout << "Patiekalas pridetas i uzsakyma!"
             << endl;
    }

    // Isvedama galutine saskaita
    if (uzsakymai.empty()) {
        cout << "Nepasirinkote jokiu patiekalu."
             << endl;
    }
    else {
        printCheck(menuList, uzsakymai);
    }

    return 0;
}


// Funkcija nuskaito meniu duomenis is failo
void getData(vector<Patiekalas>& menuList) {
    ifstream failas("meniu.txt");

    if (!failas.is_open()) {
        cout << "Nepavyko atidaryti meniu.txt failo!"
             << endl;
        return;
    }

    string eilute;

    // Praleidziama pirmoji eilute (antraste)
    getline(failas, eilute);

    while (getline(failas, eilute)) {
        // Randamas paskutinis kablelis
        size_t pozicija = eilute.find_last_of(',');

        if (pozicija == string::npos) {
            continue;
        }

        Patiekalas p;

        p.pavadinimas = eilute.substr(0, pozicija);

        try {
            p.kaina = stod(eilute.substr(pozicija + 1));
        }
        catch (...) {
            continue;
        }

        menuList.push_back(p);
    }

    failas.close();
}


// Funkcija parodo visa pusryciu meniu
void showMenu(const vector<Patiekalas>& menuList) {
    cout << "\n========== PUSRYCIU MENIU =========="
         << endl;

    cout << fixed << setprecision(2);

    for (int i = 0; i < (int)menuList.size(); i++) {
        cout << i + 1 << ". "
             << left << setw(40)
             << menuList[i].pavadinimas
             << right << menuList[i].kaina
             << " EUR" << endl;
    }

    cout << "===================================="
         << endl;
}


// Funkcija apskaiciuoja ir isveda saskaita
void printCheck(const vector<Patiekalas>& menuList,
                const vector<Uzsakymas>& uzsakymai) {

    ostringstream saskaita;

    double tarpineSuma = 0.0;

    saskaita << fixed << setprecision(2);

    saskaita << "\nSveiki atvyke i restorana "
             << "\"Pavadinimas\"" << endl;

    saskaita << "\n";

    // Isvedami visi pasirinkti patiekalai
    for (int i = 0; i < (int)uzsakymai.size(); i++) {
        int numeris = uzsakymai[i].numeris;
        int kiekis = uzsakymai[i].kiekis;

        double eilutesSuma =
            menuList[numeris - 1].kaina * kiekis;

        tarpineSuma += eilutesSuma;

        saskaita << setw(3) << kiekis << " "
                 << left << setw(40)
                 << menuList[numeris - 1].pavadinimas
                 << right << eilutesSuma
                 << " EUR" << endl;
    }

    // Apskaiciuojamas PVM
    double pvm = tarpineSuma * 0.21;

    // Galutine suma
    double galutineSuma = tarpineSuma + pvm;

    saskaita << "\n";

    saskaita << left << setw(45)
             << "Tarpine suma"
             << right << tarpineSuma << " EUR"
             << endl;

    saskaita << left << setw(45)
             << "Mokesciai (21%)"
             << right << pvm << " EUR"
             << endl;

    saskaita << left << setw(45)
             << "Galutine suma"
             << right << galutineSuma << " EUR"
             << endl;

    // Ta pati saskaita isvedama i ekrana
    cout << "\n" << saskaita.str();

    // Irasoma i faila
    ofstream failas("receipt.txt");

    if (failas.is_open()) {
        failas << saskaita.str();
        failas.close();

        cout << "\nSaskaita issaugota faile receipt.txt"
             << endl;
    }
    else {
        cout << "\nNepavyko sukurti receipt.txt failo!"
             << endl;
    }
}
