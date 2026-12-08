#include <iostream>
#include <fstream>
#include <vector>
#include <string>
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
    }
}
//
// Created by Eugenijus Costa on 08/12/2026.
//
