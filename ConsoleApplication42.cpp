#include <iostream>
#include <list>
#include <string>
#include <fstream>
#include <sstream>
#include <limits>
#include <algorithm>

using namespace std;

struct Zayavka {
    string pryznachennya;
    string reys;
    string pasazhyr;
    string data;
};

list<Zayavka> zayavky;

void dodaty() {
    Zayavka z;

    cout << "Vvedit punkt pryznachennya: ";
    getline(cin, z.pryznachennya);

    cout << "Vvedit nomer reysu: ";
    getline(cin, z.reys);

    cout << "Vvedit prizvyshche ta inicialy pasazhyra: ";
    getline(cin, z.pasazhyr);

    cout << "Vvedit datu vylotu: ";
    getline(cin, z.data);

    zayavky.push_back(z);

    cout << "Zayavku dodano!\n";
}

void pokazaty(const Zayavka& z) {
    cout << "\nPunkt pryznachennya: " << z.pryznachennya << endl;
    cout << "Nomer reysu: " << z.reys << endl;
    cout << "Pasazhyr: " << z.pasazhyr << endl;
    cout << "Data vylotu: " << z.data << endl;
}

void pokazatyVsi() {
    if (zayavky.empty()) {
        cout << "Spysok porozhniy!\n";
        return;
    }

    for (const auto& z : zayavky) {
        pokazaty(z);
    }
}

void vydalytyPasazhyra() {
    string pasazhyr;
    cout << "Vvedit prizvyshche pasazhyra: ";
    getline(cin, pasazhyr);

    int kilkist = 0;

    for (auto it = zayavky.begin(); it != zayavky.end();) {
        if (it->pasazhyr == pasazhyr) {
            it = zayavky.erase(it);
            kilkist++;
        }
        else {
            ++it;
        }
    }

    cout << "Vydaleno zayavok: " << kilkist << endl;
}

void vydalytyReys() {
    string reys;
    cout << "Vvedit nomer reysu: ";
    getline(cin, reys);

    int kilkist = 0;

    for (auto it = zayavky.begin(); it != zayavky.end();) {
        if (it->reys == reys) {
            it = zayavky.erase(it);
            kilkist++;
        }
        else {
            ++it;
        }
    }

    cout << "Vydaleno zayavok: " << kilkist << endl;
}

void poshukReysu() {
    string reys;
    cout << "Vvedit nomer reysu: ";
    getline(cin, reys);

    bool znajdeno = false;

    for (const auto& z : zayavky) {
        if (z.reys == reys) {
            pokazaty(z);
            znajdeno = true;
        }
    }

    if (!znajdeno)
        cout << "Zayavok ne znaydeno!\n";
}

void poshukDaty() {
    string data;
    cout << "Vvedit datu vylotu: ";
    getline(cin, data);

    bool znajdeno = false;

    for (const auto& z : zayavky) {
        if (z.data == data) {
            pokazaty(z);
            znajdeno = true;
        }
    }

    if (!znajdeno)
        cout << "Zayavok ne znaydeno!\n";
}

void sortuvatyDatoyu() {
    zayavky.sort([](const Zayavka& a, const Zayavka& b) {
        return a.data < b.data;
        });

    cout << "Zayavky vid sortovano za datoyu!\n";
}

void sortuvatyPunktom() {
    zayavky.sort([](const Zayavka& a, const Zayavka& b) {
        return a.pryznachennya < b.pryznachennya;
        });

    cout << "Zayavky vidsortovano za punktom pryznachennya!\n";
}

void zberehty() {
    ofstream file("zayavky.txt");

    if (!file.is_open()) {
        cout << "Pomylka vidkryttya fayla!\n";
        return;
    }

    for (const auto& z : zayavky) {
        file << z.pryznachennya << "|"
            << z.reys << "|"
            << z.pasazhyr << "|"
            << z.data << endl;
    }

    file.close();
    cout << "Dani zberezheno!\n";
}

void zavantazhyty() {
    ifstream file("zayavky.txt");

    if (!file.is_open()) {
        cout << "Fayl ne znaydeno!\n";
        return;
    }

    zayavky.clear();

    string line;

    while (getline(file, line)) {
        stringstream ss(line);
        Zayavka z;

        if (getline(ss, z.pryznachennya, '|') &&
            getline(ss, z.reys, '|') &&
            getline(ss, z.pasazhyr, '|') &&
            getline(ss, z.data)) {
            zayavky.push_back(z);
        }
    }

    file.close();
    cout << "Dani zavantazheno!\n";
}

int main() {
    int vibor;

    do {
        cout << "\n===== OBLIK AVIAKVYTKIV =====\n";
        cout << "1. Dodaty zayavku\n";
        cout << "2. Vydalyty za pasazhyrom\n";
        cout << "3. Vydalyty za nomerom reysu\n";
        cout << "4. Poshuk za nomerom reysu\n";
        cout << "5. Poshuk za datoyu\n";
        cout << "6. Pokazaty vsi zayavky\n";
        cout << "7. Sortuvaty za datoyu\n";
        cout << "8. Sortuvaty za punktom pryznachennya\n";
        cout << "9. Zberehty u fayl\n";
        cout << "10. Zavantazhyty z fayla\n";
        cout << "0. Vyhid\n";
        cout << "Vash vybir: ";

        if (!(cin >> vibor)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Pomylka!\n";
            continue;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (vibor) {
        case 1:
            dodaty();
            break;
        case 2:
            vydalytyPasazhyra();
            break;
        case 3:
            vydalytyReys();
            break;
        case 4:
            poshukReysu();
            break;
        case 5:
            poshukDaty();
            break;
        case 6:
            pokazatyVsi();
            break;
        case 7:
            sortuvatyDatoyu();
            break;
        case 8:
            sortuvatyPunktom();
            break;
        case 9:
            zberehty();
            break;
        case 10:
            zavantazhyty();
            break;
        case 0:
            cout << "Vyhid z programy!\n";
            break;
        default:
            cout << "Nepravylnyy vybir!\n";
        }

    } while (vibor != 0);

    return 0;
}
