#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <iomanip>
#include <sstream>
#include <limits>
using namespace std;

struct Patiekalas {
    string pavadinimas;
    double kaina;
};


struct Uzsakymas {
    int numeris;
    int kiekis;
};

void getData(vector<Patiekalas>& menuList);
void showMenu(const vector<Patiekalas>& menuList);
void printCheck(const vector<Patiekalas>& menuList,
                const vector<Uzsakymas>& uzsakymai);


int main () {
    vector<Patiekalas> menuList;
    vector<Uzsakymas> uzsakymai;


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


    while (true) {
        showMenu(menuList);

        cout << "\nPasirinkite patiekalo numeri (0 - baigti): ";

        cin >> pasirinkimas;


        if (cin.fail()) {
            cout << "Klaida! Iveskite sveikaji skaiciu."
                 << endl;

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }


        if (pasirinkimas == 0) {
            break;
        }


        if (pasirinkimas < 1 ||
            pasirinkimas > (int)menuList.size()) {

            cout << "Neteisingas patiekalo numeris! "
                 << "Galimas intervalas: 1-"
                 << menuList.size() << "." << endl;

            continue;
            }

        cout << "Iveskite porciju skaiciu: ";
        cin >> kiekis;


        if (cin.fail() || kiekis <= 0) {
            cout << "Klaida! Porciju skaicius turi buti "
                 << "teigiamas sveikasis skaicius."
                 << endl;

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }


        Uzsakymas naujas;
        naujas.numeris = pasirinkimas;
        naujas.kiekis = kiekis;

        uzsakymai.push_back(naujas);

        cout << "Patiekalas pridetas i uzsakyma!"
             << endl;
    }


    if (uzsakymai.empty()) {
        cout << "Nepasirinkote jokiu patiekalu."
             << endl;
    }
    else {
        printCheck(menuList, uzsakymai);
    }

    return 0;
}

void getData(vector<Patiekalas>& menuList) {
    ifstream failas("meniu.txt");

    if (!failas.is_open()) {
        cout << "Nepavyko atidaryti meniu.txt failo!"
             << endl;
        return;
    }

    string eilute;


    getline(failas, eilute);

    while (getline(failas, eilute)) {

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
void printCheck(const vector<Patiekalas>& menuList,
                const vector<Uzsakymas>& uzsakymai) {

    ostringstream saskaita;

    double tarpineSuma = 0.0;

    saskaita << fixed << setprecision(2);

    saskaita << "\nSveiki atvyke i restorana "
             << "\"Pavadinimas\"" << endl;

    saskaita << "\n";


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


    double pvm = tarpineSuma * 0.21;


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


    cout << "\n" << saskaita.str();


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
//
// Created by Eugenijus Costa on 08/12/2026.
//
